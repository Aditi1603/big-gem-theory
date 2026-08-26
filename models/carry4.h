#pragma once
#include <cstdint>

struct Carry4Out {
    uint8_t O;   // O[3:0]  — sum bits
    uint8_t CO;  // CO[3:0] — carry outs
};

// Xilinx CARRY4, per Takneek Zenith PS section B.
// S, DI, O, CO are 4-bit values packed in the low nibble.
inline Carry4Out carry4_eval(uint8_t S, uint8_t DI,
                             uint8_t CIN, uint8_t CYINIT)
{
    uint8_t C = (CYINIT | CIN) & 1u;   // C[0]
    uint8_t O = 0, CO = 0;

    for (int i = 0; i < 4; ++i) {
        uint8_t s  = (S  >> i) & 1u;
        uint8_t di = (DI >> i) & 1u;

        O |= (uint8_t)((s ^ C) << i);          // O[i]  = S[i] ^ C[i]
        uint8_t c_next = s ? C : di;           // C[i+1] mux
        CO |= (uint8_t)(c_next << i);          // CO[i] = C[i+1]
        C = c_next;
    }
    return {O, CO};
}
