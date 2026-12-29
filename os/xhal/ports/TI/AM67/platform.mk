# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/TI/AM67/hal_lld.c \
               $(CHIBIOS)/os/xhal/ports/TI/AM67/am67_sci.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/xhal/ports/TI/AM67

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
include $(CHIBIOS)/os/xhal/ports/TI/LLD/DMTIMERv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/TI/LLD/UARTv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/TI/LLD/MCSPIv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/TI/LLD/I2Cv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/TI/LLD/MBOXv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/TI/LLD/PWMv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/TI/LLD/RTIv1/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
