#include "aoc.h"

#define SIZE 141

void solver(void) {
    u8 grid[SIZE][SIZE] = {};

    {
        u8 i = 0;
        PARSE_INPUT("\n") {
            u8 j = 0;
            for (;;) {
                u8 c = pChar();
                if (!c) { break; }

                grid[i][j] = (c == '#' ? 1 : 0);
                ++j;
            }
            ++i;
        }
    }

    s64 part_1 = 0;
    s64 part_2 = 0;

    for (int i0 = 0; i0 < SIZE - 1; ++i0)
    for (int j0 = 0; j0 < SIZE - 1; ++j0) {
        if (!grid[i0][j0]) { continue; }

        for (int di = 0; di < SIZE - i0; ++di)
        for (int dj = 1; dj < SIZE - j0; ++dj) {
            int i1 = i0 + di;
            int j1 = j0 + dj;
            if (!grid[i1][j1]) { continue; }

            int i2 = i1 + dj;
            int j2 = j1 - di;
            if (i2 >= SIZE || !grid[i2][j2]) { continue; }

            int i3 = i2 - di;
            int j3 = j2 - dj;
            if (j3 < 0 || !grid[i3][j3]) { continue; }

            part_1 += (di == 0);
            part_2 += 1;
        }
    }

    solve("{d}", part_1);
    solve("{d}", part_2);
}
