.PHONY: all
all: build/static/libpotentialSpork.a build/so/libpotentialSpork.so tests

CFLAGS := -Iinclude -g
CFILES := $(wildcard *.c)
ARCHS := $(wildcard vm/arch-*)
OFILESstatic = $(CFILES:%.c=build/static/%.o)
OFILESso = $(CFILES:%.c=build/so/%.o)

build/static:
	@mkdir -p build/static

build/so:
	@mkdir -p build/so

build/static/%.o: %.c include/%.h
	@gcc $(CFLAGS) -c $< -o $@

build/so/%.o: %.c include/%.h
	@gcc -fPIC $(CFLAGS) -c $< -o $@

build/static/libpotentialSpork.a: build/static $(OFILESstatic)
	@ar rcs build/static/libpotentialSpork.a $(OFILESstatic)

build/so/libpotentialSpork.so: build/so $(OFILESso)
	@gcc -shared -o build/so/libpotentialSpork.so $(OFILESso)

.PHONY: clean/static
clean/static:
	@rm -rf build/static

.PHONY: clean/so
clean/so:
	@rm -rf build/so

.PHONY: clean/tests
clean/tests:
	@rm -rf build/tests


.PHONY: clean
clean:
	@rm -rf build

.PHONY: clean/up
clean/up:
	@rm -rf build/so/*.o build/static/*.o build/tests/*.o

.PHONY: tests
tests:
	@make -f tests/Makefile