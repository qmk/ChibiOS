/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/*
 * Report rate measurement for the USBHS driver: a HID device with one
 * interrupt IN endpoint polled every 125us at high speed (every 1ms at full
 * speed). A new report is made available each time the previous one has been
 * taken by the host, so the number of completed reports per second is the
 * rate at which the host really polls the device.
 *
 * The host loads its generic HID driver and polls the endpoint without any
 * application. The results are printed on USART1 (PA9 TX, 115200-8-N-1)
 * when the measurement is over, and also kept in RAM for a debug probe, see
 * the "status" word.
 */

#include <string.h>

#include "ch.h"
#include "hal.h"

/*===========================================================================*/
/* Results.                                                                  */
/*===========================================================================*/

#define STATS_MAGIC             0x48494431U     /* "HID1" */
#define STATS_SECONDS           24U

/* Time left to the host after it has started polling, before measuring. A
   host that has just met a new device is busy for a while.*/
#if !defined(HID_SETTLE_MS)
#define HID_SETTLE_MS           2000
#endif

/* Read back through a debug probe by an external tool, keep the layout.*/
struct hid_stats {
  uint32_t                  magic;
  uint32_t                  status;             /* 0 run, 1 done, 2 halted.*/
  const char                *halt_reason;
  uint32_t                  configured;         /* Configuration events.*/
  uint32_t                  high_speed;         /* Link speed when configured.*/
  uint32_t                  seconds;            /* Valid entries below.*/
  uint32_t                  hclk;
  uint32_t                  total;              /* Reports since configured.*/
  uint32_t                  count[STATS_SECONDS];   /* Reports per second.*/
  uint32_t                  min_gap[STATS_SECONDS]; /* Cycles between two.*/
  uint32_t                  max_gap[STATS_SECONDS];
  uint32_t                  sofs;               /* SOF events measuring.*/
  uint32_t                  wakeups;            /* Stream restarts.*/
  uint32_t                  reserved[6];
  uint32_t                  gap_hist[40];       /* Time between gaps, ms.*/
  uint32_t                  setups;             /* SETUP packets in total.*/
  uint32_t                  setups_measuring;   /* While measuring.*/
  uint8_t                   last_setup[8];
};

volatile struct hid_stats hid_stats __attribute__((section(".noinit"), used));

/* Current second, updated by the endpoint callback.*/
static uint32_t cur_count, cur_min, cur_max, last_time, last_gap_time;

/* Nominal time between two reports at the negotiated speed, in cycles.*/
static uint32_t nominal_gap;

static bool measuring, gap_seen;

/*===========================================================================*/
/* USB descriptors.                                                          */
/*===========================================================================*/

/*
 * The device is a mouse that never moves by default, the input stack of the
 * host is then the one a keyboard or a mouse goes through. It only has the
 * report protocol, it is not a boot device. Defining HID_VENDOR_DEFINED
 * makes it a vendor-defined device instead, which the host polls without
 * anything consuming the reports.
 */
#define HID_EP                  1U
#if defined(HID_VENDOR_DEFINED)
#define HID_REPORT_SIZE         8U
#define HID_SUBCLASS            0x00U
#define HID_PROTOCOL            0x00U
#define HID_PRODUCT_ID          0x01U
#else
#define HID_REPORT_SIZE         4U
#define HID_SUBCLASS            0x00U
#define HID_PROTOCOL            0x00U
#define HID_PRODUCT_ID          0x02U
#endif

/*
 * The endpoint packet size is larger than the report on purpose: each
 * report must be a short packet. Measured with a Windows host on an xHCI
 * controller: with reports that fill the packet size exactly the host
 * skips about 20 polls per second, with shorter ones about 2.
 */
#if !defined(HID_EP_SIZE)
#define HID_EP_SIZE             (HID_REPORT_SIZE * 2U)
#endif

/* EP1 IN needs one buffer for the maximum packet, including overrides.*/
#if CH32_USB_USBHS_BUFFERS_SIZE < HID_EP_SIZE
#error "USBHS endpoint buffer pool too small for HID_EP_SIZE"
#endif

