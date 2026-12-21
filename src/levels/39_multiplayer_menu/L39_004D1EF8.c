#include "common.h"

/* localdecomp:start func_L39_004D1EF8 */
s32 func_L39_004D1DC8(s32, s32, s32, s32, s32, s32, s32);
/* dnas_two_key_cbc_encrypt: Encrypt blocks from input to output with iv, reusing the first key
 * part as the third. Return zero or -1. */
s32 func_L39_004D1EF8(s32 input, s32 first, s32 second, s32 output, s32 iv, s32 blocks) {
    return func_L39_004D1DC8(input, first, second, first, output, iv, blocks);
}
/* localdecomp:end func_L39_004D1EF8 */

LINKER_REMNANT("asm/levels", func_L39_004D1F28);

/* localdecomp:start func_L39_004D1F30 */
extern s32 func_L39_004D1720(void *, void *, s32 *);
extern s32 func_L39_004D1B30(s32, void *, void *, void *);
extern s32 func_L39_004D1BB8(s32);

/* dnas_des_cbc_decrypt: Decrypt blocks from input to output using key and iv. Return zero or -1. */
s32 func_L39_004D1F30(void *input, void *key, void *output, void *iv, void *blocks)
{
    s32 context;

    if (func_L39_004D1720(key, iv, &context) != 0 || func_L39_004D1B30(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D1BB8(context) != 0 ? -1 : 0;
}
/* localdecomp:end func_L39_004D1F30 */

/* localdecomp:start func_L39_004D1FB8 */
extern s32 func_L39_004D19A0(s32, s32, s32, s32, s32 *);
extern s32 func_L39_004D1B98(s32, s32, s32, s32);
extern s32 func_L39_004D1C00(s32);

/* dnas_triple_cbc_decrypt: Decrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 func_L39_004D1FB8(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_L39_004D19A0(first, second, third, iv, &context) != 0 || func_L39_004D1B98(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D1C00(context) != 0 ? -1 : 0;
}
/* localdecomp:end func_L39_004D1FB8 */

LINKER_REMNANT("asm/levels", func_L39_004D2048);
