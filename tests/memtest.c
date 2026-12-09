#include <stdio.h>
#include "test.h"
#include <potentialSpork.h>
int main(){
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
    startTest("memory unmap");
    for (int i=0; i<16; i++){
        mmUnmap(mm, 4096*i);
        printf("Mem Mapped Region 0x%02x\n", i);
    }
    testElapsed("Memory unmap", "16 mmUnmap operations");
    return 0;
}