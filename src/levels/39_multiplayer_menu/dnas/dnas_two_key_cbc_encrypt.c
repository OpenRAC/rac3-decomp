#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D1EF8 */
s32 dnas_triple_cbc_encrypt(s32, s32, s32, s32, s32, s32, s32);
/* dnas_two_key_cbc_encrypt: Encrypt blocks from input to output with iv, reusing the first key
 * part as the third. Return zero or -1. */
s32 dnas_two_key_cbc_encrypt(s32 input, s32 first, s32 second, s32 output, s32 iv, s32 blocks) {
    return dnas_triple_cbc_encrypt(input, first, second, first, output, iv, blocks);
}
/* localdecomp:end func_L39_004D1EF8 */

LINKER_REMNANT("asm/levels", func_L39_004D1F28);

/* localdecomp:start func_L39_004D1F30 */
extern s32 dnas_init_des_cbc_decrypt(void *, void *, s32 *);
extern s32 dnas_decrypt_blocks(s32, void *, void *, void *);
extern s32 dnas_finish_decrypt(s32);

/* dnas_des_cbc_decrypt: Decrypt blocks from input to output using key and iv. Return zero or -1. */
s32 dnas_des_cbc_decrypt(void *input, void *key, void *output, void *iv, void *blocks)
{
    s32 context;

    if (dnas_init_des_cbc_decrypt(key, iv, &context) != 0 || dnas_decrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(context) != 0 ? -1 : 0;
}
/* localdecomp:end func_L39_004D1F30 */

/* localdecomp:start func_L39_004D1FB8 */
extern s32 dnas_init_triple_cbc_decrypt(s32, s32, s32, s32, s32 *);
extern s32 dnas_triple_decrypt_blocks(s32, s32, s32, s32);
extern s32 dnas_finish_triple_decrypt(s32);

/* dnas_triple_cbc_decrypt: Decrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 dnas_triple_cbc_decrypt(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_triple_cbc_decrypt(first, second, third, iv, &context) != 0 || dnas_triple_decrypt_blocks(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_triple_decrypt(context) != 0 ? -1 : 0;
}
/* localdecomp:end func_L39_004D1FB8 */

LINKER_REMNANT("asm/levels", func_L39_004D2048);
