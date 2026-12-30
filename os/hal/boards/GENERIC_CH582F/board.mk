# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/GENERIC_CH582F/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/GENERIC_CH582F

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
