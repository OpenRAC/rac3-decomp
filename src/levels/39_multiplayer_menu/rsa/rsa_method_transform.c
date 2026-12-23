#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E36B0 */
extern s32 rsa_method_private_encrypt(void *, s32, u8 *, u32 *, u32, s32, s32, s32);
extern s32 rsa_method_private_decrypt(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 rsa_method_public_encrypt(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 rsa_method_compare_signature(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 rsa_method_public_decrypt(void *, s32, s32, u32 *, u32, s32, u32, s32);

/* rsa_method_transform: Dispatch mode to the RSA method for length bytes of input with options
 * and output arguments out, out_len and capacity. Return method status or 2 for an unknown mode. */
s32 rsa_method_transform(void *ctx, s32 mode, s32 out, u32 *out_len, u32 capacity, s32 input, u32 length, s32 options) {
    switch (mode) {
    case 1:
    case 10:
        return rsa_method_private_encrypt(ctx, mode, (u8 *)out, out_len, capacity, input, length, options);
    case 4:
        return rsa_method_public_decrypt(ctx, mode, out, out_len, capacity, input, length, options);
    case 2:
        return rsa_method_private_decrypt(ctx, mode, out, out_len, capacity, input, length, options);
    case 3:
        return rsa_method_public_encrypt(ctx, mode, out, out_len, capacity, input, length, options);
    case 9:
        return rsa_method_compare_signature(ctx, mode, out, out_len, capacity, input, length, options);
    }
    return 2;
}
/* localdecomp:end func_L39_004E36B0 */
