#include "common.h"

/* localdecomp:start func_L39_004F48B8 */
typedef struct V_004F48B8 V_004F48B8;
typedef struct {
    s32 (*f0)(V_004F48B8 *, void *, s32);
} VT_004F48B8;
struct V_004F48B8 { VT_004F48B8 *vt; };
typedef struct { s32 f0; s32 type; V_004F48B8 *obj; } E_004F48B8;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } A_004F48B8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} O_004F48B8;
typedef struct { u8 pad[0x2C]; s32 flags; } C_004F48B8;
extern s32 D_L39_0046D650[];
extern s32 D_L39_0046D678[];
extern s32 D_L39_0046D698[];
extern s32 func_L39_004F7320(E_004F48B8 **, void *, s32);
extern s32 func_L39_004F7648(s32);
extern s32 func_L39_004F6060(void *, void *, s32);
extern s32 func_L39_004F60D8(void *, s32 *, s32, s32);
extern s32 func_L39_004F5F38(void *, s32 *, void *);
extern s32 func_L39_004F5EA0(void *, void *, void *);

/* crypto_algorithm_set_create: Builds a 0x28-byte record that names three algorithms and registers it in the context under entry_key.
 * Each of the three name strings (names->f0, f8, f10) is looked up in its own table (D_L39_0046D650, D_L39_0046D678, D_L39_0046D698); the second and third entries also get their parameter objects. Fails with 0x201 when the third entry has type 2 and the second is not type 6 or 7.
 * Parameters: entry_key is the key the record is stored under, ctx the pool context (flags at +0x2C get bit 3), names the five-word request.
 * Returns 0 or a library error code. */
s32 func_L39_004F48B8(void *entry_key, C_004F48B8 *ctx, A_004F48B8 *names) {
    E_004F48B8 *first;
    E_004F48B8 *second;
    E_004F48B8 *third;
    O_004F48B8 *set;
    s32 err;

    if ((err = func_L39_004F7320(&first, D_L39_0046D650, names->f0)) != 0) return err;
    if ((err = func_L39_004F7320(&second, D_L39_0046D678, names->f8)) != 0) return err;
    if ((err = func_L39_004F7320(&third, D_L39_0046D698, names->f10)) != 0) return err;
    if (third->type == 2 && second->type != 6 && second->type != 7) return 0x201;
    if ((err = func_L39_004F6060(ctx, &set, 0x28)) != 0) return err;
    set->f20 = third->type;
    if ((err = func_L39_004F60D8(ctx, &set->f0, names->f0, func_L39_004F7648(names->f0) + 1)) != 0) return err;
    set->f18 = (s32)first->obj;
    if ((err = first->obj->vt->f0(first->obj, ctx, names->f4)) != 0) return err;
    if ((err = func_L39_004F5F38(ctx, &set->f4, first->obj)) != 0) return err;
    if ((err = func_L39_004F60D8(ctx, &set->f8, names->f8, func_L39_004F7648(names->f8) + 1)) != 0) return err;
    set->f24 = second->type;
    set->f1C = (s32)second->obj;
    if ((err = second->obj->vt->f0(second->obj, ctx, names->fC)) != 0) return err;
    if ((err = func_L39_004F5F38(ctx, &set->fC, second->obj)) != 0) return err;
    if ((err = func_L39_004F60D8(ctx, &set->f10, names->f10, func_L39_004F7648(names->f10) + 1)) != 0) return err;
    ctx->flags |= 8;
    return func_L39_004F5EA0(ctx, entry_key, set);
}
/* localdecomp:end func_L39_004F48B8 */

/* localdecomp:start func_L39_004F4AE8 */
/* log: candidate C, with the file's prototype of func_L39_004F5F38 (void *, s32 *, void *): cast &p at the call */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} S_004F4AE8;
extern s32 func_L39_004F5F38(void *, s32 *, void *);
extern s32 func_L39_00506700(s32, void *, s32, s32, s32, s32, s32, s32);

/* crypto_algorithm_set_apply: Looks up the algorithm set registered under key a0 in context a1 and passes its fields to func_L39_00506700 with the context's field at +0x14.
 * Returns that call's result, or 0 if the lookup fails. */
s32 func_L39_004F4AE8(void *key, void *ctx) {
    S_004F4AE8 *p;
    if (func_L39_004F5F38(ctx, (s32 *)&p, key) != 0) {
        return 0;
    }
    return func_L39_00506700(0, (u8 *)ctx + 0x14, p->f18, p->f4, p->f1C, p->fC, p->f20, p->f24);
}
/* localdecomp:end func_L39_004F4AE8 */

LINKER_REMNANT("asm/levels", func_L39_004F4B50);

LINKER_REMNANT("asm/levels", func_L39_004F4B58);

LINKER_REMNANT("asm/levels", func_L39_004F4B60);

/* localdecomp:start func_L39_004F4B68 */
extern s32 func_L39_004F6060(void *, void *, s32);
extern void func_L39_004F7510(void *, void *, s32);
extern s32 func_L39_004F5EA0(void *, void *, void *);

/* param_u32_create: Creates a 4-byte parameter: copies four bytes from src into a new pool buffer and registers it in the context under key.
 * Parameters: key, ctx (pool context), src. Returns 0 or an error code from the allocator or the entry list. */
s32 func_L39_004F4B68(void *key, void *ctx, void *src) {
    void *buf;
    s32 err = func_L39_004F6060(ctx, &buf, 4);
    if (err == 0) {
        func_L39_004F7510(buf, src, 4);
        err = func_L39_004F5EA0(ctx, key, buf);
    }
    return err;
}
/* localdecomp:end func_L39_004F4B68 */

LINKER_REMNANT("asm/levels", func_L39_004F4BD8);

LINKER_REMNANT("asm/levels", func_L39_004F4BE0);

/* localdecomp:start func_L39_004F4BE8 */
extern s32 func_L39_004F6060(void *, void *, s32);
extern s32 func_L39_004F60D8(void *, s32 *, s32, s32);
extern s32 func_L39_004F5EA0(void *, void *, void *);

/* param_bytes_create: Creates a byte-string parameter: src is a pointer and length pair. The bytes are copied into a pool buffer and the length is stored in the second word of the new 8-byte record, which is registered under key.
 * Parameters: key, ctx (pool context), src (pointer, length). Returns 0 or an error code. */
s32 func_L39_004F4BE8(void *key, void *ctx, s32 *src) {
    s32 *buf;
    s32 err = func_L39_004F6060(ctx, &buf, 8);
    if (err != 0) {
        return err;
    }
    err = func_L39_004F60D8(ctx, buf, src[0], src[1]);
    if (err != 0) {
        return err;
    }
    buf[1] = src[1];
    return func_L39_004F5EA0(ctx, key, buf);
}
/* localdecomp:end func_L39_004F4BE8 */

LINKER_REMNANT("asm/levels", func_L39_004F4C68);
