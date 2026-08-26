#include "../models/carry4.h"
#include <cstdio>
#include <cstdlib>

// 16-bit adder from 4 chained CARRY4 blocks.
static uint32_t add16(uint16_t A, uint16_t B, uint8_t cin, uint8_t* cout)
{
    uint16_t S16 = A ^ B;
    uint16_t sum = 0;
    uint8_t  carry = cin;

    for (int blk = 0; blk < 4; ++blk) {
        uint8_t S  = (uint8_t)((S16 >> (blk * 4)) & 0xF);
        uint8_t DI = (uint8_t)((A   >> (blk * 4)) & 0xF);

        // Block 0 seeds with CYINIT; later blocks cascade via CIN.
        Carry4Out r = (blk == 0)
            ? carry4_eval(S, DI, 0, carry)
            : carry4_eval(S, DI, carry, 0);

        sum |= (uint16_t)(r.O << (blk * 4));
        carry = (r.CO >> 3) & 1;      // CO[3] -> next CIN
    }
    *cout = carry;
    return sum;
}

int main() {
    srand(42);
    int fails = 0;
    for (int t = 0; t < 200000; ++t) {
        uint16_t A = (uint16_t)(rand() & 0xFFFF);
        uint16_t B = (uint16_t)(rand() & 0xFFFF);
        uint8_t  cin = rand() & 1;

        uint8_t cout;
        uint32_t got = add16(A, B, cin, &cout);
        uint32_t want = (uint32_t)A + B + cin;

        if (got != (want & 0xFFFF) || cout != ((want >> 16) & 1)) {
            if (++fails <= 5)
                printf("FAIL A=%u B=%u cin=%u | got %u c=%u | want %u\n",
                       A, B, cin, got, cout, want);
        }
    }
    printf(fails ? "\n%d FAILURES\n" : "\nAll 200000 chained cases PASS\n", fails);
    return fails ? 1 : 0;
}
