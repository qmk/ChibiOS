# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/GENERIC_CH585M/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/GENERIC_CH585M

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
