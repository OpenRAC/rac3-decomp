#include "common.h"

/* localdecomp:start func_L39_004D1C00 */
/* dnas_finish_triple_decrypt: Finish the three-key decryption context and return its status. */
s32 func_L39_004D1C00(s32 context) {
    return func_L39_004D1BB8(context);
}
/* localdecomp:end func_L39_004D1C00 */

/* localdecomp:start func_L39_004D1C18 */
extern s32 func_L39_004D0EF8(s32, s32 *);
extern s32 func_L39_004D13F8(s32, s32, s32, s32);
/* dnas_des_encrypt: Encrypt blocks from input to output with key. Return zero or -1. */
s32 func_L39_004D1C18(s32 input, s32 key, s32 output, s32 blocks)
{
    s32 context;

    if (func_L39_004D0EF8(key, &context) != 0 || func_L39_004D13F8(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D1480(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1C18 */

/* localdecomp:start func_L39_004D1CA0 */
extern s32 func_L39_004D1630(s32, s32 *);
extern s32 func_L39_004D1B30(s32, s32, s32, s32);
/* dnas_des_decrypt: Decrypt blocks from input to output with key. Return zero or -1. */
s32 func_L39_004D1CA0(s32 input, s32 key, s32 output, s32 blocks)
{
    s32 context;

    if (func_L39_004D1630(key, &context) != 0 || func_L39_004D1B30(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D1BB8(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1CA0 */

/* localdecomp:start func_L39_004D1D28 */
/* log: 1) same shape as func_L39_004D1C18 in its file, five arguments */
extern s32 func_L39_004D0FE8(s32, s32, s32 *);

/* dnas_des_cbc_encrypt: Encrypt blocks from input to output using key and iv. Return zero or -1. */
s32 func_L39_004D1D28(s32 input, s32 key, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_L39_004D0FE8(key, iv, &context) != 0 || func_L39_004D13F8(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D1480(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1D28 */

LINKER_REMNANT("asm/levels", func_L39_004D1DB0);

/* localdecomp:start func_L39_004D1DC8 */
extern s32 func_L39_004D1268(s32, s32, s32, s32, s32 *);
extern s32 func_L39_004D1460(s32, s32, s32, s32);
extern s32 func_L39_004D14C8(s32);
/* dnas_triple_cbc_encrypt: Encrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 func_L39_004D1DC8(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_L39_004D1268(first, second, third, iv, &context) != 0 || func_L39_004D1460(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D14C8(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1DC8 */

/* localdecomp:start func_L39_004D1E58 */
extern s32 func_L39_004D19A0(s32, s32, s32, s32, s32 *);
extern s32 func_L39_004D1B98(s32, s32, s32, s32);
extern s32 func_L39_004D1C00(s32);
/* dnas_decrypt_module_blocks: Decrypt the module blocks from input to output with three key
 * parts and iv. Return zero or -1. */
s32 func_L39_004D1E58(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_L39_004D19A0(first, second, third, iv, &context) != 0 || func_L39_004D1B98(context, input, output, blocks) != 0) {
        return -1;
    }
    return func_L39_004D1C00(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1E58 */
