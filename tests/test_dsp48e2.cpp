#include "../models/dsp48e2.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>

static int32_t rand_signed(int bits) {
    uint32_t range = 1u << bits;
    int32_t half = (int32_t)(range / 2);
    return (int32_t)(rand() % range) - half;
}

int main() {
    srand(7);
    int fails = 0;

    // Test 1: sign extension itself, checked in isolation first.
    if (sext(0x3FFFFFF, 27) != 67108863)  { printf("T1a FAIL\n"); ++fails; }   // 27-bit max positive
    if (sext(0x7FFFFFF, 27) != -1)        { printf("T1c FAIL\n"); ++fails; }   // 27 bits all-ones
    if (sext(0x4000000, 27) != -67108864) { printf("T1b FAIL\n"); ++fails; }
    if (sext(-1, 48) != -1)               { printf("T1c FAIL\n"); ++fails; }

    // Test 2: Multiply-Only, no accumulation involved. AD=A (no preadder).
    for (int t = 0; t < 100000; ++t) {
        DSP48E2 dsp;
        int32_t A = rand_signed(27), B = rand_signed(18);
        int64_t got = dsp.eval(A, 0, B, 0, false, 1);
        int64_t want = (int64_t)A * (int64_t)B;
        if (got != want) {
            if (++fails <= 5) printf("T2 FAIL A=%d B=%d got=%lld want=%lld\n", A, B, (long long)got, (long long)want);
        }
    }

    // Test 3: pre-adder path. AD = A+D, then multiply.
    for (int t = 0; t < 100000; ++t) {
        DSP48E2 dsp;
        int32_t A = rand_signed(27), D = rand_signed(27), B = rand_signed(18);
        int64_t got = dsp.eval(A, D, B, 0, true, 1);
        int64_t want = ((int64_t)A + (int64_t)D) * (int64_t)B;
        if (got != want) {
            if (++fails <= 5) printf("T3 FAIL A=%d D=%d B=%d got=%lld want=%lld\n", A, D, B, (long long)got, (long long)want);
        }
    }

    // Test 4: Bypass. P_next must equal C exactly, regardless of A/B/D.
    for (int t = 0; t < 10000; ++t) {
        DSP48E2 dsp;
        int64_t C = (int64_t)(((uint64_t)rand() << 20) ^ rand()) % (1LL << 47);
        int64_t got = dsp.eval(rand_signed(27), rand_signed(27), rand_signed(18), C, true, 0);
        if (got != sext(C, 48)) { if (++fails <= 5) printf("T4 FAIL\n"); }
    }

    // Test 5: MACC accumulates correctly over a chain, starting from P=0.
    {
        DSP48E2 dsp;
        int64_t expect = 0;
        for (int t = 0; t < 5000; ++t) {
            int32_t A = rand_signed(15), B = rand_signed(15); // small, keeps expect from overflowing int64 too fast
            int64_t got = dsp.eval(A, 0, B, 0, false, 2);
            expect += (int64_t)A * (int64_t)B;
            expect = sext(expect, 48);
            if (got != expect) {
                if (++fails <= 5) printf("T5 FAIL t=%d got=%lld want=%lld\n", t, (long long)got, (long long)expect);
                break;
            }
        }
    }

    // Test 6: first MACC cycle from reset behaves exactly like Mult-Only.
    {
        DSP48E2 dsp_macc, dsp_mult;
        int32_t A = rand_signed(27), B = rand_signed(18);
        int64_t r1 = dsp_macc.eval(A, 0, B, 0, false, 2);
        int64_t r2 = dsp_mult.eval(A, 0, B, 0, false, 1);
        if (r1 != r2) { printf("T6 FAIL: first MACC cycle != Mult-Only, got %lld vs %lld\n", (long long)r1, (long long)r2); ++fails; }
    }

    printf(fails ? "\n%d FAILURES\n" : "\nAll DSP48E2 tests PASS\n", fails);
    return fails ? 1 : 0;
}
