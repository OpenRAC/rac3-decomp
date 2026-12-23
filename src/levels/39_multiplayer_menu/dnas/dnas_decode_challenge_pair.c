#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D2710 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_des_decrypt(s32, s32, s32, s32);

/* dnas_decode_challenge_pair: Decode two blocks from input into output using key. Return 1 or
 * -1. */
s32 dnas_decode_challenge_pair(s32 key, s32 input, s32 output) {
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004D2710, 0, func_L39_004F7890);
    if (dnas_des_decrypt(input, key, output, 2) >= 0) {
        ret = 1;
    }
    DNAS_END(func_L39_004D2710, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D2710 */

/* localdecomp:start func_L39_004D2828 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern void dnas_digest_regions(s32, s32, u8, u32, u32, u8 *);
extern s32 dnas_decode_challenge_pair(s32, s32, s32);
extern s32 dnas_random(void);

/* copy_004D2828: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D2828(void *dst, void *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        ((u8 *)dst)[i] = ((u8 *)src)[i];
    }
}

/* randfill_004D2828: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004D2828(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_challenge_data: Process the challenge fields against input and fill the reply bytes
 * at output. Return 1 or -1. */
s32 dnas_read_challenge_data(s32 input_size, s32 input, u8 *challenge, s32 output) {
    u8 digest[16];
    u8 key[16];
    u32 lengths;
    u32 offsets;
    s32 ret;

    DNAS_BEGIN(func_L39_004D2828, 0, func_L39_004F7890);
    copy_004D2828(&lengths, challenge, 4);
    copy_004D2828(&offsets, challenge + 4, 4);
    dnas_digest_regions(input_size, input, challenge[0x18], lengths, offsets, digest);
    copy_004D2828(key, challenge + 8, 16);
    ret = -1;
    if (dnas_decode_challenge_pair((s32)digest, (s32)key, output) >= 0) {
        ret = 1;
    }
    lengths = 0;
    offsets = 0;
    randfill_004D2828(digest, 8);
    randfill_004D2828(key, 16);
    DNAS_END(func_L39_004D2828, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D2828 */
