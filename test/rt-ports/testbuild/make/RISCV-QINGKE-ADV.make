##############################################################################
# Build global options
# NOTE: Can be overridden externally.
#

ifeq ($(USE_OPT),)
  USE_OPT = -O2 -ggdb -fomit-frame-pointer -falign-functions=4
endif

ifeq ($(USE_COPT),)
  USE_COPT =
endif

ifeq ($(USE_CPPOPT),)
  USE_CPPOPT = -fno-rtti
endif

ifeq ($(USE_LINK_GC),)
  USE_LINK_GC = yes
endif

ifeq ($(USE_LDOPT),)
  USE_LDOPT =
endif

ifeq ($(USE_LTO),)
  USE_LTO = no
endif

ifeq ($(USE_VERBOSE_COMPILE),)
  USE_VERBOSE_COMPILE = no
endif

ifeq ($(USE_SMART_BUILD),)
  USE_SMART_BUILD = yes
endif

#
# Build global options
##############################################################################

##############################################################################
# Architecture or project specific options
#

ifeq ($(USE_PROCESS_STACKSIZE),)
  USE_PROCESS_STACKSIZE = 0x400
endif

ifeq ($(USE_EXCEPTIONS_STACKSIZE),)
  USE_EXCEPTIONS_STACKSIZE = 0x400
endif

#
# Architecture or project specific options
##############################################################################

##############################################################################
# Project, target, sources and paths
#

PROJECT = ch

MCU = rv32imc_zba_zbb_zbc_zbs

CHIBIOS  := ../../..
CONFDIR  := ./cfg
BUILDDIR := ./build/RISCV-QINGKE-ADV
DEPDIR   := ./.dep/RISCV-QINGKE-ADV

include $(CHIBIOS)/os/license/license.mk
include $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/mk/startup_ch32v205.mk
include $(CHIBIOS)/os/rt/rt.mk
include $(CHIBIOS)/os/common/ports/RISCV-QINGKE/compilers/GCC/mk/port.mk
include $(CHIBIOS)/tools/mk/autobuild.mk

LDSCRIPT = $(STARTUPLD)/CH32V205xC.ld

CSRC = $(ALLCSRC) \
       main.c

CPPSRC = $(ALLCPPSRC)
ASMSRC = $(ALLASMSRC)
ASMXSRC = $(ALLXASMSRC)

INCDIR = $(CONFDIR) $(ALLINC)

CWARN = -Wall -Wextra -Wundef -Wstrict-prototypes
CPPWARN = -Wall -Wextra -Wundef

#
# Project, target, sources and paths
##############################################################################

##############################################################################
# Start of user section
#

# The advanced mode of the port. The option is tested by the port assembly
# code too, it goes in both.
UDEFS = -DRISCV_QINGKE_SIMPLIFIED_PRIORITY=FALSE \
        -DCH_DBG_SYSTEM_STATE_CHECK=TRUE \
        -DCH_DBG_ENABLE_CHECKS=TRUE \
        -DCH_DBG_ENABLE_ASSERTS=TRUE \
        -DCH_DBG_ENABLE_STACK_CHECK=TRUE

UADEFS = -DRISCV_QINGKE_SIMPLIFIED_PRIORITY=FALSE \
         -DCH_DBG_SYSTEM_STATE_CHECK=TRUE \
         -DCH_DBG_ENABLE_CHECKS=TRUE \
         -DCH_DBG_ENABLE_ASSERTS=TRUE \
         -DCH_DBG_ENABLE_STACK_CHECK=TRUE
UINCDIR =
ULIBDIR =
ULIBS =

#
# End of user section
##############################################################################

##############################################################################
# Common rules
#

RULESPATH = $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/mk
include $(RULESPATH)/riscv-none-elf.mk
include $(RULESPATH)/rules.mk

#
# Common rules
##############################################################################
