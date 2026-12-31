# Required platform files.
PLATFORMSRC := $(CHIBIOS)/os/xhal/ports/common/RISCV-QINGKE/pfic.c \
               $(CHIBIOS)/os/xhal/ports/common/RISCV-QINGKE/hal_st_lld.c \
               $(CHIBIOS)/os/xhal/ports/WCH/CH572/ch5_isr.c \
               $(CHIBIOS)/os/xhal/ports/WCH/CH572/hal_lld.c

# Required include directories.
PLATFORMINC := $(CHIBIOS)/os/common/ext/WCH/CH572 \
               $(CHIBIOS)/os/xhal/ports/common/RISCV-QINGKE \
               $(CHIBIOS)/os/xhal/ports/WCH/CH572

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

HALCONF := $(strip $(shell grep -E "\#define" $(XHALCONFDIR)/xhalconf.h))
endif

# Drivers compatible with the platform.
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/GPIOv3/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/BLERADIOv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/UARTv1/driver.mk
include $(CHIBIOS)/os/xhal/ports/WCH/LLD/USBFSv2/driver.mk

# Shared variables
ALLCSRC += $(PLATFORMSRC)
ALLINC  += $(PLATFORMINC)
