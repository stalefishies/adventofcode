#include "aoc.h"

s64 solve_frag(u8 *instr, String frag) {
    for (s64 instr_len = 1; instr_len < frag.size; ++instr_len) {
        for (s64 i = 0; i < instr_len; ++i) { instr[i] = '\0'; }

        bool valid = true;
        for (s64 i = 0; i < frag.size; ++i) {
            if (frag.data[i] == '?') { continue; }

            s64 pos = i % instr_len;
            if (!instr[pos]) {
                instr[pos] = frag.data[i];
            } else if (instr[pos] != frag.data[i]) {
                valid = false;
                break;
            }
        }

        if (valid) { return instr_len; }
    }

    return frag.size;
}

void solver(void) {
    String full_frag = {
        .size = 0,
        .data = alloc(u8, input.file.size),
    };

    u8 frag_buffer[8] = {};

    s64 total_len = 0;
    u8 *full_pos  = full_frag.data;
    PARSE_INPUT("\n") {
        String frag = pGet();

        for (s64 i = 0; i < frag.size; ++i) {
            *full_pos++ = frag.data[i];
            ++full_frag.size;
        }

        total_len += solve_frag(frag_buffer, frag);
    }

    u8 *full_buffer = alloc(u8, full_frag.size);

    solve("{d}", total_len);
    solve("{d}", solve_frag(full_buffer, full_frag));
}
