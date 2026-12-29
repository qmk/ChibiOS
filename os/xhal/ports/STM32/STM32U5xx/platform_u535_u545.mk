# STM32U535/U545 (USB DRD).
# Device registry and clock-tree support for these variants is still pending.

# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx/nvic.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32U5xx/stm32_isr.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32U5xx/hal_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32U5xx

# Optional platform files.
ifeq ($(USE_SMART_BUILD),yes)

# Configuration files directory.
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
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/ADCv8/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/DACv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/DMA3v1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/EXTIv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/FDCANv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/GPIOv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/I2Cv4/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/ICACHEv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/OCTOSPIv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RCCv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RNGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RTCv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SDMMCv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SPIv4/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SYSTICKv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/TIMv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/USARTv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/USBv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/xWDGv1/driver.mk

# Shared variables.
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
