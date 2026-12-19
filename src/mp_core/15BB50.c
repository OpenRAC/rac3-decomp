#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015C688(u32 *, u32);
extern u32 func_0015C0C4(const u32 *);
extern void func_0015CC7C(u32 *, const u32 *, const u32 *, const u32 *);
/* --- end of declarations from other files --- */

typedef struct Rc4State {
    u32 count;
    u32 x;
    u32 y;
    u8 s[256];
} Rc4State;

typedef struct Sha1Block {
    u8 b[64];
} Sha1Block;

typedef struct Sha1State {
    u8 buffer[64];
    u32 digest[5];
    s32 mode;
    u32 countLo;
    u32 countHi;
} Sha1State;

extern Sha1State D_1A29A8;
extern void func_0015D680(s32 *);
extern void func_001BAB70(Sha1State *, u32, s32);
extern void func_001B8C20(Sha1State *);
extern void func_001BABA0(void *, const void *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
void func_0015BBC8(u32 *, const u32 *, const u32 *, const u32 *);
void func_0015D128(const void *, const void *, const void *, void *);
u32 func_0015D278(const void *, const void *, const u8 *, u8 *, u32);

LINKER_REMNANT("asm/mp_core/remnants", func_0015BB50);
/* localdecomp:start func_0015BB60 */
void func_0015BB60(u32 *a, u32 bit)
{
    u32 i = bit >> 5;
    u32 *p = a + i;
    *p &= (1 << bit) - 1;
    for (i++; i < 32; i++) {
        a[i] = 0;
    }
}
/* localdecomp:end func_0015BB60 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0015BBC8);
/* Saves the caller-saved $3 and $8-$10 with sq, and counts leading zeros with PLZCW. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C0C4);
/* Saves the caller-saved $3, $8 and $9 with sq, and leaves both b delay slots empty. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C144);
/* Saves the argument registers $4-$9 with sq; its or-moves swap $4 and $5 with no temporary. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C1C4);
/* Saves the argument registers $4-$9 with sq and moves registers with or. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C2FC);
/* Saves the argument registers $4-$6 with sq, moves with or and keeps the carry in a 64-bit sum. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C448);
/* The same hand-written carry loop as 0015C448, with a word count clamped to 32. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C4CC);
/* Saves the argument registers $4-$6 with sq, moves with or and keeps the borrow in a 64-bit sum. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C568);
/* The same hand-written borrow loop as 0015C568, with a word count clamped to 32. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C5EC);
/* Moves with or, copies 128-bit words with lq/sq and leaves its jal delay slots empty. */
ASM_FUNC("asm/mp_core/handwritten", func_0015C688);
/* Saves the argument registers $4-$6 with sq and moves registers with or. */
ASM_FUNC("asm/mp_core/handwritten", func_0015CAB4);
/* Saves the argument registers $4-$7 with sq and moves registers with or. */
ASM_FUNC("asm/mp_core/handwritten", func_0015CC7C);
/* localdecomp:start func_0015CE58 */
void func_0015CE58(Rc4State *ctx, const u8 *key)
{
    u8 *s = ctx->s;
    u8 i = 0;
    u8 j;
    u8 t;
    u32 k;

    do {
        s[i] = ~i;
        i++;
    } while (i != 0);
    j = 0;
    k = 0;
    do {
        j = j + key[k] + s[i];
        k = (k + 1) & 0x3F;
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i += 3;
    } while (i != 0);
    ctx->x = 0;
    ctx->y = 0;
    ctx->count = 0;
}
/* localdecomp:end func_0015CE58 */
/* localdecomp:start func_0015CEE8 */
void func_0015CEE8(Rc4State *ctx, const u8 *key, u32 seed)
{
    u8 *s = ctx->s;
    u8 i = 0;
    u8 j;
    u8 t;
    u32 k;

    do {
        s[i] = ~i;
        i++;
    } while (i != 0);
    j = 0;
    k = 0;
    do {
        j = j + ((u8 *)&seed)[k] + s[i];
        k = (k + 1) & 3;
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i += 5;
    } while (i != 0);
    j = 0;
    k = 0;
    do {
        j = j + key[k] + s[i];
        k = (k + 1) & 0x3F;
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i += 3;
    } while (i != 0);
    ctx->x = 0;
    ctx->y = 0;
    ctx->count = 0;
}
/* localdecomp:end func_0015CEE8 */
/* localdecomp:start func_0015CFD0 */
void func_0015CFD0(Rc4State *ctx, u8 *data, u32 len)
{
    u8 x = ctx->x;
    u8 y = ctx->y;
    u8 *s = ctx->s;
    u8 t;
    u8 c;
    u32 n;

    for (n = 0; n < len; n++) {
        x += 5;
        y += s[x];
        t = s[x];
        s[x] = s[y];
        s[y] = t;
        c = data[n];
        t = s[(u8)(s[x] + s[y])];
        y += s[c];
        data[n] = c ^ t;
    }
    ctx->x = x;
    ctx->y = y;
    ctx->count += len;
}
/* localdecomp:end func_0015CFD0 */
/* localdecomp:start func_0015D078 */
void func_0015D078(Rc4State *ctx, u8 *data, u32 len)
{
    u8 x = ctx->x;
    u8 y = ctx->y;
    u8 *s = ctx->s;
    u8 t;
    u8 c;
    u32 n;

    for (n = 0; n < len; n++) {
        x += 5;
        y += s[x];
        t = s[x];
        s[x] = s[y];
        s[y] = t;
        c = data[n];
        t = s[(u8)(s[x] + s[y])];
        data[n] = c ^ t;
        y += s[data[n]];
    }
    ctx->x = x;
    ctx->y = y;
    ctx->count += len;
}
/* localdecomp:end func_0015D078 */
LINKER_REMNANT("asm/mp_core/remnants", func_0015D120);
/* localdecomp:start func_0015D128 */
void func_0015D128(const void *mod, const void *exp, const void *src, void *dst)
{
    u32 e[32];
    u32 m[32];
    u32 x[32];
    u32 r[32];

    func_0011D380(e, exp, 64);
    func_0011D534(&e[16], 0, 64);
    func_0011D380(m, mod, 64);
    func_0011D534(&m[16], 0, 64);
    func_0011D380(x, src, 64);
    func_0011D534(&x[16], 0, 64);
    func_0015BBC8(r, x, e, m);
    func_0011D380(dst, r, 64);
}
/* localdecomp:end func_0015D128 */
/* localdecomp:start func_0015D200 */
void func_0015D200(const void *mod, const void *src, void *dst, u32 size)
{
    u32 e[16];

    func_0011D534(e, 0, 64);
    e[0] = 17;
    func_0015D278(mod, e, src, dst, size);
}
/* localdecomp:end func_0015D200 */
/* localdecomp:start func_0015D278 */
u32 func_0015D278(const void *mod, const void *exp, const u8 *src, u8 *dst, u32 size)
{
    u32 done = 0;

    while (size >= 64) {
        func_0015D128(mod, exp, src, dst);
        src += 64;
        dst += 64;
        size -= 64;
        done += 64;
    }
    return done;
}
/* localdecomp:end func_0015D278 */
TEXT_FILL(1);
/* localdecomp:start func_0015D310 */
void func_0015D310(Sha1State *ctx)
{
    *ctx = D_1A29A8;
    func_0015D680(&ctx->mode);
}
/* localdecomp:end func_0015D310 */
/* localdecomp:start func_0015D3D8 */
void func_0015D3D8(Sha1State *ctx, const u8 *data, u32 len)
{
    u32 lo;
    u32 idx;

    lo = ctx->countLo;
    ctx->countLo = lo + (len << 3);
    if (ctx->countLo < lo) {
        ctx->countHi++;
    }
    ctx->countHi += len >> 29;
    idx = (lo >> 3) & 0x3F;
    if (idx != 0) {
        u8 *p = ctx->buffer + idx;
        idx = 64 - idx;
        if (len < idx) {
            func_0011D380(p, data, len);
            return;
        }
        func_0011D380(p, data, idx);
        data += idx;
        len -= idx;
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
    }
    while (len >= 64) {
        *(Sha1Block *)ctx->buffer = *(Sha1Block *)data;
        data += 64;
        len -= 64;
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
    }
    func_0011D380(ctx->buffer, data, len);
}
/* localdecomp:end func_0015D3D8 */
/* localdecomp:start func_0015D570 */
void func_0015D570(Sha1State *ctx, u8 *out, u32 outLen)
{
    s32 idx;
    u8 *p;

    idx = ctx->countLo;
    idx = (idx >> 3) & 0x3F;
    p = ctx->buffer + idx;
    idx = 63 - idx;
    *p++ = 0x80;
    if (idx < 8) {
        func_0011D534(p, 0, idx);
        func_001BAB70(ctx, 64, ctx->mode);
        func_001B8C20(ctx);
        func_0011D534(ctx->buffer, 0, 56);
    } else {
        func_0011D534(p, 0, idx - 8);
    }
    ((u32 *)ctx->buffer)[14] = ctx->countHi;
    ((u32 *)ctx->buffer)[15] = ctx->countLo;
    func_001BAB70(ctx, 56, ctx->mode);
    func_001B8C20(ctx);
    if (outLen > 20) {
        func_0011D534(out + 20, 0, outLen - 20);
        outLen = 20;
    }
    func_001BABA0(out, ctx->digest, outLen);
    *(u32 *)ctx->buffer = 0;
}
/* localdecomp:end func_0015D570 */
