#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H
#include <stdint.h>

typedef enum instruction_identity{
    ADD,
    SUB,
    AND,
    OR,
    XOR,
    SLL,
    SRL,
    SRA,
    SLT,
    SLTU,
    ADDI,
    XORI,
    ORI,
    ANDI,
    SLLI,
    SRLI,
    SRAI,
    SLTI,
    SLTIU,
    INST_UNKNOWN
}instruction_identity;

typedef struct instruction_response{
        int32_t OP;
        int32_t RS1;
        int32_t RS2;
        int32_t RD;
        uint32_t FUNCT3;
        uint32_t FUNCT7;
        int32_t IMM;
        instruction_identity identity;
    }instruction_response;

#endif // INSTRUCTIONS_H