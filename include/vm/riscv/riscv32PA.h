#ifndef ARCH_RISCV32PA_H
#include <bitwidth.h>
#include <machine.I.h>
#include <vm/riscv/riscv32.h>

#define RISCV32ECALLU 8
#define RISCV32ECALLS 9
#define RISCV32ECALLM 11

riscv32E* newriscv32PA(riscv32* core);
#endif