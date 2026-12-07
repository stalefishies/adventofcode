#include "aoc.h"

typedef struct { s64 value, count; } Value;

#define ARR_T Value
#define ARR_CMP_AS(v) (v.count)
#include "arr.h"

#define SET_KEY s64
#define SET_MAP s64
#include "set.h"

void solver(void) {
    set_t set = {0};

    PARSE_INPUT("\n") {
        s64 value = pNum();
        setWrite(&set, value, setGet(set, value) + 1);
    }

    Value *values = NULL;
    SetFor(set, value) {
        s64 count = setGet(set, value);

        arrPush(&values, (Value){ value, count });
    }

    arrSortDec(values);
    s64 len = arrLen(values);

    solve("{d}", values[0].value * values[1].value * values[2].value);
    solve("{d}", values[len - 1].value * values[len - 2].value * values[len - 3].value);
}
