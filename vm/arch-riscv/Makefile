VM := riscv
all: build/static/vm/arch-$(VM)/libpotentialSpork-$(VM).a build/so/vm/arch-$(VM)/libpotentialSpork-$(VM).so
CFILES := $(wildcard vm/arch-riscv/*.c)
OFILESstatic = $(CFILES:%.c=build/static/%.o)
OFILESso = $(CFILES:%.c=build/so/%.o)

build/static/vm/arch-$(VM):
	@mkdir -p $@

build/so/vm/arch-$(VM):
	@mkdir -p $@

build/static/vm/arch-$(VM)/%.o: vm/arch-$(VM)/%.c include/vm/$(VM)/%.h
	@gcc $(CFLAGS) -c $< -o $@

build/so/vm/arch-$(VM)/%.o: vm/arch-riscv/%.c include/vm/$(VM)/%.h
	@gcc -fPIC $(CFLAGS) -c $< -o $@

build/so/vm/arch-$(VM)/libpotentialSpork-$(VM).so: build/so/vm/arch-$(VM) $(OFILESso)
	@gcc -shared -o $@ $(OFILESso)

build/static/vm/arch-$(VM)/libpotentialSpork-$(VM).a: build/static/vm/arch-$(VM) $(OFILESstatic)
	@ar rcs $@ $(OFILESstatic)