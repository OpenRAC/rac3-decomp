#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const CodecName D_00240B50;
extern f32 func_001369D0(f32);

/* localdecomp:start func_0018DE58 */
s32 func_0018DE58(CodecInfo *info)
{
    if (!info) {
        return 6170;
    }
    info->type = 4;
    info->name = D_00240B50;
    info->version = 100;
    info->flags = 3000;
    info->sampleRate = 8000;
    info->sampleBits = 16;
    info->samples = 160;
    info->bitRate = 3200;
    info->field50 = 64;
    info->field58 = 64;
    info->bits = 64;
    info->frames = (u16)func_001369D0(145.0f / 160.0f);
    info->padding = info->frames * 160 - 145;
    info->inputChannels = 1;
    info->outputChannels = 1;
    return 0;
}
/* localdecomp:end func_0018DE58 */
