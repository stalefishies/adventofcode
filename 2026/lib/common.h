#ifndef COMMON_HGUARD
#define COMMON_HGUARD

#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>

#define EXPORT __attribute__((__visibility__("default")))
#define UNUSED __attribute__((unused))

#define AOC_YEAR 2026
#if defined(AOC_DAY) && !(AOC_DAY + 0 >= 1)
#   error Invalid day
#endif

typedef    int8_t s8;
typedef   int16_t s16;
typedef   int32_t s32;
typedef   int64_t s64;
typedef   uint8_t u8;
typedef  uint16_t u16;
typedef  uint32_t u32;
typedef  uint64_t u64;

typedef struct { s64 size; u8 *data; } String;
#define strLiteral(literal) ((String){ .size = (s64)(sizeof (literal)) - 1, .data = (u8 *)(literal) })
#define strVarArg(string) (int)(string).size, (string).data

typedef struct AllocCtx AllocCtx;
typedef struct Solution { String one, two; } Solution;
typedef Solution Solver(void);

EXPORT String print(const char *fmt, ...);
EXPORT void _Noreturn error(const char *fmt, ...);

#endif /* COMMON_HGUARD */
