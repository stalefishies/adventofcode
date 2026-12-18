#include "aoc.h"

static s64 rows;
static s64 cols;
static s64 blocked_count;

enum {
    JOIN_U = 0x08,
    JOIN_D = 0x04,
    JOIN_L = 0x02,
    JOIN_R = 0x01,

    STOP_U = 0x80,
    STOP_D = 0x40,
    STOP_L = 0x20,
    STOP_R = 0x10,

    TRACE_V = JOIN_U | JOIN_D | STOP_L | STOP_R,
    TRACE_H = JOIN_L | JOIN_R | STOP_U | STOP_D,
    TRACE_F = JOIN_D | JOIN_R | STOP_U | STOP_L,
    TRACE_7 = JOIN_D | JOIN_L | STOP_U | STOP_R,
    TRACE_L = JOIN_U | JOIN_R | STOP_D | STOP_L,
    TRACE_J = JOIN_U | JOIN_L | STOP_D | STOP_R,
    
    TRACE_BLOCKED = STOP_R | STOP_U | STOP_L | STOP_D,
};

void printGrid(u8 **grid) {
    for (s64 i = 0; i < rows; ++i) {
        // for (s64 j = 0; j < cols; ++j) {
        //     switch (grid[i][j]) {
        //         case TRACE_V:       { print("|\\"); } break;
        //         case TRACE_H:       { print("-\\"); } break;
        //         case TRACE_F:       { print("F\\"); } break;
        //         case TRACE_7:       { print("7\\"); } break;
        //         case TRACE_L:       { print("L\\"); } break;
        //         case TRACE_J:       { print("J\\"); } break;
        //         case TRACE_BLOCKED: { print("#\\"); } break;
        //         default:            { print(".\\"); } break;
        //     }
        // }

        // print("    \\");

        // for (s64 j = 0; j < cols; ++j) {
        //     print("{b8} \\", grid[i][j]);
        // }

        // print("    \\");

        for (s64 j = 0; j < cols; ++j) {
            switch (grid[i][j]) {
                case TRACE_V:       { print("│\\"); } break;
                case TRACE_H:       { print("─\\"); } break;
                case TRACE_F:       { print("┌\\"); } break;
                case TRACE_7:       { print("┐\\"); } break;
                case TRACE_L:       { print("└\\"); } break;
                case TRACE_J:       { print("┘\\"); } break;
                case TRACE_BLOCKED: { print("▒\\"); } break;
                default:            { print(" \\"); } break;
            }
        }

        // print("    \\");

        // for (s64 j = 0; j < cols; ++j) {
        //     switch (grid[i][j] & 0x0F) {
        //         case   0x00 |   0x00 |   0x00 |   0x00: { print(" \\"); } break;
        //         case   0x00 |   0x00 |   0x00 | JOIN_R: { print("╶\\"); } break;
        //         case   0x00 |   0x00 | JOIN_L |   0x00: { print("╴\\"); } break;
        //         case   0x00 | JOIN_D |   0x00 |   0x00: { print("╷\\"); } break;
        //         case JOIN_U |   0x00 |   0x00 |   0x00: { print("╵\\"); } break;
        //         case   0x00 |   0x00 | JOIN_L | JOIN_R: { print("─\\"); } break;
        //         case   0x00 | JOIN_D |   0x00 | JOIN_R: { print("┌\\"); } break;
        //         case JOIN_U |   0x00 |   0x00 | JOIN_R: { print("└\\"); } break;
        //         case   0x00 | JOIN_D | JOIN_L |   0x00: { print("┐\\"); } break;
        //         case JOIN_U |   0x00 | JOIN_L |   0x00: { print("┘\\"); } break;
        //         case JOIN_U | JOIN_D |   0x00 |   0x00: { print("│\\"); } break;
        //         case   0x00 | JOIN_D | JOIN_L | JOIN_R: { print("┬\\"); } break;
        //         case JOIN_U |   0x00 | JOIN_L | JOIN_R: { print("┴\\"); } break;
        //         case JOIN_U | JOIN_D |   0x00 | JOIN_R: { print("├\\"); } break;
        //         case JOIN_U | JOIN_D | JOIN_L |   0x00: { print("┤\\"); } break;
        //         case JOIN_U | JOIN_D | JOIN_L | JOIN_R: { print("┼\\"); } break;
        //     }
        // }

        // print("    \\");

        // for (s64 j = 0; j < cols; ++j) {
        //     switch (grid[i][j] & 0xF0) {
        //         case   0x00 |   0x00 |   0x00 |   0x00: { print("┼\\"); } break;
        //         case   0x00 |   0x00 |   0x00 | STOP_R: { print("┤\\"); } break;
        //         case   0x00 |   0x00 | STOP_L |   0x00: { print("├\\"); } break;
        //         case   0x00 | STOP_D |   0x00 |   0x00: { print("┴\\"); } break;
        //         case STOP_U |   0x00 |   0x00 |   0x00: { print("┬\\"); } break;
        //         case   0x00 |   0x00 | STOP_L | STOP_R: { print("│\\"); } break;
        //         case   0x00 | STOP_D |   0x00 | STOP_R: { print("┘\\"); } break;
        //         case STOP_U |   0x00 |   0x00 | STOP_R: { print("┐\\"); } break;
        //         case   0x00 | STOP_D | STOP_L |   0x00: { print("└\\"); } break;
        //         case STOP_U |   0x00 | STOP_L |   0x00: { print("┌\\"); } break;
        //         case STOP_U | STOP_D |   0x00 |   0x00: { print("─\\"); } break;
        //         case   0x00 | STOP_D | STOP_L | STOP_R: { print("╵\\"); } break;
        //         case STOP_U |   0x00 | STOP_L | STOP_R: { print("╷\\"); } break;
        //         case STOP_U | STOP_D |   0x00 | STOP_R: { print("╴\\"); } break;
        //         case STOP_U | STOP_D | STOP_L |   0x00: { print("╶\\"); } break;
        //         case STOP_U | STOP_D | STOP_L | STOP_R: { print(" \\"); } break;
        //     }
        // }

        print("");
    }
}

