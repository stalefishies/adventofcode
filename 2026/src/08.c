#include "aoc.h"

static String seed;

s64 pos(s64 at) {
    if (at < seed.size) { return at; }
    at -= seed.size;

    s64 x = 100000;
    for (s64 it = 0; it < 100; ++it) {
        s64 x_new = (x * x + 2 * at) / (2 * x - 1);

        if (x_new == x) { return (x + 3) * x / 2 - at - 2; }

        x = x_new;
    }

    error("Did not converge");
}

void solvePassword(s64 start, s64 length) {
    String password;
    password.size = length;
    password.data = alloc(u8, password.size);

    for (s64 i = 0; i < length; ++i) {
        s64 j = start + i - 1;
        while (j >= seed.size) { j = pos(j); }

        password.data[i] = seed.data[j];
    }

    solve("{S}", password);
}

void solver(void) {
    s64 start, length;

    PARSE_INPUT() {
        pAssert("Seed: ");
        seed = pSplit("\n");
        pAssert("Password start: ");
        start = pNum();
        pAssert("\nPassword length: ");
        length = pNum();
        pAssert("\n");
    }

    solvePassword(start,                   length);
    solvePassword(start + 100000000000000, length);
}
