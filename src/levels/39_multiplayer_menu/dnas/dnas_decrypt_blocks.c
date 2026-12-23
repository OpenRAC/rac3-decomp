#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/dnas/dnas_decrypt_blocks.h"

/* localdecomp:start func_L39_004D1B30 */
extern s32 alg_decrypt_update_checked(void *, void *, s32 *, s32, void *, s32, s32, s32);

/* dnas_decrypt_blocks: Decrypt blocks of eight bytes from input to output in context. Return
 * zero or an error on failure or short output. */
s32 dnas_decrypt_blocks(void *context, void *input, void *output, s32 blocks) {
    s32 length;
    s32 status;

    while ((status = alg_decrypt_update_checked(context, output, &length, blocks * 8, input, blocks * 8, 0, 0)) == 0) {
        if (length != blocks * 8)
            status = -2;
        break;
    }
    return status;
}
/* localdecomp:end func_L39_004D1B30 */

LINKER_REMNANT("asm/levels", func_L39_004D1B90);

/* localdecomp:start func_L39_004D1B98 */
extern s32 dnas_decrypt_blocks_004D1B98(s32, s32, s32, s32);

/* dnas_triple_decrypt_blocks: Pass blocks from input through the decryption context into output.
 * Return the transfer status. */
s32 dnas_triple_decrypt_blocks(s32 context, s32 input, s32 output, s32 blocks) {
    return dnas_decrypt_blocks_004D1B98(context, input, output, blocks);
}
/* localdecomp:end func_L39_004D1B98 */

LINKER_REMNANT("asm/levels", func_L39_004D1BB0);
