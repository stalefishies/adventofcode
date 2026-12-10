#include "aoc.h"

void solver(void) {
    const s64 rows = input.line_count;
    const s64 cols = input.line_width;

    u8 **grid = alloc2D(u8, rows, cols);
    {
        u8 i = 0;
        PARSE_INPUT("\n") {
            u8 j = 0, c = 0;
            while ((c = pChar())) {
                grid[i][j] = (c == '#' ? 1 : 0);
                ++j;
            }
            ++i;
        }
    }

    s64 part_1 = 0;
    s64 part_2 = 0;

    for (int i0 = 0; i0 < rows - 1; ++i0)
    for (int j0 = 0; j0 < cols - 1; ++j0) {
        if (!grid[i0][j0]) { continue; }

        for (int di = 0; di < rows - i0; ++di)
        for (int dj = 1; dj < cols - j0; ++dj) {
            int i1 = i0 + di;
            int j1 = j0 + dj;
            if (!grid[i1][j1]) { continue; }

            int i2 = i1 + dj;
            int j2 = j1 - di;
            if (i2 >= rows || !grid[i2][j2]) { continue; }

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
