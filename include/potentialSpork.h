#ifndef potentialSpork_H
#include "bitwidth.h"
#include <stddef.h>
// potentialSpork_H contains the current version string of potentialSpork_H. Specific VMs should define their own version strings, and
// it is recommended that various things should perform checks to ensure it is using a compatible version.
#define potentialSpork_H 0.2
extern uint8_t MemBusStatus[8];
#define MemFine 0
#define MemReadVoid 1 // It is up to the VM to identify what it should do in response to this message of no mapped memory
#define MemWriteVoid 2 // Likely does not matter, but perhaps there is some odd behavior for this
#define MemMapCorrupted 3 // If a null pointer is found in the data field while the start field is not empty.
//Unless the VM expected this, this should immediately crash the program. To unmap something, use mmUnmap

#define JMPDirect 0 // Direct addressing jump
#define JMPIndirect 1 // Indirect addressing jump
#define JMPBranch 2 // Branch
#define JMPInternal 3 // System invoked jump

struct __attribute__((__packed__)) psconfig {
    void* (*psalloc)(size_t);
    void* (*pscalloc)(size_t, size_t);
    void (*psfree)(void*);
    int (*raise)(int);
    int TRAP;
    uint8_t reserved: 5;
    uint8_t reqDBG: 1; // If true, the system will request the debugger at certain points, raising trap to trigger it
    uint8_t lock: 1; // If true, the vm will stop execution until the cpu is able to run again.
    // This reduces cpu time and makes the system interrupt based instead of polling based.
    uint8_t rDest: 1; // Recursively deallocate children. If set to false, only deallocate things the
    // init function allocated, but while true, deallocate anything that you don't expect to be used again
    // Eg. destMachine deallocates the memory map, peripherals, and core, and destMemoryMap deallocates the memory regions.
    // the destFunctions of a core will deallocate any extensions, if set to be recursive, but leaves the Machine alone, even though
    // it contains a pointer to it for the parent.
};

_Bool isPSInit();
#define requireInit(value) if (!isPSInit()) return value

// Returns bits of the stages which failed.
#define PSINIT_NULL_FUNC 1 // One of psalloc, pscalloc, or psfree was not set, all of which are required
#define PSINIT_NULL_TRAP 2 // reqDBG is true, but raise was not set
uint8_t PSInit(struct psconfig * cfg);

struct psconfig PSgetCFG();

void PSshutdown();
#define palloc(size) PSgetCFG().psalloc(size)
#define pcalloc(count, size) PSgetCFG().pscalloc(count, size)
#define pfree(ptr) PSgetCFG().psfree(ptr)

typedef struct Memory {
    uintmax_t size; // Accessible simulated address space
    uintmax_t len; // Actual length of the data field, intended for program safety.
    uint8_t * data;
    uint8_t type;
} Memory;
typedef struct MemoryMap {
  uintmax_t size; // Maximum length before reallocation of the data structure
  uint32_t length; // Current length, beyond this, don't scan
  uint8_t addrSpace; // Total addressable address space, as a number of bits. Normal values are 8, 16, 20, 24, 28, 30, 32, 36, 40, and 48. 64 could theoretically exist, as could any other number, but they are not common.
  uintmax_t * start; // Starting addresses in memory map address space. Each one is checked against the address, if it is lower, then check the length of the memory.
  Memory ** data; // The mapped Memory Segments.
} MemoryMap;
#define MemType_Rom 255 // Data points to the contents. Immutable.
#define MemType_GeneralRam 0 // Data points to the contents
#define MemType_MMIORam 1 // Data points to a MMIO struct
#define MemType_VideoRam 2 // Data points to a video card struct
// TODO define Memory, Ram, Rom, and MemoryMap functions.
Memory* newRam(uintmax_t, uint8_t);
Memory* newRom(uintmax_t, uint8_t *, uintmax_t);
void destMemory(Memory * mem);
MemoryMap* newMemMap(uintmax_t, uint32_t);
void destMemoryMap(MemoryMap * mm);
void mmMap(MemoryMap*, Memory*, uintmax_t);
void mmUnmap(MemoryMap*, uintmax_t); // Unmaps the first listed item in the map which includes that address.
void mmUnmapM(MemoryMap*, Memory*); // Locates and unmaps all instances of the stated memory region across the entire memory map.
void mmUnmapMA(MemoryMap*, Memory*, uintmax_t); // Locates and unmaps the instance of the stated memory region which crosses the address

uint8_t readMem(Memory *, uintmax_t);
void writeMem(Memory *, uintmax_t, uint8_t);
uint8_t mmRead8I(MemoryMap*, uintmax_t, uint8_t);
void  mmWrite8I(MemoryMap*, uintmax_t, uint8_t, uint8_t);
#define mmRead8(mm, addr) mmRead8I(mm, addr, 0)
#define mmWrite8(mm, addr, value) mmWrite8I(mm, addr, value, 0)
uint16_t mmRead16L(MemoryMap*, uintmax_t);
void  mmWrite16L(MemoryMap*, uintmax_t, uint16_t);
uint32_t mmRead32L(MemoryMap*, uintmax_t);
void  mmWrite32L(MemoryMap*, uintmax_t, uint32_t);
uint64_t mmRead64L(MemoryMap*, uintmax_t);
void  mmWrite64L(MemoryMap*, uintmax_t, uint64_t);
uint16_t mmRead16B(MemoryMap*, uintmax_t);
void  mmWrite16B(MemoryMap*, uintmax_t, uint16_t);
uint32_t mmRead32B(MemoryMap*, uintmax_t);
void  mmWrite32B(MemoryMap*, uintmax_t, uint32_t);
uint64_t mmRead64B(MemoryMap*, uintmax_t);
void  mmWrite64B(MemoryMap*, uintmax_t, uint64_t);

void trap();
#endif
