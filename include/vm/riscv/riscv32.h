#ifndef ARCH_RISCV32_H
#include <bitwidth.h>
#define ARCH_RISCV32_H 0.0

#include <machine.h>

typedef struct riscv32 riscv32;
typedef struct riscv32E riscv32E;

#define RISCV32INT 1<<31 // Trap is an interrupt

#define RISCV32EBREAK 3
#define RISCV32ECALL 1<<30 // Technically, this is a reserved, however it will never be used. RiscV32PA corrects this to the proper exception

struct riscv32E {
    uint8_t extId;
    void (*reset)(CORE* core, riscv32E* self); // Called at processor reset
    uint8_t (*decode)(CORE* core, riscv32E* self, uint32_t inst); // Called to locate instructions
    void (*update)(CORE* core, riscv32E* self); // Called every frame, does not need to be defined
    void (*dest)(riscv32E* self); // Called to destroy the extension
    void * extraData;
};

struct riscv32 {
    union {
        struct {
            uint32_t zero, ra, sp, gp, tp, t0, t1, t2, s0, s1,a0, a1, a2, a3, a4, a5, a6, a7,
            s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, t3, t4, t5, t6;
        } names;
        uint32_t id[32];
    } regs;
    struct __attribute__((__packed__)) {
        // The following are allocated for custom use
        uint8_t state7: 1;
        uint8_t state6: 1;
        uint8_t state5: 1;
        uint8_t state4: 1;
        uint8_t state3: 1;
        uint8_t state2: 1;
        uint8_t state1: 1;
        uint8_t state0: 1;
        // The following are allocated for future use
        uint8_t state8: 1;
        uint8_t state9: 1;
        uint8_t stateA: 1;
        uint8_t stateB: 1;

        uint8_t privileged: 1; // System supports the privileged architecture.
        // Many extensions will refuse a core for which this is false
        uint8_t semiHost:1; // System is semi-hosted
        uint8_t wfi: 1; // Set to true if the hart is halted by the wfi or similar.
        uint8_t jmpLock: 1; // Set to true if a jmp to self lock is used and lock is enabled.
    } state;
    uint32_t pc;
    uint32_t resetVec;
    uint32_t (*memRead)(CORE* self, uint32_t addr, uint8_t size);
    void (*memWrite)(CORE* self, uint32_t addr, uint32_t data, uint8_t size);
    void (*jump)(CORE* self, uint32_t addr, uint8_t type);
    uint8_t extLen;
    uint8_t extCnt;
    riscv32E ** ext;
};

CORE* newRiscV32hart(Machine * parent);
uint8_t RiscV32decode(CORE* self, uint32_t inst);
// Returns 0 if the instruction was executed, 1 if it was not found, 2 if the exact function was not found
// 3 if it was identified as a hint, but the hint was not found. If in debug mode, this is logged,
// otherwise, 1 and 2 are the same, and 3 is treated as a noop if not found by the end.
void RiscV32addExt(CORE* self, riscv32E * ext);

// size+16 is an instruction fetch instead of a data read
// size+32 is an internal read or write
uint32_t RiscV32memRead(CORE* self, uint32_t addr, uint8_t size);
void RiscV32memWrite(CORE* self, uint32_t addr, uint32_t data, uint8_t size);
void RiscV32jump(CORE* self, uint32_t addr, uint8_t type);

void RiscV32reset(CORE* self);
void RiscV32exec(CORE* self);
void RiscV32destHart(CORE* self);
void RiscV32INT(CORE* self, uint32_t trapID);// Built in interrupt manager. Ignores interrupts, jumps to 0x80000000 for
// a breakpoint, and jumps to the reset vector for any other exception. If you wish to give a function to ecall/ebreak,
// a new one may be defined. riscv32PA requires that you call RiscV32PACatchException if you wish to use it.
#endif