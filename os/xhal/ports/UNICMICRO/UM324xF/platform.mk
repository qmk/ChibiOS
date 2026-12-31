# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx/nvic.c \
               $(CHIBIOS)/os/xhal/ports/UNICMICRO/UM324xF/um32_isr.c \
               $(CHIBIOS)/os/xhal/ports/UNICMICRO/UM324xF/hal_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/xhal/ports/common/ARMCMx \
               $(CHIBIOS)/os/xhal/ports/UNICMICRO/UM324xF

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
include $(CHIBIOS)/os/xhal/ports/UNICMICRO/LLD/SYSTICKv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/UNICMICRO/LLD/GPIOv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/UNICMICRO/LLD/UARTv1/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
