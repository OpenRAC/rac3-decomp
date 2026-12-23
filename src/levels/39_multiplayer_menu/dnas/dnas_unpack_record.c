#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D4478 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_des_decrypt(s32, s32, u8 *, s32);
extern s32 dnas_triple_cbc_decrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_random(void);

/* dnas_unpack_record: Unpack size bytes from input with the supplied key material. Copy the
 * payload into dst within capacity, set length and return zero or -1. */
s32 dnas_unpack_record(u8 *dst, u32 capacity, u32 *length, s32 input, u32 size, s32 wrapped_key, s32 key) {
    u8 key_material[32];
    u8 *payload;
    u8 *q;
    u32 i;
    s32 j;
    s32 ret = -1;

    i = 0;
    DNAS_BEGIN(func_L39_004D4478, 0, func_L39_004F7890);
    if (capacity >= size
        && dnas_des_decrypt(wrapped_key, key, key_material, 4) >= 0
        && dnas_triple_cbc_decrypt(input, (s32)key_material, (s32)(key_material + 8), (s32)(key_material + 16), (s32)dst, (s32)(key_material + 24), size >> 3) >= 0) {
        payload = dst + 0x20;
        if (dnas_triple_cbc_decrypt((s32)payload, (s32)dst, (s32)(dst + 8), (s32)(dst + 16), (s32)payload, (s32)(dst + 24), (size - 0x20) >> 3) >= 0) {
            dnas_read_be32((s32 *)length, payload);
            if (*length + 0x28 <= capacity) {
                for (i = 0; i < *length; i++) {
                    dst[i] = dst[i + 0x28];
                }
                ret = 0;
            }
        }
    }
    q = key_material;
    for (j = 0; j < 32; j++) {
        q[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L39_004D4478, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4478 */
