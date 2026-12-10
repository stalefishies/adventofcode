#ifndef PARSER_HGUARD
#define PARSER_HGUARD

#include "common.h"

EXPORT bool   pDoneCtx      (String *ctx);
EXPORT u8     pPeekCtx      (String *ctx);
EXPORT u8     pCharCtx      (String *ctx);
EXPORT String pSizeCtx      (String *ctx, s64 size);
EXPORT String pClassCtx     (String *ctx, const String class);
EXPORT s64    pNumCtx       (String *ctx);
EXPORT bool   pAcceptCtx    (String *ctx, const String key);
EXPORT void   pAssertCtx    (String *ctx, const String key);
EXPORT String pSplitCtx     (String *ctx, const String key);

EXPORT bool _p_ctx_loop(String *ctx, String *ctx_rem, const String key);

#define PARSE_STRING(str, ...) for (                \
    String _p_ctx_remaining = (str),                \
        _p_ctx = { .size = 0, .data = (str).data }; \
    _p_ctx_loop(&_p_ctx, &_p_ctx_remaining,         \
        strLiteral(__VA_ARGS__));                   \
)

#define PARSE_INPUT(...) PARSE_STRING(input.file, __VA_ARGS__)

#define pGet()          (_p_ctx)
#define pSet(str)       (_p_ctx = str)
#define pLen()          (_p_ctx.size)
#define pCtx()          (&_p_ctx)
#define pDone()         pDoneCtx    (pCtx())
#define pPeek()         pPeekCtx    (pCtx())
#define pChar()         pCharCtx    (pCtx())
#define pSize(size)     pSizeCtx    (pCtx(), size)
#define pClass(class)   pClassCtx   (pCtx(), strLiteral(class))
#define pNum()          pNumCtx     (pCtx())
#define pAccept(lit)    pAcceptCtx  (pCtx(), strLiteral(lit))
#define pAssert(lit)    pAssertCtx  (pCtx(), strLiteral(lit))
#define pSplit(lit)     pSplitCtx   (pCtx(), strLiteral(lit))

#endif /* PARSER_HGUARD */


#ifdef  AOC_IMPLEMENTATION
#ifndef PARSER_IMPLEMENTED
#define PARSER_IMPLEMENTED

#include "string.h"

bool pDoneCtx(String *ctx) { return ctx->size == 0; }

u8 pPeekCtx(String *ctx) {
    if (ctx->size == 0) { return 0; }
    return *ctx->data;
}

u8 pCharCtx(String *ctx) {
    if (ctx->size == 0) { return 0; }
    --ctx->size;
    return *ctx->data++;
}

String pSizeCtx(String *ctx, s64 size) {
    if (ctx->size < size) { size = ctx->size; }
    
    String ret = *ctx;
    ret.size   = size;
    ctx->size -= size;
    ctx->data += size;
    return ret;
}

String pClassCtx(String *ctx, const String class) {
    (void)class;
    return (String){ .size = 0, .data = ctx->data };
}

s64 pNumCtx(String *ctx) {
    if (ctx->size == 0) { return 0; }
    u8 *at = ctx->data;
    u8 *hi = ctx->data + ctx->size;

    s64 sign = 1;
    if (*at == '-') {
        sign = -1;
        ++at;
    } else if (*at == '+') {
        ++at;
    }

    bool read = false;
    s64 value = 0;
    while (at < hi && *at >= '0' && *at <= '9') {
        read = true;
        value *= 10;
        value += *at++ - '0';
    }

    if (read) {
        ctx->size = hi - at;
        ctx->data   = at;
        return sign * value;
    } else { return 0; }
}

bool pAcceptCtx(String *ctx, const String key) {
    if (key.size > ctx->size) { return false; }

    for (s64 i = 0; i < key.size; ++i) {
        if (ctx->data[i] != key.data[i]) { return false; }
    }

    ctx->size -= key.size;
    ctx->data += key.size;
    return true;
}

void pAssertCtx(String *ctx, const String key) {
    if (!pAcceptCtx(ctx, key)) { error("parse assertion failure on '{S}'", key); }
}

String pSplitCtx(String *ctx, const String key) {
    String split = *ctx;

    s64 offset = strIndex(*ctx, key);
    if (offset < 0) {
        ctx->data += ctx->size;
        ctx->size  = 0;
    } else {
        split.size = offset;
        ctx->data += offset + key.size;
        ctx->size -= offset + key.size;
    }

    return split;
}

bool _p_ctx_loop(String *ctx, String *ctx_rem, const String key) {
    if (key.size == 0) {
        // Consume all of remaining context
        if (ctx_rem->size > 0) {
            ctx->size     += ctx_rem->size;
            ctx_rem->data += ctx_rem->size;
            ctx_rem->size  = 0;
        }
    } else {
        *ctx = pSplitCtx(ctx_rem, key);
    }

    return ctx->size > 0;
}

#endif /* PARSER_IMPLEMENTED */
#endif /* AOC_IMPLEMENTATION */
