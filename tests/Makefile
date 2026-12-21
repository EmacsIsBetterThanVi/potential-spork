.PHONY: all
all: build/tests memtest

CFILES := $(wildcard tests/*.c)
OFILES := $(CFILES:tests/%.c=build/tests/%.o)
DIR := "build"
TEST := "$(DIR)/tests"

.PHONY: list
list:
	@echo "memtest     - Tests various properties about memory"

build/tests:
	@mkdir -p build/tests

build/tests/%.o: tests/%.c
	@gcc $(CFLAGS) -c $< -o $@

memtest: build/tests $(OFILES)
	@gcc -o $(TEST)/memtest $(TEST)/memtest.o $(TEST)/test.o $(DIR)/static/libpotentialSpork.a