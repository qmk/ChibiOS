# List of the ChibiOS RISC-V QingKe port files.

# Dependencies.
include $(CHIBIOS)/os/common/portability/GCC/ccportab.mk
include $(CHIBIOS)/os/common/ports/RISCV-common/riscv-common.mk

PORTSRC = $(CHIBIOS)/os/common/ports/RISCV-QINGKE/chcore.c \
          $(CHIBIOS)/os/common/ports/RISCV-QINGKE/compilers/GCC/vectors_riscv.c

PORTASM = $(CHIBIOS)/os/common/ports/RISCV-QINGKE/compilers/GCC/chcoreasm.S

PORTINC = $(CHIBIOS)/os/common/ports/RISCV-QINGKE

# Shared variables
ALLXASMSRC += $(PORTASM)
ALLCSRC    += $(PORTSRC)
ALLINC     += $(PORTINC)
