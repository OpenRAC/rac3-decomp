#include "common.h"

/* declared by functions of L39_004D14C8.c, which this file was cut from */
extern u8 D_L39_0046A090[];
extern s32 func_L39_004D0D68(void *, void *);

/* localdecomp:start func_L39_004D19A0 */
typedef struct {
    s32 w[3];
} AlgorithmName_004D19A0;
typedef struct {
    u8 first[8];
    u8 second[8];
    u8 third[8];
} TripleDesKey_004D19A0;
typedef struct {
    u8 bytes[8];
} MethodName_004D19A0;
typedef struct {
    s32 iv;
    s32 length;
} IvRecord_004D19A0;

extern AlgorithmName_004D19A0 D_L39_00476068 __attribute__((section(".data")));
extern MethodName_004D19A0 D_L39_00476078 __attribute__((section(".data")));
extern MethodName_004D19A0 D_L39_00476080 __attribute__((section(".data")));
extern u8 D_L39_0046A090[];
extern u8 D_L39_004F7050[];
extern s32 func_L39_004D0D68(void *, void *);
extern s32 func_L39_004D14E0(void *, void *, s32, s32, void *, void *, s32);

/* copy_004D19A0: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D19A0(u8 *d, u8 *s, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

/* dnas_init_triple_cbc_decrypt: Initialize three-key decryption with iv. Store the context in
 * output and return the status. */
s32 func_L39_004D19A0(u8 *first, u8 *second, u8 *third, s32 iv, s32 output) {
    AlgorithmName_004D19A0 algorithm;
    TripleDesKey_004D19A0 keys;
    IvRecord_004D19A0 params;
    MethodName_004D19A0 provider;
    MethodName_004D19A0 mode;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_L39_00476068;
    provider = D_L39_00476078;
    mode = D_L39_00476080;
    copy_004D19A0(keys.first, first, 8);
    copy_004D19A0(keys.second, second, 8);
    copy_004D19A0(keys.third, third, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = func_L39_004D0D68(D_L39_0046A090, &provider);
    mode_id = func_L39_004D0D68(D_L39_0046A090, &mode);
    ret = func_L39_004D14E0(&keys, &algorithm, provider_id, mode_id, &params, D_L39_004F7050, output);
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
