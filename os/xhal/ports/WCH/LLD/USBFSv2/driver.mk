ifeq ($(USE_SMART_BUILD),yes)
ifneq ($(findstring HAL_USE_USB TRUE,$(HALCONF)),)
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/USBFSv2/hal_usb_lld.c
endif
else
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/USBFSv2/hal_usb_lld.c
endif

PLATFORMINC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/USBFSv2
