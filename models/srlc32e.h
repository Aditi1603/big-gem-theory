#pragma once
#include <cstdint>

// Xilinx SRLC32E, per Takneek Zenith PS section C.
struct SRLC32E {
    uint32_t state = 0;          // PS note 3: initializes to zero

    // Combinational read at dynamic address A[4:0].
    uint8_t q(uint8_t A) const {
        return (uint8_t)((state >> (A & 31u)) & 1u);
    }

    // Combinational cascade output: always bit 31.
    uint8_t q31() const {
        return (uint8_t)((state >> 31) & 1u);
    }

    // Rising clock edge. Shifts only when CE is high.
    void tick(uint8_t D, uint8_t CE) {
        if (CE & 1u)
            state = (state << 1) | (D & 1u);
    }
};