void normalise(u8 **grid) {
    for (s64 i = 0; i < rows; ++i) {
        for (s64 j = 0; j < cols; ++j) {
            if (grid[i][j] == TRACE_BLOCKED) {
                continue;
            } else if ((grid[i][j] & JOIN_U) && (grid[i][j] & JOIN_D)) {
                grid[i][j] = TRACE_V;
            } else if ((grid[i][j] & JOIN_L) && (grid[i][j] & JOIN_R)) {
                grid[i][j] = TRACE_H;
            } else if ((grid[i][j] & JOIN_D) && (grid[i][j] & JOIN_R)) {
                grid[i][j] = TRACE_F;
            } else if ((grid[i][j] & JOIN_D) && (grid[i][j] & JOIN_L)) {
                grid[i][j] = TRACE_7;
            } else if ((grid[i][j] & JOIN_U) && (grid[i][j] & JOIN_R)) {
                grid[i][j] = TRACE_L;
            } else if ((grid[i][j] & JOIN_U) && (grid[i][j] & JOIN_L)) {
                grid[i][j] = TRACE_J;
            } else if ((grid[i][j] & STOP_L) && (grid[i][j] & STOP_R)) {
                grid[i][j] = TRACE_V;
            } else if ((grid[i][j] & STOP_U) && (grid[i][j] & STOP_D)) {
                grid[i][j] = TRACE_H;
            } else if ((grid[i][j] & STOP_U) && (grid[i][j] & STOP_L)) {
                grid[i][j] = TRACE_F;
            } else if ((grid[i][j] & STOP_U) && (grid[i][j] & STOP_R)) {
                grid[i][j] = TRACE_7;
            } else if ((grid[i][j] & STOP_D) && (grid[i][j] & STOP_L)) {
                grid[i][j] = TRACE_L;
            } else if ((grid[i][j] & STOP_D) && (grid[i][j] & STOP_R)) {
                grid[i][j] = TRACE_J;
            }
        }
    }
}

void expand(u8 **grid) {
    for (s64 i = 0; i < rows; ++i) {
        for (s64 j = 0; j < cols; ++j) {
            if (i > 0) {
                if (grid[i][j] & JOIN_U) {
                    grid[i - 1][j] |= JOIN_D;
                } else if (grid[i][j] & STOP_U) {
                    grid[i - 1][j] |= STOP_D;
                }
            }

            if (i < rows - 1) {
                if (grid[i][j] & JOIN_D) {
                    grid[i + 1][j] |= JOIN_U;
                } else if (grid[i][j] & STOP_D) {
                    grid[i + 1][j] |= STOP_U;
                }
            }

            if (j > 0) {
                if (grid[i][j] & JOIN_L) {
                    grid[i][j - 1] |= JOIN_R;
                } else if (grid[i][j] & STOP_L) {
                    grid[i][j - 1] |= STOP_R;
                }
            }

            if (j < cols - 1) {
                if (grid[i][j] & JOIN_R) {
                    grid[i][j + 1] |= JOIN_L;
                } else if (grid[i][j] & STOP_R) {
                    grid[i][j + 1] |= STOP_L;
                }
            }
        }
    }
}

