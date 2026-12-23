#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D1C00 */
/* dnas_finish_triple_decrypt: Finish the three-key decryption context and return its status. */
s32 dnas_finish_triple_decrypt(s32 context) {
    return dnas_finish_decrypt(context);
}
/* localdecomp:end func_L39_004D1C00 */

/* localdecomp:start func_L39_004D1C18 */
extern s32 dnas_init_des_encrypt(s32, s32 *);
extern s32 dnas_encrypt_blocks(s32, s32, s32, s32);
/* dnas_des_encrypt: Encrypt blocks from input to output with key. Return zero or -1. */
s32 dnas_des_encrypt(s32 input, s32 key, s32 output, s32 blocks)
{
    s32 context;

    if (dnas_init_des_encrypt(key, &context) != 0 || dnas_encrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_encrypt(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1C18 */

/* localdecomp:start func_L39_004D1CA0 */
extern s32 dnas_init_des_decrypt(s32, s32 *);
extern s32 dnas_decrypt_blocks(s32, s32, s32, s32);
/* dnas_des_decrypt: Decrypt blocks from input to output with key. Return zero or -1. */
s32 dnas_des_decrypt(s32 input, s32 key, s32 output, s32 blocks)
{
    s32 context;

    if (dnas_init_des_decrypt(key, &context) != 0 || dnas_decrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1CA0 */

/* localdecomp:start func_L39_004D1D28 */
/* log: 1) same shape as `dnas_des_encrypt` in its file, five arguments */
extern s32 dnas_init_des_cbc_encrypt(s32, s32, s32 *);

/* dnas_des_cbc_encrypt: Encrypt blocks from input to output using key and iv. Return zero or -1. */
s32 dnas_des_cbc_encrypt(s32 input, s32 key, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_des_cbc_encrypt(key, iv, &context) != 0 || dnas_encrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_encrypt(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1D28 */

LINKER_REMNANT("asm/levels", func_L39_004D1DB0);

/* localdecomp:start func_L39_004D1DC8 */
extern s32 dnas_init_triple_cbc_encrypt(s32, s32, s32, s32, s32 *);
extern s32 dnas_triple_encrypt_blocks(s32, s32, s32, s32);
extern s32 dnas_finish_triple_encrypt(s32);
/* dnas_triple_cbc_encrypt: Encrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 dnas_triple_cbc_encrypt(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_triple_cbc_encrypt(first, second, third, iv, &context) != 0 || dnas_triple_encrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_triple_encrypt(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1DC8 */

/* localdecomp:start func_L39_004D1E58 */
extern s32 dnas_init_triple_cbc_decrypt(s32, s32, s32, s32, s32 *);
extern s32 dnas_triple_decrypt_blocks(s32, s32, s32, s32);
extern s32 dnas_finish_triple_decrypt(s32);
/* dnas_decrypt_module_blocks: Decrypt the module blocks from input to output with three key
 * parts and iv. Return zero or -1. */
s32 dnas_decrypt_module_blocks(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_triple_cbc_decrypt(first, second, third, iv, &context) != 0 || dnas_triple_decrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_triple_decrypt(context) ? -1 : 0;
}
/* localdecomp:end func_L39_004D1E58 */
