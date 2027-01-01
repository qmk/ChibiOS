# List of the ChibiOS generic CH32H417 V5F RISC-V QingKe startup files.

STARTUPSRC =

STARTUPASM = $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/crt0_qingke.S \
             $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/vectors_qingke.S

STARTUPINC = $(CHIBIOS)/os/common/portability/GCC \
             $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC \
             $(CHIBIOS)/os/common/startup/RISCV-QINGKE/devices/CH32H417_V5F \
             $(CHIBIOS)/os/common/ports/RISCV-common/include

STARTUPLD  = $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/ld

# Next-line branch predictor, off by default. It has a hardware bug with the
# compressed instructions: MCU must not have the C extension, rules.mk checks
# the linked image. See RISCV_QINGKE_BRANCH_PREDICTOR in rvparams.h.
ifeq ($(USE_BRANCH_PREDICTOR),yes)
  DDEFS  += -DRISCV_QINGKE_BRANCH_PREDICTOR=1
  DADEFS += -DRISCV_QINGKE_BRANCH_PREDICTOR=1
  USE_NO_COMPRESSED_CHECK = yes
endif

# Shared variables
ALLXASMSRC += $(STARTUPASM)
ALLCSRC    += $(STARTUPSRC)
ALLINC     += $(STARTUPINC)
