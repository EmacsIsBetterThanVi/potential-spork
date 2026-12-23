#include <stdio.h>
#include <stdlib.h>
#include "test.h"
#include <potentialSpork.h>
#include <bitwidth.h>
int main(int argc, char ** argv){
    struct psconfig cfg = {0};
    cfg.psalloc = malloc;
    cfg.pscalloc = calloc;
    cfg.psfree = free;

    int a = PSInit(&cfg);
    if (a!=0){
        printf("PSInit failed: %i\n", a);
        return 1;
    }
    Memory* mem = newRam(4096, MemType_GeneralRam);
    startTest("memory write");
    for (int i=0; i<200; i++){
        writeMem(mem, 21*i, i);
        printf("Wrote to mem addr 0x%04x value 0x%02x\n", 21*i, i);
    }
    testElapsed("Memory write", "200 memWrite operations");
    
    startTest("memory read");
    for (int i=0; i<256; i++){
        printf("\n0x%04x ", i*16);
        for (int j=0; j<16; j++){
            printf("%02x ", readMem(mem, i*16+j));
        }
    }
    testElapsed("Memory read", "4096 memRead operations");
    
    MemoryMap* mm = newMemMap(65536, 16);
    startTest("memory map");
    for (int i=0; i<16; i++){
        mmMap(mm, mem, 4096*i);
        printf("Mem Mapped Region 0x%02x\n", i);
    }
    testElapsed("Memory map", "16 mmMap operations");
    
    startTest("memmap write");
    for(int i = 0; i<2048; i++){
        mmWrite16L(mm, i*2+256, i);
    }
    testElapsed("MemMap write", "2048 mmWrite16L operations");
    for (int i=0; i<256; i++){
        printf("\n0x%04x ", i*16);
        for (int j=0; j<16; j++){
            printf("%02x ", readMem(mem, i*16+j));
        }
    }
    startTest("memmap read");
    for(int i = 0; i<2048; i++){
        printf("Read value 0x%04x from 0x%04x\n", mmRead16L(mm, i*2+8192), i*2+8192);
    }
    testElapsed("MemMap read", "2048 mmRead16L operations");
    startTest("memmap formats");
    mmWrite8(mm, 0, 0x12);
    printf("Wrote 8bit value 0x12, ");
    printf("Read value 0x%02x\n", mmRead8(mm, 0));
    mmWrite16B(mm, 0, 0x1234);
    printf("Wrote 16bit value 0x1234 BigEndian, ");
    printf("Read value 0x%04x\n", mmRead16B(mm, 0));
    mmWrite16L(mm, 0, 0x1234);
    printf("Wrote 16bit value 0x1234 LittleEndian, ");
    printf("Read value 0x%04x\n", mmRead16L(mm, 0));
    mmWrite32B(mm, 0, 0x12345678);
    printf("Wrote 32bit value 0x12345678 BigEndian, ");
    printf("Read value 0x%08x\n", mmRead32B(mm, 0));
    mmWrite32L(mm, 0, 0x12345678);
    printf("Wrote 32bit value 0x12345678 LittleEndian, ");
    printf("Read value 0x%08x\n", mmRead32L(mm, 0));
    #ifdef __64BIT__
    mmWrite64B(mm, 0, 0x123456789ABCDEF0);
    printf("Wrote 64bit value 0x123456789ABCDEF0 BigEndian, ");
    printf("Read value 0x%lX\n", mmRead64B(mm, 0));
    mmWrite64L(mm, 0, 0x123456789ABCDEF0);
    printf("Wrote 64bit value 0x123456789ABCDEF0 LittleEndian, ");
    printf("Read value 0x%lX\n", mmRead64L(mm, 0));
    #endif
    testElapsed("MemMap formats", "all available read/write operations");
    startTest("memory unmap");
    for (int i=0; i<16; i++){
        mmUnmap(mm, 4096*i);
        printf("Mem Mapped Region 0x%02x\n", i);
    }
    testElapsed("Memory unmap", "16 mmUnmap operations");
    PSshutdown();
    return 0;
}