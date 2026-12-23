#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <signal.h>
#include "test.h"
#include <potentialSpork.h>
#include <machine.h>
#include <vm/riscv/riscv32.h>
#include <bitwidth.h>
uint8_t prog[] = {0x13, 0x10, 0xf0, 0x01, // SLLI x0, x0, 31
    0xb7, 0x50, 0x34, 0x12, // LUI x1, 0x12345
    0x93, 0x80, 0x80, 0x67, // ADDI x1, x1, 0x678
    0x93, 0x01, 0x80, 0x00, // ADDI x3, x0, 8
    //0x13, 0x02, 0x10, 0x00, // ADDI x4, x0, 1
    0x13, 0x01, 0x61, 0x01, // loop: ADDI x2, x2, 0x16
    0x93, 0x81, 0xf1, 0xff, // ADDI x3, x3, -1
    0xe3, 0x9c, 0x01, 0xfe, // BNE x3, x0, loop
    0x73, 0x00, 0x10, 0x00 // EBREAK
};
int main(int argc, char ** argv){
    struct psconfig cfg = {0};
    cfg.psalloc = malloc;
    cfg.pscalloc = calloc;
    cfg.psfree = free;
    cfg.raise = raise;
    cfg.reqDBG = 1;
    cfg.rDest = 1;
    cfg.TRAP = SIGTRAP;

    int a = PSInit(&cfg);
    if (a!=0){
        printf("PSInit failed: %i\n", a);
        return 1;
    }
    MemoryMap * mm = newMemMap(1<<32, 1);
    Memory * rom = newRom(65536, prog, 36);
    mmMap(mm, rom, 0);
    Machine * mach = newMachine(mm);
    CORE * riscv = newRiscV32hart(mach);
    machAddCore(mach, riscv);
    while(1){
        riscv->exec(riscv);
    }
    PSshutdown();
    return 0;
}