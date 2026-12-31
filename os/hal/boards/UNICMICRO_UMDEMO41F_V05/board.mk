# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/UNICMICRO_UMDEMO41F_V05/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/UNICMICRO_UMDEMO41F_V05

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
