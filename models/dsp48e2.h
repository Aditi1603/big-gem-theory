#pragma once
#include <cstdint>

// Sign-extend the low `bits` bits of `value` to a full 64-bit signed value.
inline int64_t sext(int64_t value, int bits) {
    uint64_t mask    = (bits >= 64) ? ~0ULL : ((1ULL << bits) - 1ULL);
    uint64_t v       = (uint64_t)value & mask;
    uint64_t signBit = 1ULL << (bits - 1);
    return (int64_t)((v ^ signBit) - signBit);
}

// Xilinx DSP48E2 simplified subset, per Takneek Zenith PS section A.
// AREG/BREG/CREG/DREG/ADREG/MREG = combinational (per PS).
// Only PREG is clocked; P starts at 0 (PS note 3).
struct DSP48E2 {
    int64_t P = 0;   // 48-bit signed accumulator, register

    // A, D: raw 27-bit fields. B: raw 18-bit field. C: raw 48-bit field.
    // use_preadder: true => AD = A+D, false => AD = A.
    // opstate: 0 = Bypass (P_next=C), 1 = Mult-Only (P_next=M), 2 = MACC (P_next=P+M)
    int64_t eval(int32_t A, int32_t D, int32_t B, int64_t C,
                 bool use_preadder, uint8_t opstate)
    {
        int64_t Aext = sext(A, 27);
        int64_t Dext = sext(D, 27);
        int64_t Bext = sext(B, 18);
        int64_t Cext = sext(C, 48);

        int64_t AD = use_preadder ? (Aext + Dext) : Aext;   // fits in 28 bits signed
        int64_t M  = AD * Bext;                             // fits comfortably in 45 bits

        int64_t Pnext;
        switch (opstate) {
            case 0: Pnext = Cext;      break;   // Bypass
            case 1: Pnext = M;         break;   // Multiply-Only
            case 2: Pnext = P + M;     break;   // Multiply-Accumulate
            default: Pnext = P;        break;   // undefined state: hold
        }

        P = sext(Pnext, 48);   // P register is 48 bits wide — truncate/wrap on write
        return P;
    }
};
