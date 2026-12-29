# STM32H7A3/B3/B0: OCTOSPI and RTCv3 peripherals.
# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx/nvic.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32H7xx/stm32_isr.c \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32H7xx/hal_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx \
               $(CHIBIOS)/os/xhal/ports/STM32/STM32H7xx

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
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/ADCv4/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/BDMAv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/CRYPv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/DACv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/DMAv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/ETHv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/EXTIv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/FDCANv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/GPIOv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/I2Cv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/MDMAv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/OCTOSPIv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/OTGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RCCv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RNGv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/RTCv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SDMMCv2/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SPIv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/SYSTICKv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/TIMv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/USARTv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/STM32/LLD/xWDGv1/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
