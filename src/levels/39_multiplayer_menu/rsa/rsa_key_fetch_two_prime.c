#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00515A70 */
/*
 * Retail keeps the call result live in $v0 along the fall-through (bnez, lw $a0 for the src
 * reload, no move $v0,$zero); this C lets gcc know res==0 after the test, so it uses $v0 as a temp
 * and adds move $v0,$zero.
 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 *unk_1C;
    /* 0x20 */ s32 *unk_20;
    /* 0x24 */ s32 *unk_24;
} RsaPrivateKeyFields;
extern u8 rsa_private_key_id[];
extern s32 alg_fetch_or_make_entry(s32, RsaPrivateKeyFields **, u8 *);
extern s32 pool_alloc(s32, s32 **, s32);

/*
 * Fetches the RSA private key stored in a pool entry and flattens a two prime key into an array of
 * 16 words (n, e, d, then p, q, the exponents and the coefficient). A key with another prime count
 * gives 0x20F. Parameters: arg0 receives the array, arg1 the pool entry. Returns 0 or an error.
 */
s32 rsa_key_fetch_two_prime(s32 **out_words, s32 pool) {
    RsaPrivateKeyFields *src;
    s32 res;
    struct RsaKeyFetchRecord *dst;

    res = alg_fetch_or_make_entry(pool, &src, rsa_private_key_id);
    if (res != 0) {
        return res;
    }
    if (src->unk_18 != 2) {
        return 0x20F;
    }
    res = pool_alloc(pool, out_words, 0x40);
    if (res != 0) {
        return res;
    }
    dst = *out_words;
    dst->unk_00 = src->unk_00;
    dst->unk_04 = src->unk_04;
    dst->unk_08 = src->unk_08;
    dst->unk_0C = src->unk_0C;
    dst->unk_10 = src->unk_10;
    dst->unk_14 = src->unk_14;
    dst->unk_18 = src->unk_1C[0];
    dst->unk_1C = src->unk_1C[1];
    dst->unk_20 = src->unk_1C[2];
    dst->unk_24 = src->unk_1C[3];
    dst->unk_28 = src->unk_20[0];
    dst->unk_2C = src->unk_20[1];
    dst->unk_30 = src->unk_20[2];
    dst->unk_34 = src->unk_20[3];
    dst->unk_38 = src->unk_24[0];
    dst->unk_3C = src->unk_24[1];
    return res;
}
/* localdecomp:end func_L39_00515A70 */
