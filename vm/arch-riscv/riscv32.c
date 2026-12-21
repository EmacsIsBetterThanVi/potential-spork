#include <potentialSpork.h>
#include <vm/riscv/riscv32.h>

CORE* newRiscV32hart(Machine * parent){
    requireInit(NULL);
    riscv32* obj = palloc(sizeof(riscv32));
    obj->memWrite=RiscV32memWrite;
    obj->memRead=RiscV32memRead;
    obj->extLen=1;
    obj->extCnt=0;
    obj->ext = palloc(sizeof(riscv32E*));

    CORE* core = palloc(sizeof(CORE));
    core->parent = parent;
    core->reset=RiscV32reset;
    core->exec=RiscV32exec;
    core->dest=RiscV32destHart;
    core->INT=RiscV32INT;
    core->data = obj;
    return core;
}
uint32_t RiscV32memRead(CORE* self, uint32_t addr, uint8_t size){
    switch (size){
        case 8:
            return mmRead8(self->parent->mm, addr);
            break;
        case 16:
            return mmRead16L(self->parent->mm, addr);
            break;
        case 32:
            return mmRead32L(self->parent->mm, addr);
            break;
    }
}
void RiscV32memWrite(CORE* self, uint32_t addr, uint32_t data, uint8_t size){

}

/*Base ISA: add, sub, sll, slt, sltu, xor, srl, sra,or, and,
slli, sltiu, xori, srli, srai, ori, andi, lb, lh, lw, lbu, lhu
sb, sh, sw, beq, bne, slt, bge, bltu, bgeu, jal, jalr, ecall, ebreak*/
uint8_t RiscV32decode(CORE* self, uint32_t inst){
    riscv32* this = self->data;
    uint32_t rs1;
    uint32_t imm;
    uint32_t rs2;
    switch (inst&0b1111111){
        case 0b0110111: // lui
            this->regs.id[(inst>>7)&0b11111] = inst&0b11111111111111111111000000000000;
            break;
        case 0b0010111: // auipc
            this->regs.id[(inst>>7)&0b11111] = (this->pc)+ (inst&0b11111111111111111111000000000000);
            break;
        case 0b0010011:
            switch ((inst>>12)&0b111){
                case 0b000: // addi
                    this->regs.id[(inst>>7)&0b11111] = this->regs.id[(inst>>15)&0b11111] + ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    break;
                case 0b010: //slti
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 < (int32_t)imm;
                    break;
                case 0b011: // sltiu
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 < imm;
                    break;
                case 0b100: //xori
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 ^ imm;
                    break;
                case 0b110: //ori
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 | imm;
                    break;
                case 0b111: //andi
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 & imm;
                    break;
                case 0b001: //slli
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    rs2= ((inst>>20)&0b11111);
                    this->regs.id[(inst>>7)&0b11111] = rs1 << rs2;
                    break;
                case 0b101:
                    if (inst&(1<<30)) { //srai
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = ((inst>>20)&0b11111);
                        this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 >> (int32_t)rs2;
                    } else {//srli
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = ((inst>>20)&0b11111);
                        this->regs.id[(inst>>7)&0b11111] = rs1 >> rs2;
                    }
                    break;
            }
            break;
        case 0b0110011:
            rs1 = this->regs.id[(inst>>15)&0b11111];
            rs2 = this->regs.id[(inst>>20)&0b11111];
            switch((inst>>12)&0b111){
                case 0b000:
                    if ((inst>>25)!=0b0110000) { // add
                        this->regs.id[(inst>>7)&0b11111] = rs1 + rs2;
                    } else { // sub
                        this->regs.id[(inst>>7)&0b11111] = rs1 - rs2;
                    }
                    break;
                case 0b001: // sll
                    this->regs.id[(inst>>7)&0b11111] = rs1 >> (rs2&0b11111);
                    break;
                case 0b010: // slt
                    this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 < (int32_t)rs2;
                    break;
                case 0b011: // sltu
                    this->regs.id[(inst>>7)&0b11111] = rs1 < rs2;
                    break;
                case 0b100: // xor
                    this->regs.id[(inst>>7)&0b11111] = rs1 ^ rs2;
                    break;
                case 0b101:
                    if (inst&(1<<30)) { //sra
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = this->regs.id[(inst>>20)&0b11111];
                        this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 >> (int32_t)(rs2&0b11111);
                    } else {//srl
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = this->regs.id[(inst>>20)&0b11111];
                        this->regs.id[(inst>>7)&0b11111] = rs1 >> (rs2&0b11111);
                    }
                    break;
                case 0b110: //or
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 | rs2;
                    break;
                case 0b111: //andi
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0b111111111111) + (inst&(1<<31) ? 0b11111111111111111111000000000000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 & imm;
                    break;
            }
            break;
    }
}
void RiscV32reset(CORE* self){

}
void RiscV32exec(CORE* self){

}
void RiscV32addExt(CORE* self, riscv32E * ext){
    requireInit();
    riscv32* this = self->data;
    for (uint32_t i=0; i<this->extLen; i++){
        if (this->ext[i]==NULL){
            this->ext[i] = ext;
            if (i>=this->extCnt) this->extCnt++;
            return;
        }
    }
    riscv32E ** tmp = this->ext;
    this->extLen*=2;
    this->ext = pcalloc(this->extLen, sizeof(riscv32E*));
    for (uint32_t i=0; i<this->extCnt; i++){
        this->ext[i]=tmp[i];
    }
    this->ext[this->extCnt]=ext;
    this->extCnt++;
    pfree(tmp);
}
void RiscV32destHart(CORE* self){
    requireInit();
    riscv32* this = self->data;
    if (PSgetCFG().rDest){
        for (uint32_t i=0; i<this->extCnt; i++){
            this->ext[i]->dest(this->ext[i]);
        }
    }
    pfree(this->ext);
    pfree(this);
    pfree(self);
}
void RiscV32INT(CORE* self, uint32_t trapID){ // Built in interrupt manager. riscv32PA defines one that does something, as opposed to just resetting the processor

}