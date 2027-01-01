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

# The two cores have separate images. This one starts after a reset. With an
# address here it also starts the V5F, whose image must be programmed: 0x10000
# is the address of the linker scripts CH32H417_V5F*.ld, use it with the
# ch32h417_v5f target of this directory or of RT-QINGKE-KERNEL-TEST.
ifeq ($(USE_V5F_IMAGE),)
  USE_V5F_IMAGE =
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
# The QingKe V3F is RV32IMAFC with the Zba, Zbb, Zbc and Zbs bit manipulation
# extensions. The atomic instructions are left out, LR and SC were not
# measured, and so are the floating point ones, the port does not save the
# floating point registers.
MCU  = rv32imc_zba_zbb_zbc_zbs

# Imported source files and paths.
CHIBIOS  := ../../..
CONFDIR  := ./cfg/ch32h417_v3f
BUILDDIR := ./build/ch32h417_v3f
DEPDIR   := ./.dep/ch32h417_v3f

# Licensing files.
include $(CHIBIOS)/os/license/license.mk
# Startup files.
include $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/mk/startup_ch32h417_v3f.mk
# RTOS files (optional).
include $(CHIBIOS)/os/nil/nil.mk
include $(CHIBIOS)/os/common/ports/RISCV-QINGKE/compilers/GCC/mk/port.mk
# Auto-build files in ./source recursively.
include $(CHIBIOS)/tools/mk/autobuild.mk
# Other files (optional).
include $(CHIBIOS)/os/test/test.mk
include $(CHIBIOS)/test/nil/nil_test.mk
include $(CHIBIOS)/test/oslib/oslib_test.mk

# Define linker script file here
LDSCRIPT= $(STARTUPLD)/CH32H417_V3F.ld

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

# Inclusion directories. There is no HAL in this demo, the test framework
# gets its streams interface through the hal.h stand-in placed in the
# project directory, which is always searched first.
INCDIR = $(CONFDIR) $(ALLINC) $(TESTINC) $(CHIBIOS)/os/hal/include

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
# NOTE: The options tested by the port assembly code and the debug
#       options go in both UDEFS and UADEFS. The QingKe V3F runs the
#       compact mode only. chconf.h selects a 200Hz tick: the V5F slows the
#       code of this core in the flash, critical sections can exceed two
#       milliseconds.
# NOTE: The NIL and OSLIB suites together do not fit in the 64KB of flash
#       when compiled with -O0. Each suite alone does, the other one is left
#       out with UDEFS=-DTEST_RUN_OSLIB=FALSE or UDEFS=-DTEST_RUN_NIL=FALSE
#       on the command line.
UDEFS =
ifneq ($(USE_V5F_IMAGE),)
  override UDEFS += -DTEST_WAKE_V5F=$(USE_V5F_IMAGE)U
endif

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
