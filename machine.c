#include <machine.h>
Machine * newMachine(MemoryMap * mm){
    requireInit(NULL);
    Machine * mach = palloc(sizeof(Machine));
    mach->pLength = 1; // System requires at least one peripheral slot
    mach->pCount=0;
    mach->p = palloc(sizeof(Peripheral*));
    mach->cLength = 1; // System requires at least one core slot
    mach->cCount=0;
    mach->cores = palloc(sizeof(CORE *));
    mach->mm = mm;
    return mach;
}
void destMachine(Machine * mach){
    requireInit();
    if (PSgetCFG().rDest){
        for (uint32_t i=0; i<mach->pCount; i++){
            mach->p[i]->dest(mach->p[i]);
        }
    }
    pfree(mach->p);
    pfree(mach->cores);
    pfree(mach);
}
void machAddP(Machine * mach, Peripheral * p){
    requireInit();
    for (uint32_t i=0; i<mach->pLength; i++){
        if (mach->p[i]==NULL){
            mach->p[i] = p;
            if (i>=mach->pCount) mach->pCount++;
            return;
        }
    }
    Peripheral ** tmp = mach->p;
    mach->pLength*=2;
    mach->p = pcalloc(mach->pLength, sizeof(Peripheral*));
    for (uint32_t i=0; i<mach->pCount; i++){
        mach->p[i]=tmp[i];
    }
    mach->p[mach->pCount]=p;
    mach->pCount++;
    pfree(tmp);
}
void machAddCore(Machine * mach, CORE * core){
    requireInit();
    for (uint32_t i=0; i<mach->cLength; i++){
        if (mach->cores[i]==NULL){
            mach->cores[i] = core;
            if (i>=mach->cCount) mach->cCount++;
            return;
        }
    }
    CORE ** tmp = mach->cores;
    mach->cLength*=2;
    mach->cores = pcalloc(mach->cLength, sizeof(CORE*));
    for (uint32_t i=0; i<mach->cCount; i++){
        mach->cores[i]=tmp[i];
    }
    mach->cores[mach->cCount]=core;
    mach->cCount++;
    pfree(tmp);
}