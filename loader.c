#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "memory.h"

 typedef struct {
        char* name;      
        int type;        
        uint32_t opcode;
        uint32_t funct3;
        uint32_t funct7;
    } InstructionDef;

int register_parser(char* register_name){
    if(register_name[0] == 'x'){
        return (int)strtol(register_name + 1, NULL, 10);
    }
    else if(strcmp(register_name, "zero") == 0){
        return 0;
    }else if(strcmp(register_name, "ra") == 0){
        return 1;
    }else if(strcmp(register_name, "sp") == 0){
        return 2;
    }else if(strcmp(register_name, "gp") == 0){
        return 3;
    }else if(strcmp(register_name, "tp") == 0){
        return 4;
    }else if(strcmp(register_name, "fp") == 0){
        return 8;
    }else if(strcmp(register_name, "a0") == 0){
        return 10;
    }else if(strcmp(register_name, "a1") == 0){
        return 11;
    }else if(strcmp(register_name, "a2") == 0){
        return 12;
    }else if(strcmp(register_name, "a3") == 0){
        return 13;
    }else if(strcmp(register_name, "a4") == 0){
        return 14;
    }else if(strcmp(register_name, "a5") == 0){
        return 15;
    }else if(strcmp(register_name, "a6") == 0){
        return 16;
    }else if(strcmp(register_name, "a7") == 0){
        return 17;
    }else if(strcmp(register_name, "t0") == 0){
        return 5;
    }else if(strcmp(register_name, "t1") == 0){
        return 6;
    }else if(strcmp(register_name, "t2") == 0){
        return 7;
    }else if(strcmp(register_name, "t3") == 0){
        return 28;
    }else if(strcmp(register_name, "t4") == 0){
        return 29;
    }else if(strcmp(register_name, "t5") == 0){
        return 30;
    }else if(strcmp(register_name, "t6") == 0){
        return 31;
    }else if(strcmp(register_name, "s0") == 0){
        return 8;
    }else if(strcmp(register_name, "s1") == 0){
        return 9;
    }else if(strcmp(register_name, "s2") == 0){
        return 18;
    }else if(strcmp(register_name, "s3") == 0){
        return 19;
    }else if(strcmp(register_name, "s4") == 0){
        return 20;
    }else if(strcmp(register_name, "s5") == 0){
        return 21;
    }else if(strcmp(register_name, "s6") == 0){
        return 22;
    }else if(strcmp(register_name, "s7") == 0){
        return 23;
    }else if(strcmp(register_name, "s8") == 0){
        return 24;
    }else if(strcmp(register_name, "s9") == 0){
        return 25;
    }else if(strcmp(register_name, "s10") == 0){
        return 26;
    }else if(strcmp(register_name, "s11") == 0){
        return 27;
    }
    else{
        return -1;
    }
}

void load(char* line){
    
    char* tokens[4];
    int count = 0;

    char* token = strtok(line, " ,");
    while(token != NULL){
        tokens[count] = token;
        count++;
        token = strtok(NULL, " ,");
    }

    InstructionDef inst_table[] = {
    // name      type  opcode  funct3  funct7
    {"add",   0, 0x33, 0x0, 0x00},
    {"sub",   0, 0x33, 0x0, 0x20},
    {"and",   0, 0x33, 0x7, 0x00},
    {"or",    0, 0x33, 0x6, 0x00},
    {"xor",   0, 0x33, 0x4, 0x00},
    {"sll",   0, 0x33, 0x1, 0x00},
    {"srl",   0, 0x33, 0x5, 0x00},
    {"sra",   0, 0x33, 0x5, 0x20},
    {"slt",   0, 0x33, 0x2, 0x00},
    {"sltu",  0, 0x33, 0x3, 0x00},
    {"addi",  1, 0x13, 0x0, 0x00},
    {"andi",  1, 0x13, 0x7, 0x00},
    {"ori",   1, 0x13, 0x6, 0x00},
    {"xori",  1, 0x13, 0x4, 0x00},
    {"slti",  1, 0x13, 0x2, 0x00},
    {"sltiu", 1, 0x13, 0x3, 0x00},
    {"slli",  1, 0x13, 0x1, 0x00},
    {"srli",  1, 0x13, 0x5, 0x00},
    {"srai",  1, 0x13, 0x5, 0x20},
    };

    int table_size = sizeof(inst_table) / sizeof(inst_table[0]);
    InstructionDef found_inst;
    int found = 0;

    for(int i = 0; i < table_size; i++){
        if(strcmp(tokens[0], inst_table[i].name) == 0){
            found_inst = inst_table[i];
            found = 1;
            break;
        }
    }
    if(!found){
        printf("Unknown instruction: %s\n", tokens[0]);
        return;
    }

    int rd  = register_parser(tokens[1]);
    int rs1 = register_parser(tokens[2]);
    int rs2 = 0;
    int imm = 0;

    if(found_inst.type == 0){
        // R-type: parse rs2
        rs2 = register_parser(tokens[3]);
    } else {
        // I-type: parse immediate
        imm = (int)strtol(tokens[3], NULL, 0);
    }

    uint32_t encoded;
    if(found_inst.type == 0){
        encoded = 
        (found_inst.funct7 << 25)|
        (rs2 << 20)|
        (rs1 << 15)|
        (found_inst.funct3 << 12)|
        (rd << 7)|
        found_inst.opcode;
    }else if(found_inst.type == 1){
        encoded =
        ((imm & 0xFFF) << 20)|
        (rs1 << 15)|
        (found_inst.funct3 << 12)|
        (rd << 7)|
        found_inst.opcode;

    }
    else{
        printf("Error occured. Instruction not found");
        return;
    }

    memory[program_size]     = encoded & 0xFF;
    memory[program_size + 1] = (encoded >> 8) & 0xFF;
    memory[program_size + 2] = (encoded >> 16) & 0xFF;
    memory[program_size + 3] = (encoded >> 24) & 0xFF;
    program_size += 4;
}
