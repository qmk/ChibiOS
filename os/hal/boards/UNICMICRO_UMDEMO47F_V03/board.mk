# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/UNICMICRO_UMDEMO47F_V03/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/UNICMICRO_UMDEMO47F_V03

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