void deduce(u8 **grid) {
    static u8 **grid_prev;
    if (!grid_prev) { grid_prev = alloc2D(u8, rows, cols); }

    for (;;) {
        for (s64 i = 0; i < rows; ++i)
        for (s64 j = 0; j < cols; ++j) {
            grid_prev[i][j] = grid[i][j];
        }

        expand(grid);
        normalise(grid);
        
        bool unchanged = true;
        for (s64 i = 0; unchanged && i < rows; ++i)
        for (s64 j = 0; unchanged && j < cols; ++j) {
            unchanged = (grid[i][j] == grid_prev[i][j]);
        }

        if (unchanged) { break; }
    }
}

// If the grid can still allow one fully-connected loop, then return true.
// Otherwise, return false. (The grid is not modified in either case.)
bool checkConnected(u8 **grid, s64 i_init, s64 j_init) {
    s64 *queue_i = alloc(s64, rows * cols);
    s64 *queue_j = alloc(s64, rows * cols);
    s64 queue_lo = 0;
    s64 queue_hi = 1;

    u8 **queued = alloc2D(u8, rows, cols);
    for (s64 i = 0; i < rows; ++i)
    for (s64 j = 0; j < cols; ++j) {
        queued[i][j] = 0;
    }

    queue_i[0] = i_init;
    queue_j[0] = j_init;
    queued[i_init][j_init] = 1;

    s64 count = 0;
    while (queue_lo < queue_hi) {
        s64 i = queue_i[queue_lo];
        s64 j = queue_j[queue_lo];
        ++queue_lo;
        ++count;

        if (!(grid[i][j] & STOP_U) && i > 0 && !queued[i - 1][j]) {
            queue_i[queue_hi] = i - 1;
            queue_j[queue_hi] = j;
            queued[i - 1][j] = 1;
            ++queue_hi;
        }

        if (!(grid[i][j] & STOP_D) && i < rows - 1 && !queued[i + 1][j]) {
            queue_i[queue_hi] = i + 1;
            queue_j[queue_hi] = j;
            queued[i + 1][j] = 1;
            ++queue_hi;
        }

        if (!(grid[i][j] & STOP_L) && j > 0 && !queued[i][j - 1]) {
            queue_i[queue_hi] = i;
            queue_j[queue_hi] = j - 1;
            queued[i][j - 1] = 1;
            ++queue_hi;
        }

        if (!(grid[i][j] & STOP_R) && j < cols - 1 && !queued[i][j + 1]) {
            queue_i[queue_hi] = i;
            queue_j[queue_hi] = j + 1;
            queued[i][j + 1] = 1;
            ++queue_hi;
        }
    }

    return count == rows * cols - blocked_count;
}

bool checkConnectedPrint(u8 **grid, s64 i_init, s64 j_init) {
    s64 *queue_i = alloc(s64, rows * cols);
    s64 *queue_j = alloc(s64, rows * cols);
    s64 queue_lo = 0;
    s64 queue_hi = 1;

    u8 **queued = alloc2D(u8, rows, cols);
    for (s64 i = 0; i < rows; ++i)
    for (s64 j = 0; j < cols; ++j) {
        queued[i][j] = 0;
    }

    queue_i[0] = i_init;
    queue_j[0] = j_init;
    queued[i_init][j_init] = 1;

    s64 count = 0;
    while (queue_lo < queue_hi) {
        s64 i = queue_i[queue_lo];
        s64 j = queue_j[queue_lo];
        ++queue_lo;
        ++count;

        print("[{d,5} {d,5} {d,5}] Checking at ({d,3},{d,3}): {b8}", queue_lo, queue_hi, count, i, j, grid[i][j]);

        if (!(grid[i][j] & STOP_U) && i > 0 && !queued[i - 1][j]) {
            queue_i[queue_hi] = i - 1;
            queue_j[queue_hi] = j;
            queued[i - 1][j] = 1;
            ++queue_hi;

            print("                       Enqueued ({d,3},{d,3})", i - 1, j);
            continue;
        }

        if (!(grid[i][j] & STOP_D) && i < rows - 1 && !queued[i + 1][j]) {
            queue_i[queue_hi] = i + 1;
            queue_j[queue_hi] = j;
            queued[i + 1][j] = 1;
            ++queue_hi;

            print("                       Enqueued ({d,3},{d,3})", i + 1, j);
            continue;
        }

        if (!(grid[i][j] & STOP_L) && j > 0 && !queued[i][j - 1]) {
            queue_i[queue_hi] = i;
            queue_j[queue_hi] = j - 1;
            queued[i][j - 1] = 1;
            ++queue_hi;

            print("                       Enqueued ({d,3},{d,3})", i, j - 1);
            continue;
        }

        if (!(grid[i][j] & STOP_R) && j < cols - 1 && !queued[i][j + 1]) {
            queue_i[queue_hi] = i;
            queue_j[queue_hi] = j + 1;
            queued[i][j + 1] = 1;
            ++queue_hi;

            print("                       Enqueued ({d,3},{d,3})", i, j + 1);
            continue;
        }

        // if (count > 100) { break; }
    }

    print("{d,5} vs {d,5}", count, rows * cols - blocked_count);
    return count == rows * cols - blocked_count;
}

