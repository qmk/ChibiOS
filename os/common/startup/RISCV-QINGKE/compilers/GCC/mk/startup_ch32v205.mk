# List of the ChibiOS generic CH32V205 RISC-V QingKe startup files.

STARTUPSRC =

STARTUPASM = $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/crt0_qingke.S \
             $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/vectors_qingke.S

STARTUPINC = $(CHIBIOS)/os/common/portability/GCC \
             $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC \
             $(CHIBIOS)/os/common/startup/RISCV-QINGKE/devices/CH32V205 \
             $(CHIBIOS)/os/common/ports/RISCV-common/include

STARTUPLD  = $(CHIBIOS)/os/common/startup/RISCV-QINGKE/compilers/GCC/ld

# Shared variables
ALLXASMSRC += $(STARTUPASM)
ALLCSRC    += $(STARTUPSRC)
ALLINC     += $(STARTUPINC)