#define USB_DESCRIPTOR_HID          0x21U
#define USB_DESCRIPTOR_HID_REPORT   0x22U

static const uint8_t device_descriptor_data[18] = {
  18, USB_DESCRIPTOR_DEVICE,
  0x00, 0x02,                   /* USB version 2.00.*/
  0x00, 0x00, 0x00,             /* Class, subclass, protocol: interface.*/
  64,                           /* EP0 packet size.*/
  0x09, 0x12,                   /* Vendor, pid.codes.*/
  HID_PRODUCT_ID, 0x00,         /* Product, test device.*/
  0x00, 0x01,                   /* Release.*/
  1, 2, 0,                      /* Strings.*/
  1                             /* Configurations.*/
};

static const usb_descriptor_t device_descriptor = {
  sizeof device_descriptor_data, device_descriptor_data
};

#if CH32_USB_USBHS_HIGH_SPEED == TRUE
/* Tells the host that the device also works at the other speed.*/
static const uint8_t qualifier_descriptor_data[10] = {
  10, USB_DESCRIPTOR_DEVICE_QUALIFIER,
  0x00, 0x02,
  0x00, 0x00, 0x00,
  64,
  1,
  0
};

static const usb_descriptor_t qualifier_descriptor = {
  sizeof qualifier_descriptor_data, qualifier_descriptor_data
};
#endif /* CH32_USB_USBHS_HIGH_SPEED == TRUE */

static const uint8_t report_descriptor_data[] = {
#if defined(HID_VENDOR_DEFINED)
  0x06, 0x00, 0xFF,             /* Usage Page (Vendor Defined 0xFF00).*/
  0x09, 0x01,                   /* Usage (1).*/
  0xA1, 0x01,                   /* Collection (Application).*/
  0x09, 0x02,                   /*   Usage (2).*/
  0x15, 0x00,                   /*   Logical Minimum (0).*/
  0x26, 0xFF, 0x00,             /*   Logical Maximum (255).*/
  0x75, 0x08,                   /*   Report Size (8).*/
  0x95, HID_REPORT_SIZE,        /*   Report Count (8).*/
  0x81, 0x02,                   /*   Input (Data, Variable, Absolute).*/
  0xC0                          /* End Collection.*/
#else
  0x05, 0x01,                   /* Usage Page (Generic Desktop).*/
  0x09, 0x02,                   /* Usage (Mouse).*/
  0xA1, 0x01,                   /* Collection (Application).*/
  0x09, 0x01,                   /*   Usage (Pointer).*/
  0xA1, 0x00,                   /*   Collection (Physical).*/
  0x05, 0x09,                   /*     Usage Page (Buttons).*/
  0x19, 0x01,                   /*     Usage Minimum (1).*/
  0x29, 0x03,                   /*     Usage Maximum (3).*/
  0x15, 0x00,                   /*     Logical Minimum (0).*/
  0x25, 0x01,                   /*     Logical Maximum (1).*/
  0x95, 0x03,                   /*     Report Count (3).*/
  0x75, 0x01,                   /*     Report Size (1).*/
  0x81, 0x02,                   /*     Input (Data, Variable, Absolute).*/
  0x95, 0x01,                   /*     Report Count (1).*/
  0x75, 0x05,                   /*     Report Size (5).*/
  0x81, 0x01,                   /*     Input (Constant).*/
  0x05, 0x01,                   /*     Usage Page (Generic Desktop).*/
  0x09, 0x30,                   /*     Usage (X).*/
  0x09, 0x31,                   /*     Usage (Y).*/
  0x09, 0x38,                   /*     Usage (Wheel).*/
  0x15, 0x81,                   /*     Logical Minimum (-127).*/
  0x25, 0x7F,                   /*     Logical Maximum (127).*/
  0x75, 0x08,                   /*     Report Size (8).*/
  0x95, 0x03,                   /*     Report Count (3).*/
  0x81, 0x06,                   /*     Input (Data, Variable, Relative).*/
  0xC0,                         /*   End Collection.*/
  0xC0                          /* End Collection.*/
#endif
};