bool complete(u8 **);

// If the grid can be completed by adding trace at (i, j), then modify the grid
// and return true. Otherwise, do not modify the grid and return false.
bool addTrace(u8 **grid, s64 i, s64 j, u8 trace) {
    if ((trace & JOIN_U) && (i <= 0        || (grid[i - 1][j] & STOP_D))) { return false; }
    if ((trace & JOIN_D) && (i >= rows - 1 || (grid[i + 1][j] & STOP_U))) { return false; }
    if ((trace & JOIN_L) && (j <= 0        || (grid[i][j - 1] & STOP_R))) { return false; }
    if ((trace & JOIN_R) && (j >= cols - 1 || (grid[i][j + 1] & STOP_L))) { return false; }
    if ((trace & STOP_U) && (i >  0        && (grid[i - 1][j] & JOIN_D))) { return false; }
    if ((trace & STOP_D) && (i <  rows - 1 && (grid[i + 1][j] & JOIN_U))) { return false; }
    if ((trace & STOP_L) && (j >  0        && (grid[i][j - 1] & JOIN_R))) { return false; }
    if ((trace & STOP_R) && (j <  cols - 1 && (grid[i][j + 1] & JOIN_L))) { return false; }

    u8 **new_grid = alloc2D(u8, rows, cols);
    for (s64 p = 0; p < rows; ++p)
    for (s64 q = 0; q < cols; ++q) {
        new_grid[p][q] = grid[p][q];
    }

    new_grid[i][j] = trace;
    deduce(new_grid);

    if (!checkConnected(new_grid, i, j)) { return false; }

    if (!complete(new_grid)) { return false; }

    for (s64 p = 0; p < rows; ++p)
    for (s64 q = 0; q < cols; ++q) {
        grid[p][q] = new_grid[p][q];
    }

    return true;
}

// If the grid can be completed from its current state, then modify the grid
// and return true. Otherwise, do not modify the grid and return false.
bool complete(u8 **grid) {
    s64 i = -1, j = -1;

    for (s64 p = 0; i < 0 && j < 0 && p < rows; ++p)
    for (s64 q = 0; i < 0 && j < 0 && q < cols; ++q) {
        u8 trace = grid[p][q];

        if (   trace != TRACE_V && trace != TRACE_H
            && trace != TRACE_F && trace != TRACE_7
            && trace != TRACE_L && trace != TRACE_J
            && trace != TRACE_BLOCKED)
        { i = p; j = q; }
    }

    if (i < 0 && j < 0) { return true; }

    if (addTrace(grid, i, j, TRACE_V)) { return true; }
    if (addTrace(grid, i, j, TRACE_H)) { return true; }
    if (addTrace(grid, i, j, TRACE_F)) { return true; }
    if (addTrace(grid, i, j, TRACE_7)) { return true; }
    if (addTrace(grid, i, j, TRACE_L)) { return true; }
    if (addTrace(grid, i, j, TRACE_J)) { return true; }

    return false;
}

s64 cost(u8 **grid) {
    s64 cost = 0;

    for (s64 i = 0; i < rows; ++i)
    for (s64 j = 0; j < cols; ++j) {
        s64 factor = 1 + i + 1000 * j;

        switch (grid[i][j]) {
            case TRACE_V: { cost +=  2 * factor; } break;
            case TRACE_H: { cost +=  3 * factor; } break;
            case TRACE_F: { cost +=  5 * factor; } break;
            case TRACE_7: { cost +=  7 * factor; } break;
            case TRACE_L: { cost += 11 * factor; } break;
            case TRACE_J: { cost += 13 * factor; } break;
        }
    }

    return cost;
}

