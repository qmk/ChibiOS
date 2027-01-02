# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx/nvic.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32L4xx+/stm32_isr.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32L4xx+/hal_lld.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32L4xx+/hal_efl_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32L4xx+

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
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/ADCv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/CANv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/DACv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/DMAv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/EXTIv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/GPIOv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/I2Cv4/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/OCTOSPIv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/OTGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RCCv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RNGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RTCv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SDMMCv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SPIv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SYSTICKv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/TIMv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/USARTv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/xWDGv1/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
