//#include <stdlib.h>
#include <potentialSpork.h>
#include <MMIO.h>
#include <videoCard.h>
uint8_t MemBusStatus[8] = {0, 0, 0, 0, 0, 0, 0, 0};
// Config
static struct psconfig config;
static _Bool initialized = 0;
_Bool isPSInit(){
    return initialized;
}

void PSshutdown(){ 
    struct psconfig zero = {0};
    config = zero;
    initialized = 0;
    // If potentialSpork gets file reading capabilities (requesting file handles and processing their data)
    // this will close them. Similarly, it will destruct every core which has been loaded, and possibly everything
    // else, if it adds that they are registered. If this is added, it will be possible to disable it in the config
    // perventing this on the next shutdown.
}

uint8_t PSInit(struct psconfig *cfg){
    uint8_t failed=0;
    if (cfg->psfree == NULL || cfg->psalloc == NULL || cfg->pscalloc == NULL) failed |= PSINIT_NULL_FUNC;
    if (cfg->raise == NULL && cfg->reqDBG) failed |= PSINIT_NULL_TRAP;
    if (failed){
        PSshutdown(); // Init/reInit failed, check return value.
    } else {
        config = *cfg;
        initialized = 1; // Init succeeded, done as the end to ensure a failure prevents it from being reached.
    }
    return failed;
}

struct psconfig PSgetCFG(){
    return config;
}
// End Config
void trap(){
    if (PSgetCFG().reqDBG) config.raise(config.TRAP);
}

Memory* newRam(uintmax_t size, uint8_t type){
    if (!initialized) return NULL;
    Memory* mem = palloc(sizeof(Memory));
    mem->type = type;
    mem->size = size;
    mem->len = size;
    mem->data = pcalloc(size, 1);
    return mem;
}
Memory* newRom(uintmax_t size, uint8_t * data, uintmax_t romLen){
    if (!initialized) return NULL;
    Memory* mem = palloc(sizeof(Memory));
    mem->type = MemType_Rom;
    mem->size = size;
    mem->len = romLen;
    mem->data = data;
    return mem;
}
void destMemory(Memory * mem){
    if (!initialized) return;
    switch (mem->type){
        case MemType_GeneralRam:
            pfree(mem->data);
            break;
        case MemType_VideoRam:
            ((VideoCard*)(mem->data))->dest((VideoCard*)(mem->data));
            pfree(mem->data);
            break;
        case MemType_MMIORam:
            ((MMIO*)(mem->data))->dest((MMIO*)(mem->data));
            pfree(mem->data);
            break;
    }
    pfree(mem);
}
uint8_t readMem(Memory * mem, uintmax_t addr) {
    if (!initialized) return 0;
    if (addr>=(mem->size) || addr>=mem->len) return 0;
    switch (mem->type){
      case 1:
        return ((MMIO*)(mem->data))->read((MMIO*)(mem->data), addr);
        break;
      case 2:
        return ((VideoCard*)(mem->data))->read((VideoCard*)(mem->data), addr);
        break;
      default:
        return mem->data[addr];
    }
}
void writeMem(Memory * mem, uintmax_t addr, uint8_t data){
    if (!initialized) return;
    if (addr>=(mem->size) || addr>=mem->len) return;
    switch (mem->type){
        case 1:
          ((MMIO*)(mem->data))->write((MMIO*)(mem->data), addr, data);
          break;
        case 2:
          ((VideoCard*)(mem->data))->write((VideoCard*)(mem->data), addr, data);
          break;
        case 255:
          break;
        default:
          mem->data[addr]=data;
    }
}
// uint8_t readMemory(Memory * mem, uintmax_t addr) {
//   switch (mem->type){
//     case MemType_VideoRam:
//       break;
//     case MemType_MMIORam:
//       break;
//     default:
//       return readMem(mem, addr);
//       break;
//   }
// }
// void writeMemory(Memory * mem, uintmax_t addr, uint8_t data){
//   switch (mem->type){
//     case MemType_Rom: // No error, but prevent writing.
//       break;
//     case MemType_VideoRam:
//       break;
//     case MemType_MMIORam:
//       break;
//     default:
//       return writeMem(mem, addr, data);
//       break;
//   }
// }
MemoryMap* newMemMap(uintmax_t size, uint32_t expected){
    if (!initialized) return NULL;
  MemoryMap* mm = palloc(sizeof(MemoryMap));
  mm->length=0;
  mm->addrSpace=size;
  mm->size = expected;
  mm->start = pcalloc(expected, sizeof(uintmax_t));
  mm->data = pcalloc(expected, sizeof(Memory*));
  return mm;
}
void mmMap(MemoryMap* mm, Memory* mem, uintmax_t addr){
    if (!initialized) return;
    for (uint32_t i=0; i<mm->size; i++){
      if (mm->start[i]==0 && mm->data[i]==NULL){
          mm->start[i] = addr;
          mm->data[i] = mem;
          if (i>=mm->length) mm->length++;
          return;
      }
    }
    Memory ** data = mm->data;
    uintmax_t * start = mm->start;
    mm->size*=2;
    mm->data = pcalloc(mm->size, sizeof(Memory*));
    mm->start = pcalloc(mm->size, sizeof(uintmax_t));
    for (uint32_t i=0; i<mm->length; i++){
      mm->data[i]=data[i];
      mm->start[i]==start[i];
    }
    mm->data[mm->length] = mem;
    mm->start[mm->length] = addr;
    mm->length++;
    pfree(data);
    pfree(start);
}
void mmUnmap(MemoryMap* mm, uintmax_t addr){
    if (!initialized) return;
    for (uint32_t i=0; i<mm->length; i++){
        if (mm->start[i]<=addr && mm->data[i]!=NULL){
            if ((mm->data[i]->size+mm->start[i])>addr){
                mm->data[i]=NULL;
                mm->start[i]=0;
                return;
            }
        }
    }
}
void mmUnmapM(MemoryMap* mm, Memory* mem){
    if (!initialized) return;
    for (uint32_t i=0; i<mm->length; i++){
        if (mm->data[i]==mem){
            mm->data[i]=NULL;
            mm->start[i]=0;
        }
    }

}
void mmUnmapMA(MemoryMap* mm, Memory* mem, uintmax_t addr){
    if (!initialized) return;
    for (uint32_t i=0; i<mm->length; i++){
            if (mm->start[i]<=addr && mm->data[i]==mem){
                if ((mm->data[i]->size+mm->start[i])>addr){
                    mm->data[i]=NULL;
                    mm->start[i]=0;
                }
            }

        }
}
void destMemoryMap(MemoryMap * mm){
    if (!initialized) return;
    if (config.rDest) {
        for (uint32_t i=0; i<mm->length; i++){
            if (mm->data[i]!=NULL) destMemory(mm->data[i]);
        }
    }
    pfree(mm->data);
    pfree(mm->start);
    pfree(mm);
}

