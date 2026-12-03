#include "aoc.h"

s64 modulus(u8 c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return -1;
    }
}

void solver(void) {
    s64 base_distance = 0;
    s64 counts[6] = {};

    PARSE_INPUT() {
        s64 mod = modulus(pChar());

        if (mod >= 0) {
            ++base_distance;
            while (mod != base_distance % 6) { ++base_distance; }

            ++counts[mod];
        }
    }

    s64 ordered_distance  = 6 * counts[0];
    s64 last_modulus_seen = 0;

    for (int i = 1; i < 6; ++i) {
        if (!counts[i]) { continue; }

        ordered_distance -= i - last_modulus_seen;
        ordered_distance += 6 * counts[i];
        last_modulus_seen = i;
    }

    solve("{d}", base_distance);
    solve("{d}", ordered_distance);
}
