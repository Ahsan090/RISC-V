#include <stdint.h>
#include "memory.h"
#include "decoder.h"
#include "executor.h"

int main() {
    uint32_t instruction;
    instruction_response inst_res;
    while(1){
        // fetch instruction
        instruction = (uint32_t)memory[pc] | (uint32_t)memory[pc+1] << 8 | (uint32_t)memory[pc+2] << 16 | (uint32_t)memory[pc+3] << 24;
        inst_res = decode(instruction);
        execute(inst_res);
        pc += 4;

        if(pc >= program_size/*program size is not declared. Will be declared in loader*/)){
            return 0;
        }
    }
}
