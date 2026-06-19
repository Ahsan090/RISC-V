#include <stdint.h>
#define MEM_SIZE (1024 * 64) // 64KB

int32_t registers[32];
uint32_t pc = 0; //program counter
uint8_t memory[MEM_SIZE];