uint8_t mmRead8I(MemoryMap* mm, uintmax_t addr, uint8_t mc){
    if (!initialized) return 0;
    for (uint32_t i=0; i<mm->length; i++){
        if (mm->start[i]<=addr){
            if(mm->data[i]==NULL){
                MemBusStatus[mc] = MemMapCorrupted;
                return 0;
            } else {
                if ((mm->data[i]->size+mm->start[i])>addr){
                    MemBusStatus[mc] = MemFine;
                    return readMem(mm->data[i], addr-mm->start[i]);
                }
            }
        }
    }
    MemBusStatus[mc] = MemReadVoid;
    return 0;
}
void  mmWrite8I(MemoryMap* mm, uintmax_t addr, uint8_t value, uint8_t mc){
    if (!initialized) return;
    for (uint32_t i=0; i<mm->length; i++){
         if (mm->start[i]<=addr){
            if(mm->data[i]==NULL){
                MemBusStatus[mc] = MemMapCorrupted;
                return;
            } else {
                if ((mm->data[i]->size+mm->start[i])>addr){
                    MemBusStatus[mc] = MemFine;
                    writeMem(mm->data[i], addr-mm->start[i], value);
                    return;
                }
            }
        }
    }
    MemBusStatus[mc] = MemWriteVoid;
    return;
}
uint16_t mmRead16L(MemoryMap* mm, uintmax_t addr){
    return mmRead8I(mm, addr, 0)+(mmRead8I(mm, addr+1, 1)*256);
}
void  mmWrite16L(MemoryMap* mm, uintmax_t addr, uint16_t value){
    mmWrite8I(mm, addr, value&255, 0);
    mmWrite8I(mm, addr+1, (value>>8)&255, 1);
}
uint32_t mmRead32L(MemoryMap* mm, uintmax_t addr){
    return mmRead8I(mm, addr, 0)+(mmRead8I(mm, addr+1, 1)*(1<<8))+(mmRead8I(mm, addr+2, 2)*(1<<16))+(mmRead8I(mm, addr+3, 3)*(1<<24));
}
void  mmWrite32L(MemoryMap* mm, uintmax_t addr, uint32_t value){
    mmWrite8I(mm, addr, value&255, 0);
    mmWrite8I(mm, addr+1, (value>>8)&255, 1);
    mmWrite8I(mm, addr+2, (value>>16)&255, 2);
    mmWrite8I(mm, addr+3, (value>>24)&255, 3);
}
uint64_t mmRead64L(MemoryMap* mm, uintmax_t addr){
    return mmRead8I(mm, addr, 0)+(mmRead8I(mm, addr+1, 1)*(1l<<8))+(mmRead8I(mm, addr+2, 2)*(1l<<16))+(mmRead8I(mm, addr+3, 3)*(1l<<24))+(mmRead8I(mm, addr+4, 4)*(1l<<32))+(mmRead8I(mm, addr+5, 5)*(1l<<40))+(mmRead8I(mm, addr+6, 6)*(1l<<48))+(mmRead8I(mm, addr+7, 7)*(1l<<56));
}
void  mmWrite64L(MemoryMap* mm, uintmax_t addr, uint64_t value){
    mmWrite8I(mm, addr, value&255, 0);
    mmWrite8I(mm, addr+1, (value>>8)&255, 1);
    mmWrite8I(mm, addr+2, (value>>16)&255, 2);
    mmWrite8I(mm, addr+3, (value>>24)&255, 3);
    mmWrite8I(mm, addr+4, (value>>32)&255, 4);
    mmWrite8I(mm, addr+5, (value>>40)&255, 5);
    mmWrite8I(mm, addr+6, (value>>48)&255, 6);
    mmWrite8I(mm, addr+7, (value>>56)&255, 7);
}