void solver(void) {
    rows = input.line_count;
    cols = input.line_width;

    u8 **grid = alloc2D(u8, rows, cols);

    PARSE_INPUT() {
        for (s64 i = 0; i < rows; ++i) {
            for (s64 j = 0; j < cols; ++j) {
                u8 c = pChar();
                switch (c) {
                    case '|': { grid[i][j] = TRACE_V; } break;
                    case '-': { grid[i][j] = TRACE_H; } break;
                    case 'F': { grid[i][j] = TRACE_F; } break;
                    case '7': { grid[i][j] = TRACE_7; } break;
                    case 'L': { grid[i][j] = TRACE_L; } break;
                    case 'J': { grid[i][j] = TRACE_J; } break;

                    case '#': {
                        grid[i][j] = TRACE_BLOCKED;
                        ++blocked_count;
                    } break;

                    default:  { grid[i][j] = 0x00; } break;
                }

                if (j ==        0) { grid[i][j] |= STOP_L; }
                if (j == cols - 1) { grid[i][j] |= STOP_R; }
                if (i ==        0) { grid[i][j] |= STOP_U; }
                if (i == rows - 1) { grid[i][j] |= STOP_D; }
            }

            pAssert("\n");
        }
    }

    u8 **grid_init = alloc2D(u8, rows, cols);
    for (s64 i = 0; i < rows; ++i)
    for (s64 j = 0; j < cols; ++j) {
        grid_init[i][j] = grid[i][j];
    }

    normalise(grid);

    deduce(grid);
    solve("{d}", cost(grid));

    complete(grid);
    printGrid(grid);

    print("          > {d}", 8766496203);
    solve("{d}", cost(grid));




    u8 **seen = alloc2D(u8, rows, cols);
    for (s64 i = 0; i < rows; ++i)
    for (s64 j = 0; j < cols; ++j) {
        seen[i][j] = 0;
    }

    s64 i = 0;
    s64 j = 0;
    s64 count = 0;
    u8  dir = JOIN_D;
    do {
        print("{d,5} ({d,3},{d,3}) {b8} {b8} {c}", count, i, j, grid[i][j], dir, seen[i][j] ? seen[i][j] : '.');
        if (i < 0 || i >= rows || j < 0 || j >= cols || seen[i][j]) { break; }

        ++count;

        // print("{d,5} ({d,3},{d,3}) {b8} {b8}", count, i, j, grid[i][j], dir);

        switch (grid[i][j]) {
            case TRACE_V: break;
            case TRACE_H: break;
            case TRACE_F: { dir = (dir == JOIN_D ? JOIN_L : JOIN_U); } break;
            case TRACE_7: { dir = (dir == JOIN_D ? JOIN_R : JOIN_U); } break;
            case TRACE_L: { dir = (dir == JOIN_U ? JOIN_L : JOIN_D); } break;
            case TRACE_J: { dir = (dir == JOIN_U ? JOIN_R : JOIN_D); } break;
            default: error("Invalid grid at {d},{d}: {b8}", i, j, grid[i][j]);
        }

        switch (dir) {
            case JOIN_U: { seen[i][j] = 'v'; } break;
            case JOIN_D: { seen[i][j] = '^'; } break;
            case JOIN_L: { seen[i][j] = '>'; } break;
            case JOIN_R: { seen[i][j] = '<'; } break;
        }

        switch (dir) {
            case JOIN_U: { i += 1; } break;
            case JOIN_D: { i -= 1; } break;
            case JOIN_L: { j += 1; } break;
            case JOIN_R: { j -= 1; } break;
            default: error("Invalid dir at {d},{d}: {b8}", i, j, dir);
        }

        // print("      ({d,3},{d,3}) {b8}", count, i, j, dir);
    } while ((i != 0 || j != 0));

    // print("{d,5} {d,5} ({d})", count, rows * cols - blocked_count, blocked_count);

    for (s64 i = 0; i < rows; ++i) {
        for (s64 j = 0; j < cols; ++j) {
            print("{c}\\", seen[i][j] ? seen[i][j] : (grid[i][j] == TRACE_BLOCKED ? '#' : '.'));
        }
        print("");
    }

    for (s64 i = 85; i < 88; ++i) {
        for (s64 j = 118; j < 121; ++j) {
            print("{c}\\", seen[i][j] ? seen[i][j] : (grid[i][j] == TRACE_BLOCKED ? '#' : '.'));
        }
        print("");
    }
}
