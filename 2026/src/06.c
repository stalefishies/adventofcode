#include "aoc.h"

typedef struct Vertex {
    union {
        u16 cxn[4];
        u64 exists;
    };

    u16 index, set, r, d;
} Vertex;

void insertCxn(Vertex *vertex, u16 other) {
    if      (!vertex->cxn[0]) { vertex->cxn[0] = other; return; }
    else if (!vertex->cxn[1]) { vertex->cxn[1] = other; return; }
    else if (!vertex->cxn[2]) { vertex->cxn[2] = other; return; }
    else if (!vertex->cxn[3]) { vertex->cxn[3] = other; return; }
    else {
        error("Trying to insert a connection into a vertex which already has 4 connections");
    }
}

void solver(void) {
    // Initial parse to get the maximum vertex index
    s64 num_index = input.line_count;
    s64 max_index = 0;

    PARSE_INPUT("\n") {
        s64 index = pNum();
        if (index > max_index) { max_index = index; }

        pAssert("-");
        do {
            u16 other = pNum();
            if (other > max_index) { max_index = other; }
        } while (pAccept(","));
    }

    // Allocate and zero-initialise an array to store the vertices
    Vertex *vertices = alloc(Vertex, max_index + 1);
    for (u16 i = 1; i <= max_index; ++i) {
        vertices[i] = (Vertex){};
    }

    // Parse the input to load the connections in an arbitrary order
    // A vertex is invalid if it is still zero-initialised after this
    PARSE_INPUT("\n") {
        u16 index = pNum();
        vertices[index].index = index;

        pAssert("-");
        do {
            u16 other = pNum();
            vertices[other].index = other;

            insertCxn(&vertices[index], other);
            insertCxn(&vertices[other], index);
        } while (pAccept(","));
    }

    // Choose a two-connection vertex to be the top-left
    u16 origin = 0;
    for (u16 index = 1; index <= max_index; ++index) {
        if (vertices[index].cxn[0] && !vertices[index].cxn[2]) {
            origin = index;
            break;
        }
    }

    vertices[origin].d   = vertices[origin].cxn[0];
    vertices[origin].r   = vertices[origin].cxn[1];
    vertices[origin].set = 1;

    u16 *queue = alloc(u16, num_index);
    queue[0] = origin;
    u16 queue_lo = 0;
    u16 queue_hi = 1;

    while (queue_lo < queue_hi) {
        u16 index  = queue[queue_lo++];
        Vertex *vd = &vertices[vertices[index].d];
        Vertex *vr = &vertices[vertices[index].r];

        if (!vd->index && !vr->index) {
            // at bottom-right corner, do nothing
        } else if (!vd->index) {
            // at bottom edge: set (R -> R) and enqueue it
            for (int j = 0; j < 4 && vr->cxn[j]; ++j) {
                if (!vertices[vr->cxn[j]].set) {
                    vr->r   = vr->cxn[j];
                    break;
                }
            }

            if (!vr->set) {
                vr->set = 1;
                queue[queue_hi++] = vr->index;
            }
        } else if (!vr->index) {
            // at right edge: set (D -> D) and enqueue it
            for (int i = 0; i < 4 && vd->cxn[i]; ++i) {
                if (!vertices[vd->cxn[i]].set) {
                    vd->d   = vd->cxn[i];
                    break;
                }
            }

            if (!vd->set) {
                vd->set = 1;
                queue[queue_hi++] = vd->index;
            }
        } else {
            if (vd->set) {
                // simpler case, where we've done down already
                vr->d = vd->r;
            } else {
                // find common vertex for (D -> R) and (R -> D)
                for (int i = 0; i < 4 && vd->cxn[i]; ++i) {
                    if (vertices[vd->cxn[i]].set) { continue; }

                    for (int j = 0; j < 4 && vr->cxn[j]; ++j) {
                        if (vertices[vr->cxn[j]].set) { continue; }

                        if (vd->cxn[i] == vr->cxn[j]) {
                            vd->r = vr->d = vd->cxn[i];
                            break;
                        }
                    }

                    if (vd->r) { break; }
                }

                // find (D -> D) from remaining unset vertices on D
                for (int i = 0; i < 4 && vd->cxn[i]; ++i) {
                    u16 cxn = vd->cxn[i];
                    if (cxn != vd->r && !vertices[cxn].set) {
                        vd->d = cxn;
                        break;
                    }
                }

                // enqueue down
                if (!vd->set) {
                    vd->set = 1;
                    queue[queue_hi++] = vd->index;
                }
            }

            // find (R -> R) from remaining unset vertices on R
            for (int j = 0; j < 4 && vr->cxn[j]; ++j) {
                u16 cxn = vr->cxn[j];
                if (cxn != vr->d && !vertices[cxn].set) {
                    vr->r = cxn;
                    break;
                }
            }

            // enqueue right
            if (!vr->set) {
                vr->set = 1;
                queue[queue_hi++] = vr->index;
            }
        }
    }

    // convert to grid
    u16 rows = 0;
    u16 cols = 0;
    for (u16 at = origin; at; at = vertices[at].d) { ++rows; }
    for (u16 at = origin; at; at = vertices[at].r) { ++cols; }

    u16 **grid = alloc2D(u16, rows, cols);
    for (u16 i = 0, base = origin; base; ++i, base = vertices[base].d)
    for (u16 j = 0,   at =   base;   at; ++j,   at = vertices[  at].r) {
        grid[i][j] = at;
    }

    solve("{u}", grid[(rows - 1) / 2][(cols - 1) / 2]);

    /********
     * Part 2
     *
     * Let xn be the coordinates of vertex n in the grid array, and yn be the
     * coordinates of vertex n in the answer's coordinate space. We map xn
     * onto yn by an affine transformation:
     *
     *  yn = P xn + d
     *
     * We seek to find P and d. Then, the final answer will be:
     *
     *  y2026 = P x2026 + d
     *
     * Now, define un as xn relative to x1, and vn as yn relative to y1:
     *
     *  un = xn - x1
     *  vn = yn - y1
     *
     * Then, we combine u2 and u3 into a 2x2 matrix, and the same with v:
     *
     *  vn = P un
     *  (v2 v3) = P (u2 u3)
     *  P = (v2 v3) (u2 u3)^-1
     *
     * Once we have P, we can get d from x1 and y1, and so y2026.
     ***/

    s16 y11 = 47;
    s16 y12 = 30;
    s16 y21 = 29;
    s16 y22 = 59;
    s16 y31 = 56;
    s16 y32 = 35;

    s16 x01, x02, x11, x12, x21, x22, x31, x32;
    for (u16 i = 0; i < rows; ++i)
    for (u16 j = 0; j < cols; ++j) {
        switch (grid[i][j]) {
            case 2026: { x01 = i; x02 = j; } break;
            case    1: { x11 = i; x12 = j; } break;
            case    2: { x21 = i; x22 = j; } break;
            case    3: { x31 = i; x32 = j; } break;
        }
    }

    s16 u21 = x21 - x11;
    s16 u22 = x22 - x12;
    s16 u31 = x31 - x11;
    s16 u32 = x32 - x12;

    s16 v21 = y21 - y11;
    s16 v22 = y22 - y12;
    s16 v31 = y31 - y11;
    s16 v32 = y32 - y12;

    s16 det = u21 * u32 - u31 * u22;
    s16 p11 = (v21 * u32 - v31 * u22) / det;
    s16 p12 = (v31 * u21 - v21 * u31) / det;
    s16 p21 = (v22 * u32 - v32 * u22) / det;
    s16 p22 = (v32 * u21 - v22 * u31) / det;

    s16 d1 = y11 - (p11 * x11 + p12 * x12);
    s16 d2 = y12 - (p21 * x11 + p22 * x12);

    s16 y01 = p11 * x01 + p12 * x02 + d1;
    s16 y02 = p21 * x01 + p22 * x02 + d2;

    solve("{d16},{d16}", y01, y02);
}
