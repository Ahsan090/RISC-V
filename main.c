#include <stdint.h>
#include <stdio.h>   
#include <string.h>  
#include "memory.h"
#include "decoder.h"
#include "executor.h"
#include "loader.h"

int main() {
    uint32_t instruction;
    instruction_response inst_res;
    
    char line[100];
    while(1){
        printf("Enter instruction (or 'run' to execute): ");
        fgets(line, 100, stdin);
        line[strcspn(line, "\n")] = '\0'; // Remove newline character
        if (strcmp(line, "run") == 0) {
            break;
        }
        else{
            load(line);
        }
    }
    while(pc < program_size){
        // fetch instruction
        instruction = (uint32_t)memory[pc] |
                    (uint32_t)memory[pc+1] << 8 |
                    (uint32_t)memory[pc+2] << 16 | 
                    (uint32_t)memory[pc+3] << 24;
        inst_res = decode(instruction);
        execute(inst_res);
        pc += 4;
  
    }
    printf("\n=== Register Dump ===\n");
    for(int i = 0; i < 32; i++){
        printf("x%d = %d\n", i, registers[i]);
    }
}

