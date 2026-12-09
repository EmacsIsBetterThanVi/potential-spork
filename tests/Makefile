.PHONY:
all: build/tests ofiles memtest

CFLAGS := -Iinclude -g
CFILES := $(wildcard tests/*.c)
OFILES := $(CFILES:tests/%.c=build/tests/%.o)
DIR := "build"
TEST := "$(DIR)/tests"

build/tests:
	@mkdir -p build/tests

build/tests/%.o: tests/%.c
	@gcc $(CFLAGS) -c $< -o $@

ofiles: $(OFILES)

memtest: $(OFILES)
	@gcc -o $(TEST)/memtest $(TEST)/memtest.o $(TEST)/test.o $(DIR)/static/libpotentialSpork.a