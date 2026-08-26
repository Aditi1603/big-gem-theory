#include "../models/carry4.h"
#include <cstdio>
#include <cstdlib>

int main() {
    int fails = 0;
    for (int A = 0; A < 16; ++A)
    for (int B = 0; B < 16; ++B)
    for (int cin = 0; cin < 2; ++cin) {
        uint8_t S  = (uint8_t)(A ^ B);
        uint8_t DI = (uint8_t)A;

        Carry4Out r = carry4_eval(S, DI, 0, (uint8_t)cin);

        int expect     = A + B + cin;
        int expect_sum = expect & 0xF;
        int expect_cy  = (expect >> 4) & 1;
        int got_cy     = (r.CO >> 3) & 1;

        if (r.O != expect_sum || got_cy != expect_cy) {
            if (++fails <= 10)
                printf("FAIL A=%2d B=%2d cin=%d | got O=%d CO3=%d | want %d %d\n",
                       A, B, cin, r.O, got_cy, expect_sum, expect_cy);
        }
    }
    printf(fails ? "\n%d FAILURES\n" : "\nAll 512 cases PASS\n", fails);
    return fails ? 1 : 0;
}
