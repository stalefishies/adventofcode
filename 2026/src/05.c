#include "aoc.h"

enum {
    OP_PSH, OP_POP, OP_MUL, OP_DIV, OP_SWP, OP_OCT
};

typedef struct Operation {
    u8 op;
    u8 val_1;
    u8 val_2;
} Operation;

#define ARR_T Operation
#define ARR_N op
#include "arr.h"

#define SET_KEY u64
#include "set.h"

u64 apply(Operation op, u64 value) {
    u64 output = 0;

    switch (op.op) {
        case OP_PSH: { output = value * 10 + op.val_1; } break;
        case OP_POP: { output = value / 10;            } break;
        case OP_MUL: { output = value * op.val_1;      } break;
        case OP_DIV: { output = value / op.val_1;      } break;

        case OP_SWP: {
            if (op.val_1 == 0 && value == 0) { return op.val_2; }

            for (u64 d = 1; d <= value; d *= 10) {
                u64 digit = (value / d) % 10;
                digit = (digit == op.val_1 ? op.val_2 : digit);

                output += d * digit;
            }
        } break;
        
        case OP_OCT: {
            for (u64 o = 1, d = 1; o <= value; o *= 8, d *= 10) {
                u64 digit = (value / o) % 8;
                output += d * digit;
            }
        } break;
    }

    return (output > 9999 ? value : output);
}

void pressButtons(set_t *seen, Operation *ops) {
    s64   ops_size = opLen(ops);
    s64  init_size = seen->num;
    u64 *init_seen = alloc(u64, init_size);

    u64 *at = init_seen;
    SetFor(*seen, i) { *at++ = i; }

    for (s64 i = 0; i < init_size; ++i) {
        u64 init = init_seen[i];

        for (s64 j = 0; j < ops_size; ++j) {
            u64 output = apply(ops[j], init);
            setAdd(seen, output);
        }
    }
}

void solver(void) {
    Operation *ops = NULL;

    PARSE_INPUT(" ") {
        pAssert("[");

        if (pAccept("oct")) {
            opPush(&ops, (Operation){ OP_OCT, 0, 0 });
        } else if (pAccept("bksp")) {
            opPush(&ops, (Operation){ OP_POP, 0, 0 });
        } else if (pAccept("*")) {
            opPush(&ops, (Operation){ OP_MUL, pNum(), 0 });
        } else if (pAccept("/")) {
            opPush(&ops, (Operation){ OP_DIV, pNum(), 0 });
        } else {
            u8 value = pNum();

            if (pAccept("->")) {
                u8 swap = pNum();
                opPush(&ops, (Operation){ OP_SWP, value, swap });
            } else {
                opPush(&ops, (Operation){ OP_PSH, value, 0 });
            }
        }

        pAssert("]");
    }

    set_t seen = {};
    setAdd(&seen, 0);

    for (s64 i = 0; i < 3; ++i) {
        pressButtons(&seen, ops);
    }

    u64 sum = 0;
    SetFor(seen, i) { sum += i; }
    solve("{u}", sum);

    s64 seen_size = seen.num;
    for (;;) {
        pressButtons(&seen, ops);

        if (seen.num == seen_size) { break; }
        seen_size = seen.num;
    }

    sum = 0;
    SetFor(seen, i) { sum += i; }
    solve("{u}", sum);
}
