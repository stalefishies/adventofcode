#ifndef PARSER_HGUARD
#define PARSER_HGUARD

#include "common.h"

EXPORT bool   pDoneCtx      (String *ctx);
EXPORT bool   pAcceptCtx    (String *ctx, const String key);
EXPORT void   pAssertCtx    (String *ctx, const String key);
EXPORT u8     pPeekCtx      (String *ctx);
EXPORT u8     pCharCtx      (String *ctx);
EXPORT String pStringCtx    (String *ctx, s64 size);
EXPORT String pSplitCtx     (String *ctx, const String key);
EXPORT s64    pNumCtx       (String *ctx);
EXPORT bool   parseSplitCtx (String *ctx, String *split_ctx, const String key);

#define PARSE_STRING(str) for (String _p_ctx = (str); _p_ctx.size > 0; )
#define PARSE_SPLIT(lit)                            \
    for (String _p_ctx_##__LINE__ = _p_ctx;         \
        parseSplitCtx(&_p_ctx, &_p_ctx_##__LINE__,  \
            strLiteral(lit));                       \
    )
#define PARSE_INPUT(lit)                                \
    if (input.size == 0) { error("No input found"); } \
    PARSE_STRING(input) PARSE_SPLIT("" lit)

#define pGet()          (_p_ctx)
#define pSet(str)       (_p_ctx = str)
#define pLen()          (_p_ctx.size)
#define pCtx()          (&_p_ctx)
#define pDone()         pDoneCtx    (pCtx())
#define pAccept(lit)    pAcceptCtx  (pCtx(), strLiteral(lit))
#define pAssert(lit)    pAssertCtx  (pCtx(), strLiteral(lit))
#define pPeek()         pPeekCtx    (pCtx())
#define pChar()         pCharCtx    (pCtx())
#define pString(len)    pStringCtx  (pCtx(), len)
#define pSplit(lit)     pSplitCtx   (pCtx(), strLiteral(lit))
#define pNum()          pNumCtx     (pCtx())

#endif /* PARSER_HGUARD */


#ifdef  AOC_IMPLEMENTATION
#ifndef PARSER_IMPLEMENTED
#define PARSER_IMPLEMENTED

#include "string.h"

bool pDoneCtx(String *ctx) { return ctx->size == 0; }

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

u8 pPeekCtx(String *ctx) {
    if (ctx->size == 0) { return 0; }
    return *ctx->data;
}

u8 pCharCtx(String *ctx) {
    if (ctx->size == 0) { return 0; }
    --ctx->size;
    return *ctx->data++;
}

String pStringCtx(String *ctx, s64 size) {
    if (ctx->size < size) { size = ctx->size; }
    
    String ret = *ctx;
    ret.size   = size;
    ctx->size -= size;
    ctx->data += size;
    return ret;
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

bool parseSplitCtx(String *ctx, String *split_ctx, const String key) {
    if (key.size == 0) { return ctx->size > 0; }
    ctx->data = split_ctx->data;

    if (split_ctx->size == 0) {
        ctx->size = 0;
        return false;
    }

    s64 offset = strIndex(*split_ctx, key);
    if (offset < 0) {
        ctx->size        = split_ctx->size;
        split_ctx->data += split_ctx->size;
        split_ctx->size  = 0;
    } else {
        ctx->size        = offset;
        split_ctx->size -= offset + key.size;
        split_ctx->data += offset + key.size;
    }

    return true;
}

#endif /* PARSER_IMPLEMENTED */
#endif /* AOC_IMPLEMENTATION */
