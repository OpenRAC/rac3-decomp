#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004D14C8.c, which this file was cut from */
extern u8 dnas_algorithm_mask[];
extern s32 dnas_mix_identifier(void *, void *);

/* localdecomp:start func_L39_004D19A0 */
typedef struct {
    s32 w[3];
} DnasTripleCbcAlgorithmId;
typedef struct {
    u8 first[8];
    u8 second[8];
    u8 third[8];
} DnasTripleDesKey;
typedef struct {
    u8 bytes[8];
} DnasTripleCbcNameBlock;
typedef struct {
    s32 iv;
    s32 length;
} DnasIvParams;

extern DnasTripleCbcAlgorithmId dnas_triple_cbc_decrypt_algorithm __attribute__((section(".data")));
extern DnasTripleCbcNameBlock dnas_triple_cbc_decrypt_provider __attribute__((section(".data")));
extern DnasTripleCbcNameBlock dnas_triple_cbc_decrypt_mode __attribute__((section(".data")));
extern u8 dnas_algorithm_mask[];
extern u8 D_L39_004F7050[];
extern s32 dnas_mix_identifier(void *, void *);
extern s32 dnas_init_decrypt(void *, void *, s32, s32, void *, void *, s32);

/* copy_004D19A0: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D19A0(u8 *d, u8 *s, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

/* dnas_init_triple_cbc_decrypt: Initialize three-key decryption with iv. Store the context in
 * output and return the status. */
s32 dnas_init_triple_cbc_decrypt(u8 *first, u8 *second, u8 *third, s32 iv, s32 output) {
    DnasTripleCbcAlgorithmId algorithm;
    DnasTripleDesKey keys;
    DnasIvParams params;
    DnasTripleCbcNameBlock provider;
    DnasTripleCbcNameBlock mode;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_triple_cbc_decrypt_algorithm;
    provider = dnas_triple_cbc_decrypt_provider;
    mode = dnas_triple_cbc_decrypt_mode;
    copy_004D19A0(keys.first, first, 8);
    copy_004D19A0(keys.second, second, 8);
    copy_004D19A0(keys.third, third, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = dnas_mix_identifier(dnas_algorithm_mask, &provider);
    mode_id = dnas_mix_identifier(dnas_algorithm_mask, &mode);
    ret = dnas_init_decrypt(&keys, &algorithm, provider_id, mode_id, &params, D_L39_004F7050, output);
    {
        u8 *p = (u8 *)&keys + sizeof(keys) - 1;
        s32 n = sizeof(keys);

        while (--n >= 0) {
            *p-- = 0;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004D19A0 */
