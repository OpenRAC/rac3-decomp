#include "common.h"

/* localdecomp:start func_L39_004E36B0 */
extern s32 func_L39_004E3748(void *, s32, u8 *, u32 *, u32, s32, s32, s32);
extern s32 func_L39_004E3B68(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 func_L39_004E3CB8(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 func_L39_004E3EB8(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 func_L39_004E3FC0(void *, s32, s32, u32 *, u32, s32, u32, s32);

/* rsa_method_transform: Dispatch mode to the RSA method for length bytes of input with options
 * and output arguments out, out_len and capacity. Return method status or 2 for an unknown mode. */
s32 func_L39_004E36B0(void *ctx, s32 mode, s32 out, u32 *out_len, u32 capacity, s32 input, u32 length, s32 options) {
    switch (mode) {
    case 1:
    case 10:
        return func_L39_004E3748(ctx, mode, (u8 *)out, out_len, capacity, input, length, options);
    case 4:
        return func_L39_004E3FC0(ctx, mode, out, out_len, capacity, input, length, options);
    case 2:
        return func_L39_004E3B68(ctx, mode, out, out_len, capacity, input, length, options);
    case 3:
        return func_L39_004E3CB8(ctx, mode, out, out_len, capacity, input, length, options);
    case 9:
        return func_L39_004E3EB8(ctx, mode, out, out_len, capacity, input, length, options);
    }
    return 2;
}
/* localdecomp:end func_L39_004E36B0 */
