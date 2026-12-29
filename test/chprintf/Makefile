# Native tests of both chprintf implementations and their memory streams.
CC ?= cc
CFLAGS ?= -Og -g -Wall -Wextra -Wundef -Wstrict-prototypes
CPPFLAGS += -DFALSE=0
BUILDDIR := build
HAL := ../../os/hal
OOP := ../../os/common/oop
PORT := ../../os/common/portability/GCC
STREAMS := $(HAL)/lib/streams

VARIANTS := default ll float ll-float
HAL_TESTS := $(addprefix $(BUILDDIR)/hal-,$(VARIANTS))
OOP_TESTS := $(addprefix $(BUILDDIR)/oop-,$(VARIANTS))
TESTS := $(HAL_TESTS) $(OOP_TESTS)

.PHONY: all check clean
all: $(TESTS)

$(HAL_TESTS): CPPFLAGS += -DTEST_OOP=0 -Icfg -I$(HAL)/include -I$(STREAMS)
$(HAL_TESTS): $(STREAMS)/chprintf.c $(STREAMS)/memstreams.c \
              $(STREAMS)/chprintf.h $(STREAMS)/memstreams.h cfg/hal.h \
              $(HAL)/include/hal_objects.h $(HAL)/include/hal_streams.h

$(OOP_TESTS): CPPFLAGS += -DTEST_OOP=1 -DOOP_USE_NOTHING -I$(OOP)/include \
                          -I$(PORT) -include ccportab.h
$(OOP_TESTS): $(OOP)/src/oop_chprintf.c $(OOP)/src/oop_memstreams.c \
              $(OOP)/src/oop_base_object.c $(OOP)/include/oop_chprintf.h \
              $(OOP)/include/oop_memstreams.h $(OOP)/include/oop_base_object.h \
              $(OOP)/include/oop_base_interface.h $(PORT)/ccportab.h \
              $(OOP)/include/oop_sequential_stream.h

$(filter %-ll %-ll-float,$(TESTS)): CPPFLAGS += -DCHPRINTF_USE_LONGLONG=1
$(filter %-float,$(TESTS)): CPPFLAGS += -DCHPRINTF_USE_FLOAT=1

$(TESTS): main.c Makefile
	@mkdir -p $(BUILDDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) $(LDFLAGS) -o $@

check: all
	@for test in $(TESTS); do echo $$test; $$test || exit 1; done

clean:
	rm -f $(TESTS) $(addsuffix .exe,$(TESTS))
	@-rmdir $(BUILDDIR) 2>/dev/null
