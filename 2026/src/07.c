#include "aoc.h"

#define SET_KEY  String
#define SET_EQ   strEq
#define SET_HASH strHash
#define SET_MAP  u32
#include "set.h"

#define ARR_T u32
#define ARR_EQ
#include "arr.h"

static set_t indices;
static String *names;

static s64 full_rows;
static s64 full_cols;

static s16 **full_c;
static s64 *full_vx;
static s64 *full_vy;

typedef struct Subspace {
    u32 rows, cols;

    s32 **c;
    s64 *vx;
    s64 *vy;

    u32 *rowmap;
    u32 *colmap;
} Subspace;

void addColumn(String name) {
    if (!setHas(indices, name)) {
        setAdd(&indices, name, full_cols++);
    }
}

Subspace buildSubspace(s64 full_index) {
    Subspace ss = {};

    arrPush(&ss.colmap, full_index);
    for (s64 col_at = 0; col_at < arrLen(ss.colmap);) {
        u32 i = ss.colmap[col_at++];

        for (u32 r = 0; r < full_rows; ++r) {
            if (!full_c[r][i] || arrHas(ss.rowmap, r)) { continue; }

            arrPush(&ss.rowmap, r);

            for (u32 j = 0; j < full_cols; ++j) {
                if (!full_c[r][j] || arrHas(ss.colmap, j)) { continue; }

                arrPush(&ss.colmap, j);
            }
        }
    }

    ss.rows = arrLen(ss.rowmap);
    ss.cols = arrLen(ss.colmap);

    ss.c  = alloc2D(s32, ss.rows, ss.cols);
    ss.vx = alloc(s64, ss.rows);
    ss.vy = alloc(s64, ss.rows);

    for (u32 r = 0; r < ss.rows; ++r) {
        u32 orig_r = ss.rowmap[r];

        for (u32 i = 0; i < ss.cols; ++i) {
            u32 orig_i = ss.colmap[i];
            ss.c[r][i] = full_c[orig_r][orig_i];
        }

        ss.vx[r] = full_vx[orig_r];
        ss.vy[r] = full_vy[orig_r];
    }

    return ss;
}

bool chooseElimination(Subspace ss, u32 *index, u32 *row) {
    for (u32 i = 1; i < ss.cols; ++i) {
        if (!ss.c[0][i]) { continue; }

        for (u32 r = 1; r < ss.rows; ++r) {
            if (!ss.c[r][i]) { continue; }

            *index = i;
            *row   = r;
            return true;
        }
    }

    return false;
}

u32 chooseColumn(Subspace ss) {
    for (u32 i = 1; i < ss.cols; ++i) {
        if (ss.c[0][i]) { return i; }
    }

    return 0;
}

// Eliminate column i in row s by subtracting row r
void eliminateRow(Subspace ss, u32 r, u32 s, u32 i) {
    s16 c_ri = ss.c[r][i];
    s16 c_si = ss.c[s][i];

    // Find multipliers for rows 0 and r such that the coefficients of i are
    // made equal. Then, we can subtract row r from row s.
    s64 lcm = numLCM(c_ri > 0 ? c_ri : -c_ri, c_si > 0 ? c_si : -c_si);
    s16 mr = lcm / c_ri;
    s16 ms = lcm / c_si;

    for (s64 j = 0; j < ss.cols; ++j) {
        ss.c[s][j] = ms * ss.c[s][j] - mr * ss.c[r][j];
    }

    ss.vx[s] = ms * ss.vx[s] - mr * ss.vx[r];
    ss.vy[s] = ms * ss.vy[s] - mr * ss.vy[r];

    // simplify coefficients of row s
    s64 gcd = 0;
    for (s64 j = 0; j < ss.cols; ++j) {
        s16 c = ss.c[s][j];
        if (c == 0) { continue; }

        gcd = numGCD(gcd, c > 0 ? c : -c);
    }

    gcd = numGCD(gcd, ss.vx[s]);
    gcd = numGCD(gcd, ss.vy[s]);

    if (s == 0) { gcd = ss.c[0][0] > 0 ? gcd : -gcd; }
    
    for (s64 j = 0; j < ss.cols; ++j) {
        ss.c[s][j] = ss.c[s][j] / gcd;
    }

    ss.vx[s] = ss.vx[s] / gcd;
    ss.vy[s] = ss.vy[s] / gcd;
}

