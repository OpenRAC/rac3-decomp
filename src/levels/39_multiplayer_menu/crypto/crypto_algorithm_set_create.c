#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F48B8 */
typedef struct CryptoParamObject CryptoParamObject;
typedef struct {
    s32 (*unk_00)(CryptoParamObject *, void *, s32);
} CryptoParamMethods;
struct CryptoParamObject {
    /* 0x00 */ CryptoParamMethods *vt;
};
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 type;
    /* 0x08 */ CryptoParamObject *obj;
} CryptoAlgorithmEntry;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} CryptoAlgorithmSetRequest;
typedef struct {
    s32 unk_00;
    s32 key_b;
    s32 unk_08;
    s32 cipher_b;
    s32 unk_10;
    s32 unk_14;
    s32 key_a;
    s32 cipher_a;
    s32 type;
    s32 type2;
} CryptoAlgorithmSet;
typedef struct {
    /* 0x00 */ u8 pad[0x2C];
    /* 0x2C */ s32 flags;
} CryptoContext;
extern s32 crypto_key_algorithm_names[];
extern s32 crypto_cipher_names[];
extern s32 crypto_padding_names[];
extern s32 name_table_lookup(CryptoAlgorithmEntry **, void *, s32);
extern s32 lib_strlen(s32);
extern s32 pool_alloc(void *, void *, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);
extern s32 entry_list_find(void *, s32 *, void *);
extern s32 entry_list_append(void *, void *, void *);

/*
 * Builds a 0x28-byte record that names three algorithms and registers it in the context under
 * entry_key. Each of the three name strings (names->f0, f8, f10) is looked up in its own table
 * (`crypto_key_algorithm_names`, `crypto_cipher_names`, `crypto_padding_names`); the second and
 * third entries also get their parameter objects. Fails with 0x201 when the third entry has type 2
 * and the second is not type 6 or 7. Parameters: entry_key is the key the record is stored under,
 * ctx the pool context (flags get bit 3), names the five-word request. Returns 0 or a library
 * error code.
 */
s32 crypto_algorithm_set_create(void *entry_key, CryptoContext *ctx, CryptoAlgorithmSetRequest *names) {
    CryptoAlgorithmEntry *first;
    CryptoAlgorithmEntry *second;
    CryptoAlgorithmEntry *third;
    CryptoAlgorithmSet *set;
    s32 err;

    if ((err = name_table_lookup(&first, crypto_key_algorithm_names, names->unk_00)) != 0) return err;
    if ((err = name_table_lookup(&second, crypto_cipher_names, names->unk_08)) != 0) return err;
    if ((err = name_table_lookup(&third, crypto_padding_names, names->unk_10)) != 0) return err;
    if (third->type == 2 && second->type != 6 && second->type != 7) return 0x201;
    if ((err = pool_alloc(ctx, &set, 0x28)) != 0) return err;
    set->type = third->type;
    if ((err = pool_alloc_copy(ctx, &set->unk_00, names->unk_00, lib_strlen(names->unk_00) + 1)) != 0) return err;
    set->key_a = (s32)first->obj;
    if ((err = first->obj->vt->unk_00(first->obj, ctx, names->unk_04)) != 0) return err;
    if ((err = entry_list_find(ctx, &set->key_b, first->obj)) != 0) return err;
    if ((err = pool_alloc_copy(ctx, &set->unk_08, names->unk_08, lib_strlen(names->unk_08) + 1)) != 0) return err;
    set->type2 = second->type;
    set->cipher_a = (s32)second->obj;
    if ((err = second->obj->vt->unk_00(second->obj, ctx, names->unk_0C)) != 0) return err;
    if ((err = entry_list_find(ctx, &set->cipher_b, second->obj)) != 0) return err;
    if ((err = pool_alloc_copy(ctx, &set->unk_10, names->unk_10, lib_strlen(names->unk_10) + 1)) != 0) return err;
    ctx->flags |= 8;
    return entry_list_append(ctx, entry_key, set);
}
/* localdecomp:end func_L39_004F48B8 */

/* localdecomp:start func_L39_004F4AE8 */
extern s32 cipher_session_new(s32, void *, s32, s32, s32, s32, s32, s32);

/*
 * Looks up the algorithm set registered under key a0 in context a1 and passes its fields to
 * `cipher_session_new` with the context's field. Returns that call's result, or 0 if the lookup
 * fails.
 */
s32 crypto_algorithm_set_apply(void *key, void *ctx) {
    CryptoAlgorithmSet *p;
    if (entry_list_find(ctx, (s32 *)&p, key) != 0) {
        return 0;
    }
    return cipher_session_new(0, (u8 *)ctx + 0x14, p->key_a, p->key_b, p->cipher_a, p->cipher_b, p->type, p->type2);
}
/* localdecomp:end func_L39_004F4AE8 */

LINKER_REMNANT("asm/levels", func_L39_004F4B50);

LINKER_REMNANT("asm/levels", func_L39_004F4B58);

LINKER_REMNANT("asm/levels", func_L39_004F4B60);

/* localdecomp:start func_L39_004F4B68 */
extern void mem_copy_checked(void *, void *, s32);

/*
 * Creates a 4-byte parameter: copies four bytes from src into a new pool buffer and registers it
 * in the context under key. Parameters: key, ctx (pool context), src. Returns 0 or an error code
 * from the allocator or the entry list.
 */
s32 param_u32_create(void *key, void *ctx, void *src) {
    void *buf;
    s32 err = pool_alloc(ctx, &buf, 4);
    if (err == 0) {
        mem_copy_checked(buf, src, 4);
        err = entry_list_append(ctx, key, buf);
    }
    return err;
}
/* localdecomp:end func_L39_004F4B68 */

LINKER_REMNANT("asm/levels", func_L39_004F4BD8);

LINKER_REMNANT("asm/levels", func_L39_004F4BE0);

/* localdecomp:start func_L39_004F4BE8 */

/*
 * Creates a byte-string parameter: src is a pointer and length pair. The bytes are copied into a
 * pool buffer and the length is stored in the second word of the new 8-byte record, which is
 * registered under key. Parameters: key, ctx (pool context), src (pointer, length). Returns 0 or
 * an error code.
 */
s32 param_bytes_create(void *key, void *ctx, s32 *src) {
    s32 *buf;
    s32 err = pool_alloc(ctx, &buf, 8);
    if (err != 0) {
        return err;
    }
    err = pool_alloc_copy(ctx, buf, src[0], src[1]);
    if (err != 0) {
        return err;
    }
    buf[1] = src[1];
    return entry_list_append(ctx, key, buf);
}
/* localdecomp:end func_L39_004F4BE8 */

LINKER_REMNANT("asm/levels", func_L39_004F4C68);
