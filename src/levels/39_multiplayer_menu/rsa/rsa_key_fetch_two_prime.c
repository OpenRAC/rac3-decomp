#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00515A70 */
/* best: 82 diff (mostly shifted by 1). Retail keeps the call result live in $v0 along the fall-through (bnez, lw $a0 for the src reload, no move $v0,$zero); this C lets gcc know res==0 after the test, so it uses $v0 as a temp and adds move $v0,$zero. Tried: early returns, nested ifs, single-exit res=0x20F, return 0. */
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18; s32 *f1C; s32 *f20; s32 *f24; } RsaPrivateKeyFields;
extern u8 rsa_private_key_id[];
extern s32 alg_fetch_or_make_entry(s32, RsaPrivateKeyFields **, u8 *);
extern s32 pool_alloc(s32, s32 **, s32);

/* rsa_key_fetch_two_prime: Fetches the RSA private key stored in a pool entry and flattens a two prime key into an array of 16 words (n, e, d, then p, q, the exponents and the coefficient). A key with another prime count gives 0x20F.
 * Parameters: arg0 receives the array, arg1 the pool entry. Returns 0 or an error. */
s32 rsa_key_fetch_two_prime(s32 **out_words, s32 pool) {
    RsaPrivateKeyFields *src;
    s32 res;
    s32 *dst;

    res = alg_fetch_or_make_entry(pool, &src, rsa_private_key_id);
    if (res != 0) {
        return res;
    }
    if (src->f18 != 2) {
        return 0x20F;
    }
    res = pool_alloc(pool, out_words, 0x40);
    if (res != 0) {
        return res;
    }
    dst = *out_words;
    dst[0] = src->f0;
    dst[1] = src->f4;
    dst[2] = src->f8;
    dst[3] = src->fC;
    dst[4] = src->f10;
    dst[5] = src->f14;
    dst[6] = src->f1C[0];
    dst[7] = src->f1C[1];
    dst[8] = src->f1C[2];
    dst[9] = src->f1C[3];
    dst[10] = src->f20[0];
    dst[11] = src->f20[1];
    dst[12] = src->f20[2];
    dst[13] = src->f20[3];
    dst[14] = src->f24[0];
    dst[15] = src->f24[1];
    return res;
}
/* localdecomp:end func_L39_00515A70 */