static const usb_descriptor_t report_descriptor = {
  sizeof report_descriptor_data, report_descriptor_data
};

/*
 * Configuration descriptor, the same for both speeds: a bInterval of one
 * means every microframe (125us) at high speed and every frame (1ms) at
 * full speed. The second copy is returned as "other speed configuration".
 */
#define CONFIGURATION_DATA(type)                                            \
  {                                                                         \
    9, (type),                                                              \
    34, 0,                      /* Total length.*/                          \
    1,                          /* Interfaces.*/                            \
    1,                          /* Configuration value.*/                   \
    0,                          /* Name string.*/                           \
    0x80,                       /* Attributes, bus powered.*/               \
    50,                         /* Max power, 100mA.*/                      \
    9, USB_DESCRIPTOR_INTERFACE,                                            \
    0, 0,                       /* Interface number, alternate.*/           \
    1,                          /* Endpoints.*/                             \
    0x03, HID_SUBCLASS, HID_PROTOCOL, /* HID class.*/                       \
    0,                          /* Name string.*/                           \
    9, USB_DESCRIPTOR_HID,                                                  \
    0x11, 0x01,                 /* HID 1.11.*/                              \
    0,                          /* Country code.*/                          \
    1,                          /* Descriptors.*/                           \
    USB_DESCRIPTOR_HID_REPORT,                                              \
    (uint8_t)sizeof report_descriptor_data, 0,                              \
    7, USB_DESCRIPTOR_ENDPOINT,                                             \
    0x80U | HID_EP,             /* Endpoint address, IN.*/                  \
    0x03,                       /* Attributes, interrupt.*/                 \
    HID_EP_SIZE, 0,             /* Packet size.*/                           \
    1                           /* Interval.*/                              \
  }

static const uint8_t configuration_descriptor_data[34] =
  CONFIGURATION_DATA(USB_DESCRIPTOR_CONFIGURATION);

static const usb_descriptor_t configuration_descriptor = {
  sizeof configuration_descriptor_data, configuration_descriptor_data
};

#if CH32_USB_USBHS_HIGH_SPEED == TRUE
static const uint8_t other_speed_descriptor_data[34] =
  CONFIGURATION_DATA(USB_DESCRIPTOR_OTHER_SPEED_CFG);

static const usb_descriptor_t other_speed_descriptor = {
  sizeof other_speed_descriptor_data, other_speed_descriptor_data
};
#endif /* CH32_USB_USBHS_HIGH_SPEED == TRUE */

static const uint8_t string0[] = {
  4, USB_DESCRIPTOR_STRING, 0x09, 0x04
};

static const uint8_t string1[] = {
  16, USB_DESCRIPTOR_STRING,
  'C', 0, 'h', 0, 'i', 0, 'b', 0, 'i', 0, 'O', 0, 'S', 0
};

static const uint8_t string2[] = {
  34, USB_DESCRIPTOR_STRING,
  'H', 0, 'I', 0, 'D', 0, ' ', 0, 'r', 0, 'a', 0, 't', 0, 'e', 0,
  ' ', 0, 't', 0, 'e', 0, 's', 0, 't', 0, 'e', 0, 'r', 0, ' ', 0
};

static const usb_descriptor_t strings[] = {
  {sizeof string0, string0},
  {sizeof string1, string1},
  {sizeof string2, string2}
};

/*===========================================================================*/
/* HID endpoint.                                                             */
/*===========================================================================*/

static uint8_t report[HID_REPORT_SIZE];
static USBInEndpointState ep1_state;

/*
 * A report has been taken by the host: the interval since the previous one
 * is recorded and the next report is made available.
 */
