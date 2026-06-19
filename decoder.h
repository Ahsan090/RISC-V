#ifndef DECODER_H
#define DECODER_H
#include <stdint.h>
#include "instructions.h"
    int32_t sign_extend_12_to_32(uint32_t val);
    instruction_response decode(uint32_t instruction);
#endif