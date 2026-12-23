#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00506850 */
/* cipher_session_block_size: Stores the block size of the session (the word at +0x74) in *arg1 and returns 0.
 * Parameters: arg0 the session, arg1 the output. */
s32 cipher_session_block_size(void *session, s32 *out) {
    *out = *(s32 *)((u8 *)session + 0x74);
    return 0;
}
/* localdecomp:end func_L39_00506850 */
