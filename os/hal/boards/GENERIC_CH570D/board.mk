# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/GENERIC_CH570D/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/GENERIC_CH570D

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
