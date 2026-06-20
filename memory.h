#ifndef MEMORY_H
#define MEMORY_H
    #include <stdint.h>
    #define MEM_SIZE (1024 * 64)

    extern uint8_t memory[MEM_SIZE];
    extern int32_t registers[32];
    extern uint32_t pc;
    extern uint32_t program_size;
#endif