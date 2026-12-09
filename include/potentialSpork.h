#ifndef potentialSpork_H
#include "bitwidth.h"
// potentialSpork_H contains the current version string of potentialSpork_H. Specific VMs should define their own version strings, and
// it is recommended that various things should perform checks to ensure it is using a compatible version.
#define potentialSpork_H 0.0
extern uint8_t MemBusStatus;
#define MemFine 0
#define MemReadVoid 1 // It is up to the VM to identify what it should do in response to this message
#define MemWriteVoid 2 // Likely does not matter, but perhaps there is some odd behavior for this
#define MemMapCorrupted 3 // If a null pointer is found in the data field while the start field is not empty. Unless the VM expected this, this should immediately crash the program. To unmap something, use mmUnmap
// If a secured memory map is used, defined in SMemMap.h the following also can be used
#define MemReadLocked 4
#define MemWriteLocked 5 
#define MemReadIllegal 6 
#define MemWriteIllegal 7

struct Ram {
  uintmax_t size;
  uint8_t * data;
  uint8_t type;
};
struct Rom {
  uintmax_t size;
  const uint8_t * data;
  uint8_t type;
};
typedef union Memory {
  struct Ram ram;
  struct Rom rom;
} Memory;
typedef struct MemoryMap {
  uintmax_t size; // Maximum length before reallocation of the data structure
  uint32_t length; // Current length, beyond this, don't scan
  uint8_t addrSpace; // Total addressable address space, as a number of bits. Normal values are 8, 16, 20, 24, 28, 30, 32, 36, 40, and 48. 64 could theoretically exist, as could any other number, but they are not common.
  uintmax_t * start; // Starting addresses in memory map address space. Each one is checked against the address, if it is lower, then check the length of the memory.
  Memory ** data; // The maped Memory Segments.
} MemoryMap;
#define MemType_Rom 255 // Data points to the contents. Immutable.
#define MemType_GeneralRam 0 // Data points to the contents
#define MemType_MMIORam 1 // Data points to a MMIO struct
#define MemType_VideoRam 2 // Data points to a video card struct
// TODO define Memory, Ram, Rom, and MemoryMap functions.
Memory* newRam(uintmax_t, uint8_t);
Memory* newRom(uintmax_t, const uint8_t *);
MemoryMap* newMemMap(uintmax_t, uint32_t);
void mmMap(MemoryMap*, Memory*, uintmax_t);
void mmUnmap(MemoryMap*, uintmax_t); // Unmaps the first listed item in the map which includes that address.
void mmUnmapM(MemoryMap*, Memory*); // Locates and unmaps all instances of the stated memory region across the entire memory map.
void mmUnmapMA(MemoryMap*, Memory*, uintmax_t); // Locates and unmaps the instance of the stated memory region which crosses the address

uint8_t readMem(Memory *, uintmax_t);
void writeMem(Memory *, uintmax_t, uint8_t);
uint8_t mmRead8(MemoryMap*, uintmax_t);
void  mmWrite8(MemoryMap*, uintmax_t, uint8_t);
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
#endif
