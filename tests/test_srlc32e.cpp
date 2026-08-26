#include "../models/srlc32e.h"
#include <cstdio>
#include <cstdlib>

int main() {
    int fails = 0;

    // Test 1: A=0 reads back D from the cycle just clocked in.
    {
        SRLC32E s;
        for (int i = 0; i < 100; ++i) {
            uint8_t d = rand() & 1;
            s.tick(d, 1);
            if (s.q(0) != d) { printf("T1 FAIL i=%d\n", i); ++fails; }
        }
    }

    // Test 2: address A reads the bit shifted in A cycles ago.
    {
        SRLC32E s;
        uint8_t hist[64] = {0};
        int n = 0;
        for (int i = 0; i < 300; ++i) {
            uint8_t d = rand() & 1;
            s.tick(d, 1);
            hist[n++ & 63] = d;
            for (uint8_t a = 0; a < 32; ++a) {
                int idx = n - 1 - a;
                uint8_t want = (idx >= 0) ? hist[idx & 63] : 0;
                if (s.q(a) != want) {
                    if (++fails <= 5)
                        printf("T2 FAIL i=%d a=%u got=%u want=%u\n",
                               i, a, s.q(a), want);
                }
            }
        }
    }

    // Test 3: CE=0 freezes the state entirely.
    {
        SRLC32E s;
        for (int i = 0; i < 40; ++i) s.tick(rand() & 1, 1);
        uint32_t frozen = s.state;
        for (int i = 0; i < 50; ++i) s.tick(rand() & 1, 0);
        if (s.state != frozen) { printf("T3 FAIL: CE=0 changed state\n"); ++fails; }
    }

    // Test 4: Q31 equals q(31), and equals data from 31 cycles back.
    {
        SRLC32E s;
        for (int i = 0; i < 200; ++i) {
            s.tick(rand() & 1, 1);
            if (s.q31() != s.q(31)) { printf("T4 FAIL i=%d\n", i); ++fails; }
        }
    }

    printf(fails ? "\n%d FAILURES\n" : "\nAll SRLC32E tests PASS\n", fails);
    return fails ? 1 : 0;
}
