#include <potentialSpork.h>
#include <vm/riscv/riscv32.h>

CORE* newRiscV32hart(Machine * parent){
    requireInit(NULL);
    riscv32* obj = palloc(sizeof(riscv32));
    obj->memWrite=RiscV32memWrite;
    obj->memRead=RiscV32memRead;
    obj->extLen=1;
    obj->extCnt=0;
    obj->jump = RiscV32jump;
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
    switch (size&15){
        case 1:
            return mmRead8(self->parent->mm, addr);
            break;
        case 2:
            return mmRead16L(self->parent->mm, addr);
            break;
        case 4:
            return mmRead32L(self->parent->mm, addr);
            break;
    }
}
void RiscV32memWrite(CORE* self, uint32_t addr, uint32_t data, uint8_t size){
    switch (size&15){
        case 1:
            mmWrite8(self->parent->mm, addr, (uint8_t)(data&0xFF));
            break;
        case 2:
            mmWrite16L(self->parent->mm, addr, (uint16_t)(data&0xFFFF));
            break;
        case 4:
            mmWrite32L(self->parent->mm, addr, data);
            break;
    }
}

uint8_t RiscV32decode(CORE* self, uint32_t inst){
    riscv32* this = self->data;
    uint32_t rs1;
    uint32_t imm;
    uint32_t rs2;
    switch (inst&0b1111111){
        case 0b0110111: // lui
            this->regs.id[(inst>>7)&0b11111] = inst&0xFFFFF000;
            break;
        case 0b0010111: // auipc
            this->regs.id[(inst>>7)&0b11111] = (this->pc)+ (inst&0xFFFFF000);
            break;
        case 0b0010011:
            switch ((inst>>12)&0b111){
                case 0b000: // addi
                    this->regs.id[(inst>>7)&0b11111] = this->regs.id[(inst>>15)&0b11111] + ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0);
                    break;
                case 0b010: //slti
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0);
                    this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 < (int32_t)imm;
                    break;
                case 0b011: // sltiu
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0xFF) + (inst&(1<<31) ? 0xFFFFF000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 < imm;
                    break;
                case 0b100: //xori
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 ^ imm;
                    break;
                case 0b110: //ori
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 | imm;
                    break;
                case 0b111: //andi
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    imm = ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0);
                    this->regs.id[(inst>>7)&0b11111] = rs1 & imm;
                    break;
                case 0b001: //slli
                    rs1 = this->regs.id[(inst>>15)&0b11111];
                    rs2= ((inst>>20)&0b11111);
                    if (((inst>>7)&0b11111) == 0){
                        if (((inst>>15)&0b11111) == 0 && rs2 == 31) this->state.semiHost = 1;
                        else return 3;
                    }
                    else this->regs.id[(inst>>7)&0b11111] = rs1 << rs2;
                    break;
                case 0b101:
                    if (((inst>>25)&0b1111111) == 0b0100000) { //srai
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = ((inst>>20)&0b11111);
                        if (((inst>>7)&0b11111) == 0){
                            if ((inst>>15)&0b11111 == 0 && rs2 == 31) this->state.semiHost = 0;
                            else return 3;
                        }
                        else this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 >> (int32_t)rs2;
                    } else if (((inst>>25)&0b1111111) == 0b0000000){//srli
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = ((inst>>20)&0b11111);
                        this->regs.id[(inst>>7)&0b11111] = rs1 >> rs2;
                    } else return 2;
                    break;
            }
            break;
        case 0b0110011:
            rs1 = this->regs.id[(inst>>15)&0b11111];
            rs2 = this->regs.id[(inst>>20)&0b11111];
            switch((inst>>12)&0b111){
                case 0b000:
                    if ((inst>>25)==0b0000000) { // add
                        this->regs.id[(inst>>7)&0b11111] = rs1 + rs2;
                    } else if ((inst>>25)==0b0110000) { // sub
                        this->regs.id[(inst>>7)&0b11111] = rs1 - rs2;
                    } else return 2;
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
                    if (((inst>>25)&0b1111111) == 0b0100000) { //sra
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = this->regs.id[(inst>>20)&0b11111];
                        this->regs.id[(inst>>7)&0b11111] = (int32_t)rs1 >> (int32_t)(rs2&0b11111);
                    } else if (((inst>>25)&0b1111111) == 0b0000000) {//srl
                        rs1 = this->regs.id[(inst>>15)&0b11111];
                        rs2 = this->regs.id[(inst>>20)&0b11111];
                        this->regs.id[(inst>>7)&0b11111] = rs1 >> (rs2&0b11111);
                    } else return 2;
                    break;
                case 0b110: //or
                    this->regs.id[(inst>>7)&0b11111] = rs1 | rs2;
                    break;
                case 0b111: //and
                    this->regs.id[(inst>>7)&0b11111] = rs1 & imm;
                    break;
            }
            break;
        case 0b0000011:
            imm = ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0);
            rs1 = this->regs.id[(inst>>15)&0b11111];
            switch ((inst>>12)&0b111){
                case 0b000: //lb
                    rs2 = this->memRead(self, imm+rs1, 1);
                    this->regs.id[(inst>>7)&0b11111] = rs2+(rs2&(1<<7) ? 0xFFFFFF00:0);
                    break;
                case 0b001: //lh
                    rs2 = this->memRead(self, imm+rs1, 2);
                    this->regs.id[(inst>>7)&0b11111] = rs2+(rs2&(1<<15) ? 0xFFFF0000:0);
                    break;
                case 0b010: //lw
                    rs2 = this->memRead(self, imm+rs1, 4);
                    this->regs.id[(inst>>7)&0b11111] = rs2;
                    break;
                case 0b100: //lbu
                    rs2 = this->memRead(self, imm+rs1, 1);
                    this->regs.id[(inst>>7)&0b11111] = rs2;
                    break;
                case 0b101: //lhu
                    rs2 = this->memRead(self, imm+rs1, 2);
                    this->regs.id[(inst>>7)&0b11111] = rs2;
                    break;
                default:
                    return 2;
            }
        case 0b0100011:
            imm = ((inst>>20)&0xFE0) + ((inst>>7)&0b11111) + (inst&(1<<31) ? 0xFFFFF000:0);
            rs1 = this->regs.id[(inst>>15)&0b11111];
            rs2 = this->regs.id[(inst>>20)&0b11111];
            switch ((inst>>12)&0b111){
                case 0b000: //sb
                    this->memWrite(self, imm+rs1, rs2&0xFF, 1);
                    break;
                case 0b001: //sh
                    this->memWrite(self, imm+rs1, rs2&0xFFFF, 2);
                    break;
                case 0b010: //sw
                    this->memWrite(self, imm+rs1, rs2, 4);
                    break;
                default:
                    return 2;
            }
        case 0b1101111: //jal
            this->regs.id[(inst>>7)&0b11111] = this->pc+4;
            this->jump(self, ((inst>>20)&0x7FE) + ((inst>>9)&(1<<11)) + (inst&0x7F000) + (inst&(1<<31) ? 0xFFF00000:0), JMPDirect);
        case 0b1100111: //jalr
            if ((inst>>12)&0b111) return 2;
            rs1 = this->regs.id[(inst>>15)&0b11111];
            this->regs.id[(inst>>7)&0b11111] = this->pc+4;
            this->jump(self, rs1 + ((inst>>20)&0xFFF) + (inst&(1<<31) ? 0xFFFFF000:0), JMPIndirect);
        case 0b1100011:
            rs1 = this->regs.id[(inst>>15)&0b11111];
            rs2 = this->regs.id[(inst>>20)&0b11111];
            imm = (inst&(1<<31) ? 0xFFFFF000:0) + ((inst<<4)&0x800) + ((inst>>7)&0x1E) + ((inst>>20)&0x7E0);
            switch ((inst>>12)&0b111){
                case 0b000: // beq
                    if (rs1 == rs2) this->jump(self, this->pc+imm, JMPBranch);
                    break;
                case 0b001: // bne
                    if (rs1 != rs2) this->jump(self, this->pc+imm, JMPBranch);
                    break;
                case 0b100: // blt
                    if ((int32_t)rs1 < (int32_t)rs2) this->jump(self, this->pc+imm, JMPBranch);
                    break;
                case 0b101: // bge
                    if ((int32_t)rs1 >= (int32_t)rs2) this->jump(self, this->pc+imm, JMPBranch);
                    break;
                case 0b110: // bltu
                    if (rs1 < rs2) this->jump(self, this->pc+imm, JMPBranch);
                    break;
                case 0b111: // bgeu
                    if (rs1 >= rs2) this->jump(self, this->pc+imm, JMPBranch);
                    break;
                default:
                    return 2;
                    break;
            }
        case 0b1110011:
            if (inst==0x73) self->INT(self, RISCV32ECALL); // ecall
            else if (inst==0x100073) self->INT(self, RISCV32EBREAK); // ebreak
            break;
        case 0b0001111:
            if ((inst>>12)&0b111==0b000);
            else return 2;
            break;
        default:
            return 1;
    }
    return 0;
}
void RiscV32reset(CORE* self){
    riscv32 * this=self->data;
    this->pc = this->resetVec-4;
    for (uint32_t i=0; i<this->extCnt; i++){
        this->ext[i]->reset(self, this->ext[i]);
    }
}
void RiscV32exec(CORE* self){
    riscv32 * this=self->data;
    uint32_t inst = this->memRead(self, this->pc, 20);
    uint8_t status = RiscV32decode(self, inst);
    if (status != 0); // TODO: write exceptions
    if (status != 0);
    this->regs.names.zero = 0;
    this->pc+=4;
}
void RiscV32jump(CORE* self, uint32_t addr, uint8_t type){ // Normal implementation does not care about the type
    riscv32 * this=self->data;
    this->pc = addr - 4;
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
void RiscV32INT(CORE* self, uint32_t trapID){
    requireInit();
    riscv32* this = self->data;
    if (trapID & RISCV32INT) return; // Completely ignore interrupts
    if (trapID == 3) {
        if (this->state.semiHost) trap();
        else this->jump(self, 0x80000000, JMPInternal);
    } else this->jump(self, this->resetVec, JMPInternal);
}