.PHONY: all
all: build/tests memtest riscv32

.PHONY: list
list:
	@echo "memtest     - Tests various properties about memory"
	@echo "riscv32     - Tests the riscv32 architecture build."

build/tests:
	@mkdir -p build/tests

build/tests/%.o: tests/%.c
	@gcc $(CFLAGS) -c $< -o $@

memtest: build/tests build/tests/test.o build/tests/memtest.o
	@gcc -o build/tests/memtest build/tests/memtest.o build/tests/test.o build/static/libpotentialSpork.a

riscv32: build/tests build/tests/test.o build/tests/riscv32.o
	@gcc -o build/tests/riscv32 build/tests/riscv32.o build/tests/test.o build/static/libpotentialSpork.a build/static/vm/arch-riscv/libpotentialSpork-riscv.a