uint16_t mmRead16B(MemoryMap* mm, uintmax_t addr){
    return mmRead8I(mm, addr+1, 1)+(mmRead8I(mm, addr, 0)*(1<<8));
}
void  mmWrite16B(MemoryMap* mm, uintmax_t addr, uint16_t value){
    mmWrite8I(mm, addr+1, value&255, 1);
    mmWrite8I(mm, addr, (value>>8)&255, 0);
}
uint32_t mmRead32B(MemoryMap* mm, uintmax_t addr){
    return mmRead8I(mm, addr+3, 3)+(mmRead8I(mm, addr+2, 2)*(1<<8))+(mmRead8I(mm, addr+1, 1)*(1<<16))+(mmRead8I(mm, addr, 0)*(1<<24));
}
void  mmWrite32B(MemoryMap* mm, uintmax_t addr, uint32_t value){
    mmWrite8I(mm, addr+3, value&255, 3);
    mmWrite8I(mm, addr+2, (value>>8)&255, 2);
    mmWrite8I(mm, addr+1, (value>>16)&255, 1);
    mmWrite8I(mm, addr, (value>>24)&255, 0);
}
uint64_t mmRead64B(MemoryMap* mm, uintmax_t addr){
    return mmRead8I(mm, addr+7, 7)+(mmRead8I(mm, addr+6, 6)*(1l<<8))+(mmRead8I(mm, addr+5, 5)*(1l<<16))+(mmRead8I(mm, addr+4, 4)*(1l<<24))+(mmRead8I(mm, addr+3, 3)*(1l<<32))+(mmRead8I(mm, addr+2, 2)*(1l<<40))+(mmRead8I(mm, addr+1, 1)*(1l<<48))+(mmRead8I(mm, addr, 0)*(1l<<56));
}
void  mmWrite64B(MemoryMap* mm, uintmax_t addr, uint64_t value){
    mmWrite8I(mm, addr+7, value&255, 7);
    mmWrite8I(mm, addr+6, (value>>8)&255, 6);
    mmWrite8I(mm, addr+5, (value>>16)&255, 5);
    mmWrite8I(mm, addr+4, (value>>24)&255, 4);
    mmWrite8I(mm, addr+3, (value>>32)&255, 3);
    mmWrite8I(mm, addr+2, (value>>40)&255, 2);
    mmWrite8I(mm, addr+1, (value>>48)&255, 1);
    mmWrite8I(mm, addr, (value>>56)&255, 0);
}
