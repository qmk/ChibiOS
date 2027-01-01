# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/hal/ports/common/ARMCMx/nvic.c \
               $(CHIBIOS)/os/hal/ports/UNICMICRO/common/UM324xF/um32_clocks.c \
               $(CHIBIOS)/os/hal/ports/UNICMICRO/UM324xF/um32_isr.c \
               $(CHIBIOS)/os/hal/ports/UNICMICRO/UM324xF/hal_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/hal/ports/common/ARMCMx \
               $(CHIBIOS)/os/hal/ports/UNICMICRO/UM324xF \
               $(CHIBIOS)/os/hal/ports/UNICMICRO/common/UM324xF \
               $(CHIBIOS)/os/hal/ports/UNICMICRO/common/LLD

# Optional platform files.
ifeq ($(USE_SMART_BUILD),yes)

# Configuration files directory
ifeq ($(HALCONFDIR),)
  ifeq ($(CONFDIR),)
    HALCONFDIR = .
  else
    HALCONFDIR := $(CONFDIR)
  endif
endif

HALCONF := $(strip $(shell cat $(HALCONFDIR)/halconf.h | grep -E "\#define"))

else
endif

# Drivers compatible with the platform.
include $(CHIBIOS)/os/hal/ports/UNICMICRO/LLD/SYSTICKv1/driver.mk
include $(CHIBIOS)/os/hal/ports/UNICMICRO/LLD/GPIOv1/driver.mk
include $(CHIBIOS)/os/hal/ports/UNICMICRO/LLD/UARTv1/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
