#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_0018DF60(DecoderHandle *, DecoderHandle *, DecoderHandle *, VoiceBuffer *, VoiceBuffer *, VoiceBuffer *, s32, s32, s32);

/* localdecomp:start func_0018DF38 */
s32 func_0018DF38(DecoderHandle *left, DecoderHandle *center, DecoderHandle *right,
                  VoiceBuffer *a, VoiceBuffer *b, VoiceBuffer *c) {
    return func_0018DF60(left, center, right, a, b, c, 0, 0, 0);
}
/* localdecomp:end func_0018DF38 */
