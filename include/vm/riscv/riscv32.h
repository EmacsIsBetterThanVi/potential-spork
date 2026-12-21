#ifndef ARCH_RISCV32_H
#include <bitwidth.h>
#define ARCH_RISCV32_H 0.0

#include <machine.h>

typedef struct riscv32 riscv32;
typedef struct riscv32E riscv32E;

struct riscv32E {
    void (*reset)(riscv32* core, riscv32E* self); // Called at processor reset
    void (*decode)(riscv32* core, riscv32E* self, uint32_t inst); // Called to locate instructions
    void (*update)(riscv32* core, riscv32E* self); // Called every frame, does not need to be defined
    void (*dest)(riscv32E* self); // Called to destroy the extension
    void * extraData;
};

struct riscv32 {
    union {
        struct {
            uint32_t zero, ra, sp, gp, tp, t0, t1, t2, s0, s1, a0, a1, a2, a3, a4, a5, a6, a7, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, t3, t4, t5, t6;
        } names;
        uint32_t id[32];
    } regs;
    uint32_t pc;
    uint32_t (*memRead)(CORE* self, uint32_t addr, uint8_t size);
    void (*memWrite)(CORE* self, uint32_t addr, uint32_t data, uint8_t size);
    void (*jump)(CORE* self, uint32_t addr, uint8_t type);
    uint8_t extLen;
    uint8_t extCnt;
    riscv32E ** ext;
};

CORE* newRiscV32hart(Machine * parent);
uint8_t RiscV32decode(CORE* self, uint32_t inst);
void RiscV32addExt(CORE* self, riscv32E * ext);

uint32_t RiscV32memRead(CORE* self, uint32_t addr, uint8_t size);
void RiscV32memWrite(CORE* self, uint32_t addr, uint32_t data, uint8_t size);
void RiscV32jump(CORE* self, uint32_t addr, uint8_t type);
#define JMPD 0;
#define JMPI 1;

void RiscV32reset(CORE* self);
void RiscV32exec(CORE* self);
void RiscV32destHart(CORE* self);
void RiscV32INT(CORE* self, uint32_t trapID);
#endif