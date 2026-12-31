# List of all the board related files.
BOARDSRC = $(CHIBIOS)/os/hal/boards/MORIATELIERS_CH32V407RE/board.c

# Required include directories
BOARDINC = $(CHIBIOS)/os/hal/boards/MORIATELIERS_CH32V407RE

# Shared variables
ALLCSRC += $(BOARDSRC)
ALLINC  += $(BOARDINC)
