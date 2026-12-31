##############################################################################
# Build global options
# NOTE: Can be overridden externally.
#

# Compiler options here.
ifeq ($(USE_OPT),)
  USE_OPT = -O2 -ggdb -fomit-frame-pointer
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

# Target settings.
# The QingKe V3V is RV32IMAC with the Zba, Zbb, Zbc and Zbs bit manipulation
# extensions and an integer vector unit. The atomic instructions and the
# vector unit are not used, the port does not save the vector registers.
MCU  = rv32imc_zba_zbb_zbc_zbs

# Board files, the MCU part is selected by board.h.
BOARD ?= WCH_CH32V407V_EVT
ifeq ($(filter $(BOARD),WCH_CH32V407V_EVT MORIATELIERS_CH32V407RE),)
  $(error Select BOARD=WCH_CH32V407V_EVT or BOARD=MORIATELIERS_CH32V407RE)
endif

# Imported source files and paths.
CHIBIOS  := ../../..
CONFDIR  := ./cfg
BUILDDIR := ./$(if $(filter MORIATELIERS%,$(BOARD)),moriateliers_ch32v407re/)build
DEPDIR   := ./$(if $(filter MORIATELIERS%,$(BOARD)),moriateliers_ch32v407re/).dep

# Licensing files.
include $(CHIBIOS)/os/license/license.mk
# Startup files.
include $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/mk/startup_ch32v407.mk
# HAL-OSAL files (optional).
include $(CHIBIOS)/os/xhal/xhal.mk
include $(CHIBIOS)/os/xhal/ports/WCH/CH32V407/platform.mk
include $(CHIBIOS)/os/hal/boards/$(BOARD)/board.mk
# RTOS files (optional).
include $(CHIBIOS)/os/rt/rt.mk
include $(CHIBIOS)/os/common/ports/RISCV-QINGKE/compilers/GCC/mk/port.mk
# Auto-build files in ./source recursively.
include $(CHIBIOS)/tools/mk/autobuild.mk
# Other files (optional).
include $(CHIBIOS)/os/test/test.mk
include $(CHIBIOS)/test/rt/rt_test.mk
include $(CHIBIOS)/test/oslib/oslib_test.mk

# Define linker script file here. The device has either 512k of zero wait
# flash and 200k of RAM or 576k and 136k, selected by an option bit. An image
# this small linked for 136k of RAM runs in both cases, for the other script
# use CH32V407xE.ld.
LDSCRIPT= $(STARTUPLD)/CH32V407xE_RAM136k.ld

# C sources.
CSRC = $(ALLCSRC) \
       $(TESTSRC) \
       main.c

# C++ sources.
CPPSRC = $(ALLCPPSRC)

# List ASM source files here.
ASMSRC = $(ALLASMSRC)

# List ASM with preprocessor source files here.
ASMXSRC = $(ALLXASMSRC)

# Inclusion directories.
INCDIR = $(CONFDIR) $(ALLINC) $(TESTINC)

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
UDEFS = -DOOP_USE_LEGACY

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
