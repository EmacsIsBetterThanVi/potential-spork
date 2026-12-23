#ifndef MACHINE2_H
#define MACHINE2_H

// Machine.I.h is included, however because it does not exist outside of compile time, it is declared here
#ifndef MACHINE_H
#define MACHINE_H
typedef struct CORE CORE;
typedef struct Peripheral Peripheral;
typedef struct Machine Machine;
#endif

#include <potentialSpork.h>

struct CORE {
    void (*reset)(CORE* self); // Processor Reset
    void (*exec)(CORE* self); // Execute cycle
    void (*dest)(CORE* self); // Destructor
    void (*INT)(CORE* self, uint32_t trapID); // Interrupt
    Machine * parent;
    void * data;
};

struct Peripheral {
    void (*dest)(Peripheral* self);
    Machine * parent;
};

struct Machine {
    MemoryMap * mm; // Machine Memory
    uint16_t pLength;
    uint16_t pCount;
    Peripheral ** p; // Array of installed Peripherals
    uint8_t cLength;
    uint8_t cCount;
    CORE ** cores; // Machine Cores
    Machine * parent; // A machine which manages this one.
};

Machine * newMachine(MemoryMap * mm);
void machAddP(Machine * mach, Peripheral * p);
void machAddCore(Machine * mach, CORE * core);
void destMachine(Machine * mach);
#endif