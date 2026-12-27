#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s32 unk_74;
} CipherSessionBlockSizeSession;


/* localdecomp:start func_L39_00506850 */
/*
 * Stores the block size of the session (the word) in *arg1 and returns 0. Parameters: arg0 the
 * session, arg1 the output.
 */
s32 cipher_session_block_size(CipherSessionBlockSizeSession *session, s32 *out) {
    *out = session->unk_74;
    return 0;
}
/* localdecomp:end func_L39_00506850 */