void solveLocation(s64 index) {
    Subspace ss = buildSubspace(index);
    if (ss.colmap[0] != index) {
        error("Subspace did not have {d} as its first index");
    }

    for (u32 i, r;;) {
        if (!chooseElimination(ss, &i, &r)) {
            error("Could not find next elimination candidate");
        }

        // Eliminate index i from all other rows
        for (u32 s = 0; s < ss.rows; ++s) {
            if (s == r || !ss.c[s][i]) { continue; }

            eliminateRow(ss, r, s, i);
        }

        // Eliminate row r itself
        for (u32 j = 0; j < ss.cols; ++j) { ss.c[r][j] = 0; }

        // Check if we have eliminated all other columns from row 0
        bool found_coeff = 0;
        for (u32 j = 1; found_coeff == 0 && j < ss.cols; ++j) { found_coeff = ss.c[0][j]; }
        if (!found_coeff) { break; }
    }

    solve("{d},{d}", ss.vx[0] / ss.c[0][0], ss.vy[0] / ss.c[0][0]);
}

void solver(void) {
    addColumn(strLiteral("SHOVEL"));
    addColumn(strLiteral("X"));

    PARSE_INPUT("\n") {
        String name = pSplit(" ");
        addColumn(name);

        pAssert("is ");
        if (pAccept("at ")) {
            // No other names to parse
        } else if (pAccept("between ")) {
            String name_1 = pSplit(" ");
            addColumn(name_1);

            pAssert("and ");

            String name_2 = pGet();
            addColumn(name_2);
        } else {
            pSplit(" ");
            pAssert("from ");

            String base = pGet();
            addColumn(base);
        }
    }

    names = alloc(String, full_cols);
    SetFor(indices, name) { names[setGet(indices, name)] = name; }

    full_rows = input.line_count;
    full_c    = alloc2D(s16, full_rows, full_cols);
    full_vx   = alloc(s64, full_rows);
    full_vy   = alloc(s64, full_rows);

    s64 current_row = 0;
    PARSE_INPUT("\n") {
        String name = pSplit(" ");
        u32 index = setGet(indices, name);

        pAssert("is ");
        if (pAccept("at ")) {
            s32 x = pNum();
            pAssert(",");
            s32 y = pNum();

            for (s64 i = 0; i < full_cols; ++i) {
                full_c[current_row][i] = (i == index);
            }

            full_vx[current_row] = x;
            full_vy[current_row] = y;
        } else if (pAccept("between ")) {
            u32 index_1 = setGet(indices, pSplit(" "));
            pAssert("and ");
            u32 index_2 = setGet(indices, pGet());

            for (s64 i = 0; i < full_cols; ++i) {
                if (i == index) {
                    full_c[current_row][i] = 2;
                } else if (i == index_1 || i == index_2) {
                    full_c[current_row][i] = -1;
                } else {
                    full_c[current_row][i] = 0;
                }
            }

            full_vx[current_row] = 0;
            full_vy[current_row] = 0;
        } else {
            s32 dx = pNum();
            pAssert(",");
            s32 dy = pNum();
            pAssert(" from ");
            u32 other = setGet(indices, pGet());

            for (s64 i = 0; i < full_cols; ++i) {
                if (i == index) {
                    full_c[current_row][i] = 1;
                } else if (i == other) {
                    full_c[current_row][i] = -1;
                } else {
                    full_c[current_row][i] = 0;
                }
            }

            full_vx[current_row] = dx;
            full_vy[current_row] = dy;
        }

        ++current_row;
    }

    u32 shovel = setGet(indices, strLiteral("SHOVEL"));
    solveLocation(shovel);

    u32 barrel = setGet(indices, strLiteral("X"));
    solveLocation(barrel);
}
