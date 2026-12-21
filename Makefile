ARCHS := $(wildcard vm/arch-*)

.PHONY: all fresh
all: libs archs tests

fresh: clean libs archs tests

CFLAGS := -Iinclude -g -Wno-shift-count-overflow
export CFLAGS
CFILES := $(wildcard *.c)
OFILESstatic = $(CFILES:%.c=build/static/%.o)
OFILESso = $(CFILES:%.c=build/so/%.o)

.PHONY: FORCE libs archs targets
FORCE:

targets:
	@echo "libs                                 - Makes both the static and shared libraries for potential spork"
	@echo "  build/static/libpotentialSpork.a   - Makes the static library for potential spork"
	@echo "  build/so/libpotentialSpork.so      - Makes the shared library for potential spork"
	@echo "clean                                - Deletes all build files for all libraries"
	@echo "  clean/static                       - Deletes all build files for the static libraries"
	@echo "  clean/so                           - Deletes all build files for the shared libraries"
	@echo "  clean/up                           - Deletes all intermediary files"
	@echo "  clean/tests                        - Deletes all built test files"
	@echo "tests                                - Makes all tests"
	@echo "  tests TARGET=[test name]           - Makes the specified test"
	@echo "  list-tests                         - Lists tests which can be built"
	@echo "archs                                - Makes all vm architectures"
	@echo "  vm/arch-[vm name]                  - Makes the specified vm architecture"
	@echo "  vm/arch-[vm name] TARGET=[target]  - Makes the specified target of the specified vm architecture"
	@echo "targets                              - Displays this message"
	@echo "all                                  - Runs libs, tests, and archs"
	@echo "fresh                                - Runs clean, libs, tests, and archs"

libs: build/static/libpotentialSpork.a build/so/libpotentialSpork.so

archs: $(ARCHS)

vm/arch-%: FORCE
	@make -f $@/Makefile $(TARGET)

build/static:
	@mkdir -p build/static

build/so:
	@mkdir -p build/so

build/static/%.o: %.c include/%.h
	@gcc $(CFLAGS) -c $< -o $@

build/so/%.o: %.c include/%.h
	@gcc -fPIC $(CFLAGS) -c $< -o $@

build/static/libpotentialSpork.a: build/static $(OFILESstatic)
	@ar rcs $@ $(OFILESstatic)

build/so/libpotentialSpork.so: build/so $(OFILESso)
	@gcc -shared -o $@ $(OFILESso)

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
	@rm -rf build/so/*.o build/so/vm/arch-*/*.o build/static/*.o build/static/vm/arch-*/*.o build/tests/*.o

.PHONY: tests
tests:
	@make -f tests/Makefile $(TARGET)

.PHONY: list-tests
list-tests:
	@make -f tests/Makefile list