static void hid_in_cb(hal_usb_driver_c *usbp, usbep_t ep) {
  uint32_t now, gap;

  now = chSysGetRealtimeCounterX();
  chSysLockFromISR();
  if (measuring) {
    gap = now - last_time;
    if (gap < cur_min) {
      cur_min = gap;
    }
    if (gap > cur_max) {
      cur_max = gap;
    }
    /* A poll was missed: how long since the previous time, in
       milliseconds.*/
    if (gap > (nominal_gap * 3U) / 2U) {
      if (gap_seen) {
        uint32_t ms = (now - last_gap_time) / (hid_stats.hclk / 1000U);

        if (ms > 39U) {
          ms = 39U;
        }
        hid_stats.gap_hist[ms]++;
      }
      gap_seen = true;
      last_gap_time = now;
    }
    cur_count++;
  }
  last_time = now;
  hid_stats.total++;
#if defined(HID_VENDOR_DEFINED)
  memcpy(report, (const void *)&hid_stats.total, 4U);
#endif
  usbStartTransmitI(usbp, ep, report, sizeof report);
  chSysUnlockFromISR();
}

static const USBEndpointConfig ep1_config = {
  .ep_mode          = USB_EP_MODE_TYPE_INTR,
  .setup_cb         = NULL,
  .in_cb            = hid_in_cb,
  .out_cb           = NULL,
  .in_maxsize       = HID_EP_SIZE,
  .out_maxsize      = 0U,
  .in_state         = &ep1_state,
  .out_state        = NULL,
  .ep_buffers       = 1U,
  .setup_buf        = NULL
};

/*===========================================================================*/
/* USB binder.                                                               */
/*===========================================================================*/

static hal_usb_binder_c hid_binder;

static const usb_descriptor_t *hid_get_descriptor(void *ip, uint8_t dtype,
                                                  uint8_t dindex,
                                                  uint16_t lang) {

  (void)ip;
  (void)lang;

  /* There is one of each descriptor except the strings.*/
  if ((dtype != USB_DESCRIPTOR_STRING) && (dindex != 0U)) {
    return NULL;
  }

  switch (dtype) {
  case USB_DESCRIPTOR_DEVICE:
    return &device_descriptor;
  case USB_DESCRIPTOR_CONFIGURATION:
    return &configuration_descriptor;
#if CH32_USB_USBHS_HIGH_SPEED == TRUE
  case USB_DESCRIPTOR_DEVICE_QUALIFIER:
    return &qualifier_descriptor;
  case USB_DESCRIPTOR_OTHER_SPEED_CFG:
    return &other_speed_descriptor;
#endif
  case USB_DESCRIPTOR_STRING:
    if (dindex < 3U) {
      return &strings[dindex];
    }
    break;
  default:
    break;
  }

  return NULL;
}

/*
 * The device has been configured: the endpoint is initialized and the first
 * report made available.
 */
static void hid_configure(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  usbInitEndpointI(self->usbp, HID_EP, &ep1_config);
  hid_stats.configured++;
  hid_stats.high_speed = usb_lld_is_high_speed(self->usbp) ? 1U : 0U;
  nominal_gap = hid_stats.hclk / ((hid_stats.high_speed != 0U) ? 8000U : 1000U);
  last_time = chSysGetRealtimeCounterX();
  usbStartTransmitI(self->usbp, HID_EP, report, sizeof report);
}

/*
 * The bus is active again after a suspend, which cancelled the report that
 * was waiting: the stream of reports is restarted. A bus reset during the
 * suspend can have restarted it already through the configuration: the
 * USB core has no function telling whether an IN transfer is in progress,
 * its bit map is read directly.
 */
static void hid_wakeup(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  __usbbnd_wakeup_impl(ip);
  if ((drvGetStateX(self->usbp) == USB_ACTIVE) &&
      ((self->usbp->transmitting & (uint16_t)(1U << HID_EP)) == 0U)) {
    hid_stats.wakeups++;
    last_time = chSysGetRealtimeCounterX();
    usbStartTransmitI(self->usbp, HID_EP, report, sizeof report);
  }
}

/*
 * Class requests and the descriptors requested to the interface.
 */
