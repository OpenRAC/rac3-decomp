#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 attrs;
} RsaSetParamRsa;


/* localdecomp:start func_L39_004EA570 */
/* m2c3 */
s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32); /* extern */

/*
 * Copy length bytes of data into RSA parameter id, replacing any earlier entry. Return 1 on
 * success or zero on error.
 */
s32 rsa_set_param(RsaSetParamRsa *rsa, s32 id, s32 data, s32 length) {
    return crypto_attrs_set((rsa->attrs), 0x10, id, 0, data, length, 0x12) == 0;
}
/* localdecomp:end func_L39_004EA570 */
