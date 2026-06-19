#include <stdint.h>
#include "instructions.h"
#include "memory.h"

// sign extending function
    int32_t sign_extend_12_to_32(uint32_t val) {
        return (int32_t)(val << 20) >> 20;
    }

// main calls from this decoder.c file
instruction_response decode(uint32_t instruction){
    instruction_response inst;
    inst.OP = (instruction & 0x7F);
    inst.RD = ((instruction >> 7) & 0x1F);
    inst.FUNCT3 = ((instruction >> 12) & 0x7);
    inst.RS1 = ((instruction >> 15) & 0x1F);
    inst.RS2 = ((instruction >> 20) & 0x1F);
    inst.FUNCT7 = ((instruction >> 25) & 0x7F);
    inst.IMM = ((instruction >> 20) & 0xFFF);
    inst.IMM = sign_extend_12_to_32(inst.IMM);

    // Instruction identifing logic
    if(inst.OP == 0x33){
        // Check for R type instructions
        if(inst.FUNCT7 == 0x00){
            if(inst.FUNCT3 == 0x0){inst.identity = ADD;}
            else if(inst.FUNCT3 == 0x1){inst.identity = SLL;}
            else if(inst.FUNCT3 == 0x2){inst.identity = SLT;}
            else if(inst.FUNCT3 == 0x3){inst.identity = SLTU;}
            else if(inst.FUNCT3 == 0x4){inst.identity = XOR;}
            else if(inst.FUNCT3 == 0x5){inst.identity = SRL;}
            else if(inst.FUNCT3 == 0x6){inst.identity = OR;}
            else if(inst.FUNCT3 == 0x7){inst.identity = AND;}
            else{inst.identity = INST_UNKNOWN;}
        }
        else if(inst.FUNCT7 == 0x20){
            if(inst.FUNCT3 == 0x0){inst.identity = SUB;}
            else if(inst.FUNCT3 == 0x5){inst.identity = SRA;}
            else{inst.identity = INST_UNKNOWN;}
        }
    }
    else if(inst.OP == 0x13){
        // Check for I type instruction
        if(inst.FUNCT3 == 0x0){inst.identity = ADDI;}
        else if(inst.FUNCT3 == 0x1){inst.identity = SLLI;}
        else if(inst.FUNCT3 == 0x2){inst.identity = SLTI;}
        else if(inst.FUNCT3 == 0x3){inst.identity = SLTIU;}
        else if(inst.FUNCT3 == 0x4){inst.identity = XORI;}
        // Zara sa special case for these two below. func3 of both is same so,
        // Bit 30 is used to identifiy them
        else if(inst.FUNCT3 == 0x5){
            if((instruction >> 30) & 0x1){
                inst.identity = SRAI;
            }else{inst.identity = SRLI;}
        }
        else if(inst.FUNCT3 == 0x6){inst.identity = ORI;}
        else if(inst.FUNCT3 == 0x7){inst.identity = ANDI;}
        else{inst.identity = INST_UNKNOWN;}
    }
return inst;
}