static msg_t hid_setup(void *ip, bool *handledp) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  const uint8_t *req = usbEp0GetRequestX(self->usbp);

  *handledp = true;
  if ((req[0] == 0x81U) && (req[1] == USB_REQ_GET_DESCRIPTOR)) {
    if (req[3] == USB_DESCRIPTOR_HID_REPORT) {
      return usbEp0Reply(self->usbp, report_descriptor.ud_string,
                         report_descriptor.ud_size);
    }
    if (req[3] == USB_DESCRIPTOR_HID) {
      return usbEp0Reply(self->usbp, &configuration_descriptor_data[18], 9U);
    }
  }
  else if (req[0] == 0x21U) {
    /* SET_IDLE: accepted, the reports are sent at every poll anyway.*/
    if (req[1] == 0x0AU) {
      return usbEp0Acknowledge(self->usbp);
    }
  }
  else if ((req[0] == 0xA1U) && (req[1] == 0x01U)) {
    /* GET_REPORT.*/
    return usbEp0Reply(self->usbp, report, sizeof report);
  }
  *handledp = false;

  return HAL_RET_SUCCESS;
}

/*
 * Frames, or microframes at high speed, seen while measuring.
 */
static void hid_sof(void *ip) {

  if (measuring) {
    hid_stats.sofs++;
  }
  __usbbnd_sof_impl(ip);
}

static const struct hal_usb_binder_vmt hid_binder_vmt = {
  .dispose        = __usbbnd_dispose_impl,
  .bind           = __usbbnd_bind_impl,
  .unbind         = __usbbnd_unbind_impl,
  .get_descriptor = hid_get_descriptor,
  .reset          = __usbbnd_reset_impl,
  .configure      = hid_configure,
  .unconfigure    = __usbbnd_unconfigure_impl,
  .suspend        = __usbbnd_suspend_impl,
  .wakeup         = hid_wakeup,
  .sof            = hid_sof,
  .in             = __usbbnd_in_impl,
  .out            = __usbbnd_out_impl,
  .setup          = hid_setup
};

/*===========================================================================*/
/* Threads.                                                                  */
/*===========================================================================*/

/*
 * Endpoint zero worker: waits for SETUP packets and serves them.
 */
static THD_WORKING_AREA(waEp0Thread, 768);
static THD_FUNCTION(Ep0Thread, arg) {

  (void)arg;
  chRegSetThreadName("usb-ep0");

  while (true) {
    bool handled;
    msg_t msg;

    msg = usbEp0WaitSetup(&USBD1);
    if (msg != MSG_OK) {
      driver_state_t state = drvGetStateX(&USBD1);

      if ((msg == MSG_RESET) && ((state == HAL_DRV_STATE_STOP) ||
                                (state == HAL_DRV_STATE_STOPPING))) {
        chThdExit(MSG_RESET);
      }
      if (msg == HAL_RET_HW_FAILURE) {
        chThdSleepMilliseconds(100);
      }
      continue;
    }

    hid_stats.setups++;
    if (measuring) {
      hid_stats.setups_measuring++;
    }
    memcpy((void *)hid_stats.last_setup, usbEp0GetRequestX(&USBD1), 8U);

    handled = false;
    msg = usbEp0HandleStandardRequest(&USBD1, &handled);
    if (msg != MSG_OK) {
      continue;
    }
    if (!handled) {
      msg = usbBinderSetup(&hid_binder, &handled);
      if (msg != MSG_OK) {
        continue;
      }
    }
    if (!handled) {
      usbEp0Stall(&USBD1);
    }
  }
}

/*
 * Records why the system stopped, called by chSysHalt() through the
 * CH_CFG_SYSTEM_HALT_HOOK defined in chconf.h.
 */
void test_halt_hook(const char *reason) {

  hid_stats.halt_reason = reason;
  hid_stats.status = 2U;
}

/*
 * Results on USART1, once the measurement is over: printing while measuring
 * would add interrupts of its own.
 * A write to the stream of an unbuffered SIO driver returns once the
 * transmitter has taken what it can, one byte on this USART, so the rest
 * is written by further calls.
 */
