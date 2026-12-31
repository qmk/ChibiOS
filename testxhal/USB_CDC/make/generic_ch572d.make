##############################################################################
# Build global options
# NOTE: Can be overridden externally.
#

# Compiler options here.
ifeq ($(USE_OPT),)
  USE_OPT = -Os -ggdb -fomit-frame-pointer
endif

# C specific options here (added to USE_OPT).
ifeq ($(USE_COPT),)
  USE_COPT =
endif

# C++ specific options here (added to USE_OPT).
ifeq ($(USE_CPPOPT),)
  USE_CPPOPT = -fno-rtti
endif

# Enable this if you want the linker to remove unused code and data.
ifeq ($(USE_LINK_GC),)
  USE_LINK_GC = yes
endif

# Linker extra options here.
ifeq ($(USE_LDOPT),)
  USE_LDOPT =
endif

# Enable this if you want link time optimizations (LTO).
ifeq ($(USE_LTO),)
  USE_LTO = no
endif

# Enable this if you want to see the full log while compiling.
ifeq ($(USE_VERBOSE_COMPILE),)
  USE_VERBOSE_COMPILE = no
endif

# If enabled, this option makes the build process faster by not compiling
# modules not used in the current configuration.
# NOTE: Disabled because the debug options in chconf.h are meant to be
#       overridden from the command line, the smart build would not see
#       the overrides.
ifeq ($(USE_SMART_BUILD),)
  USE_SMART_BUILD = no
endif

#
# Build global options
##############################################################################

##############################################################################
# Architecture or project specific options
#

# Stack size to be allocated to the RISC-V process stack. This stack is
# the stack used by the main() thread.
ifeq ($(USE_PROCESS_STACKSIZE),)
  USE_PROCESS_STACKSIZE = 0x400
endif

# Stack size to the allocated to the RISC-V main/exceptions stack. This
# stack is used for processing interrupts and exceptions.
ifeq ($(USE_EXCEPTIONS_STACKSIZE),)
  USE_EXCEPTIONS_STACKSIZE = 0x400
endif

# Toolchain, riscv-none-elf (upstream GCC, xPack) or riscv32-wch-elf
# (MounRiver GCC).
ifeq ($(TOOLCHAIN),)
  TOOLCHAIN = riscv-none-elf
endif

#
# Architecture or project specific options
##############################################################################

##############################################################################
# Project, target, sources and paths
#

# Define project name here
PROJECT = ch

# OOP library parts.
OOPSELECT := base chprintf

# Target settings.
# Both D packages use the V3C compact core without atomic instructions.
MCU  = rv32imc
# CHIP selects the board, whose board.h selects the device.
CHIP ?= CH572D
ifeq ($(filter $(CHIP),CH572D CH570D),)
  $(error Select CHIP=CH572D or CHIP=CH570D)
endif

# Imported source files and paths.
CHIBIOS  := ../..
CONFDIR  := ./cfg/generic_ch572d
BUILDDIR := ./build/$(if $(filter CH570D,$(CHIP)),generic_ch570d,generic_ch572d)
DEPDIR   := ./.dep/$(if $(filter CH570D,$(CHIP)),generic_ch570d,generic_ch572d)

# Licensing files.
include $(CHIBIOS)/os/license/license.mk
# Startup files.
include $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/mk/startup_ch57x.mk
# HAL-OSAL files (optional).
include $(CHIBIOS)/os/xhal/xhal.mk
include $(CHIBIOS)/os/xhal/ports/WCH/CH572/platform.mk
include $(CHIBIOS)/os/hal/boards/GENERIC_$(CHIP)/board.mk
# RTOS files (optional).
include $(CHIBIOS)/os/rt/rt.mk
include $(CHIBIOS)/os/common/ports/RISCV-QINGKE/compilers/GCC/mk/port.mk
# Auto-build files in ./source recursively.
include $(CHIBIOS)/tools/mk/autobuild.mk
# Other files (optional).
include $(CHIBIOS)/os/xhal/lib/complex/serial-usb/hal_serial_usb.mk
include $(CHIBIOS)/os/various/xshell/xshell.mk

# Define linker script file here
LDSCRIPT= $(STARTUPLD)/CH57x.ld

# C sources.
CSRC = $(ALLCSRC) \
       $(CONFDIR)/portab.c \
       main.c

# C++ sources.
CPPSRC = $(ALLCPPSRC)

# List ASM source files here.
ASMSRC = $(ALLASMSRC)

# List ASM with preprocessor source files here.
ASMXSRC = $(ALLXASMSRC)

# Inclusion directories.
INCDIR = $(CONFDIR) $(ALLINC)

# Define C warning options here.
CWARN = -Wall -Wextra -Wundef -Wstrict-prototypes

# Define C++ warning options here.
CPPWARN = -Wall -Wextra -Wundef

#
# Project, target, sources and paths
##############################################################################

##############################################################################
# Start of user section
#

# List all user C define here, like -D_DEBUG=1
UDEFS = -DOOP_USE_LEGACY -DXSHELL_CMD_TEST_ENABLED=FALSE

# Define ASM defines here
UADEFS =

# List all user directories here
UINCDIR =

# List the user directory to look for the libraries here
ULIBDIR =

# List all user libraries here
ULIBS =

#
# End of user section
##############################################################################

##############################################################################
# Common rules
#

RULESPATH = $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/mk
include $(RULESPATH)/$(TOOLCHAIN).mk
include $(RULESPATH)/rules.mk

#
# Common rules
##############################################################################
