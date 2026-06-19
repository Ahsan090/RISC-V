#include "instructions.h"
#include "memory.h"
#include <stdio.h>

void execute(instruction_response inst){
    switch(inst.identity){
        case ADD:
            registers[inst.RD] = registers[inst.RS1] + registers[inst.RS2];
            registers[0] = 0;
            break;
        case ADDI:
            registers[inst.RD] = registers[inst.RS1] + inst.IMM;
            registers[0] = 0;
            break;
        case SUB:
            registers[inst.RD] = registers[inst.RS1] - registers[inst.RS2];
            registers[0] = 0;
            break;
        case AND:
            registers[inst.RD] = registers[inst.RS1] & registers[inst.RS2];
            registers[0] = 0;
            break;
        case ANDI:
            registers[inst.RD] = registers[inst.RS1] & inst.IMM;
            registers[0] = 0;
            break;
        case OR:
            registers[inst.RD] = registers[inst.RS1] | registers[inst.RS2];
            registers[0] = 0;
            break;
        case ORI:
            registers[inst.RD] = registers[inst.RS1] | inst.IMM;
            registers[0] = 0;
            break;
        case XOR:
            registers[inst.RD] = registers[inst.RS1] ^ registers[inst.RS2];
            registers[0] = 0;
            break;
        case XORI:
            registers[inst.RD] = registers[inst.RS1] ^ inst.IMM;
            registers[0] = 0;
            break;
        case SLL:
            registers[inst.RD] = registers[inst.RS1] << registers[inst.RS2];
            registers[0] = 0;
            break;
        case SLLI:
            registers[inst.RD] = registers[inst.RS1] << inst.IMM;
            registers[0] = 0;
            break;
        case SRL:
            registers[inst.RD] = registers[inst.RS1] >> registers[inst.RS2];
            registers[0] = 0;
            break;
        case SRLI:
            registers[inst.RD] = registers[inst.RS1] >> inst.IMM;
            registers[0] = 0;
            break;
        case SRA:
            registers[inst.RD] = (int32_t)registers[inst.RS1] >> registers[inst.RS2];
            registers[0] = 0;
            break;
        case SRAI:
            registers[inst.RD] = (int32_t)registers[inst.RS1] >> inst.IMM;
            registers[0] = 0;
            break;
        case SLT:
            registers[inst.RD] = registers[inst.RS1] < registers[inst.RS2];
            registers[0] = 0;
            break;
        case SLTI:
            registers[inst.RD] = registers[inst.RS1] < inst.IMM;
            registers[0] = 0;
            break;

        case SLTU:
            registers[inst.RD] = (uint32_t)registers[inst.RS1] < (uint32_t)registers[inst.RS2];
            registers[0] = 0;
            break;
        case SLTIU:
            registers[inst.RD] = (uint32_t)registers[inst.RS1] < ((uint32_t)(inst.IMM));
            registers[0] = 0;
            break;
        default:
            printf("Instruction could not be found OR is not defined in R-type or I-type");
            break;
    }

}