static void write_all(const uint8_t *bp, size_t n) {
  size_t done;

  while (n > 0U) {
    done = stmWrite((BaseSequentialStream *)&SIOD1.chn, bp, n);
    bp += done;
    n  -= done;
  }
}

static void print(const char *s) {

  write_all((const uint8_t *)s, strlen(s));
}

static void print_u(uint32_t value) {
  char buf[10];
  size_t i;

  i = sizeof buf;
  do {
    i--;
    buf[i] = (char)('0' + (char)(value % 10U));
    value = value / 10U;
  } while (value > 0U);
  write_all((const uint8_t *)&buf[i], sizeof buf - i);
}

static void print_results(void) {
  uint32_t sec, total, cpu;

  if (drvStart(&SIOD1, NULL) != HAL_RET_SUCCESS) {
    return;
  }
  cpu   = hid_stats.hclk / 1000000U;
  total = 0U;
  print("\r\nHID polling rate, ");
  print(hid_stats.high_speed != 0U ? "high" : "full");
  print(" speed, nominal ");
  print_u(hid_stats.high_speed != 0U ? 8000U : 1000U);
  print(" reports a second\r\n");
  for (sec = 0U; sec < hid_stats.seconds; sec++) {
    print("second ");
    print_u(sec + 1U);
    print(": ");
    print_u(hid_stats.count[sec]);
    print(" reports, intervals ");
    print_u(hid_stats.min_gap[sec] / cpu);
    print(" to ");
    print_u(hid_stats.max_gap[sec] / cpu);
    print(" us\r\n");
    total += hid_stats.count[sec];
  }
  print("total ");
  print_u(total);
  print(" reports in ");
  print_u(hid_stats.seconds);
  print(" s, ");
  print_u(hid_stats.sofs);
  print(" start of frame events\r\n");
}

/*
 * Application entry point.
 */
int main(void) {
  uint32_t sec;
  msg_t msg;

  memset((void *)&hid_stats, 0, sizeof hid_stats);
  hid_stats.magic = STATS_MAGIC;

  halInit();
  chSysInit();

  hid_stats.hclk = halClockGetPointX(CLK_HCLK);

  usbBinderObjectInit(&hid_binder, &hid_binder_vmt);
  msg = drvStart(&USBD1, NULL);
  if (msg != HAL_RET_SUCCESS) {
    chSysHalt("USB start failed");
  }
  usbDisconnectBus(&USBD1);
  msg = usbBind(&USBD1, &hid_binder);
  if (msg != HAL_RET_SUCCESS) {
    chSysHalt("USB bind failed");
  }
  chThdSleepMilliseconds(1500);
  usbConnectBus(&USBD1);

  chThdCreateStatic(waEp0Thread, sizeof waEp0Thread, NORMALPRIO + 1,
                    Ep0Thread, NULL);

  /* Waiting for the host to configure the device and start polling, then
     two more seconds for it to settle.*/
  while (hid_stats.total < 16U) {
    chThdSleepMilliseconds(10);
  }
  chThdSleepMilliseconds(HID_SETTLE_MS);

  /* One entry per second.*/
  chSysLock();
  cur_count = 0U;
  cur_min   = 0xFFFFFFFFU;
  cur_max   = 0U;
  gap_seen  = false;
  measuring = true;
  chSysUnlock();
  for (sec = 0U; sec < STATS_SECONDS; sec++) {
    chThdSleepMilliseconds(1000);
    chSysLock();
    hid_stats.count[sec]   = cur_count;
    hid_stats.min_gap[sec] = cur_min;
    hid_stats.max_gap[sec] = cur_max;
    hid_stats.seconds      = sec + 1U;
    cur_count = 0U;
    cur_min   = 0xFFFFFFFFU;
    cur_max   = 0U;
    chSysUnlock();
  }
  measuring = false;

  /* The results are complete, the device keeps running.*/
  hid_stats.status = 1U;
  print_results();
  while (true) {
    palToggleLine(LINE_LED1);
    chThdSleepMilliseconds(500);
  }
}
