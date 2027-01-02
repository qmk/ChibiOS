# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/common/RISCV-QINGKE/pfic.c \
               $(CHIBIOS)/os/xhal/ports/common/RISCV-QINGKE/hal_st_lld.c \
               $(CHIBIOS)/os/xhal/ports/WCH/CH32V407/ch32_isr.c \
               $(CHIBIOS)/os/xhal/ports/WCH/CH32V407/hal_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/common/ext/WCH/CH32V407 \
               $(CHIBIOS)/os/xhal/ports/common/RISCV-QINGKE \
               $(CHIBIOS)/os/xhal/ports/WCH/CH32V407

# Optional platform files.
ifeq ($(USE_SMART_BUILD),yes)

# Configuration files directory
ifeq ($(XHALCONFDIR),)
  ifeq ($(CONFDIR),)
    XHALCONFDIR = .
  else
    XHALCONFDIR := $(CONFDIR)
  endif
endif

HALCONF := $(strip $(shell cat $(XHALCONFDIR)/xhalconf.h | grep -E "\#define"))

else
endif

# Drivers compatible with the platform.
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/ADCv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/CANv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/DACv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/DMAv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/ETHv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/GPIOv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/I2Cv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/IWDGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/PSRAMv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/RNGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/RTCv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/SPIv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/TIMv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/USARTv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/USBHSv2/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
