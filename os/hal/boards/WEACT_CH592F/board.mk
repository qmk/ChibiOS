# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/WEACT_CH592F/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/WEACT_CH592F

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
