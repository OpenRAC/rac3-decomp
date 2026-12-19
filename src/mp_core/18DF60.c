#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0018DF60(DecoderHandle *, DecoderHandle *, DecoderHandle *, VoiceBuffer *, VoiceBuffer *, VoiceBuffer *, s32, s32, s32);
/* --- end of declarations from other files --- */

extern s32 D_0024078C;
extern s32 func_00184978(void *);
extern s32 func_00184988(void *);
extern s32 func_001844F0(void);
extern void func_0018D3B0(DecoderHandle *, DecoderHandle *, DecoderHandle *,
                          f32 *, s32 *, s32, s32, s32, f32 *, s32 *, s32, s32, s32,
                          f32 *, s32 *, s32, s32, s32);
extern void func_0018C1E0(f32, s32, f32, s32, f32, s32, s32, s16 *,
                          VoiceSynth *, VoiceSynth *, VoiceSynth *);

/* 0018DF38 passes the three decoders first, then their buffers and three zero slots. */
/* localdecomp:start func_0018DF60 */
s32 func_0018DF60(DecoderHandle *leftDecoder, DecoderHandle *centerDecoder, DecoderHandle *rightDecoder,
                  VoiceBuffer *left, VoiceBuffer *center, VoiceBuffer *right,
                  s32 reservedA, s32 reservedB, s32 reservedC)
{
    f32 stepA;
    s32 countA;
    f32 stepB;
    s32 countB;
    f32 stepC;
    s32 countC;

    if (!leftDecoder || leftDecoder->magic != 0xFACE) {
        return 6100;
    }
    if (leftDecoder->type != 11) {
        return 6115;
    }
    if (!centerDecoder || centerDecoder->magic != 0xFACE) {
        return 6100;
    }
    if (centerDecoder->type != 11) {
        return 6115;
    }
    if (!rightDecoder || rightDecoder->magic != 0xFACE) {
        return 6100;
    }
    if (rightDecoder->type != 11) {
        return 6115;
    }

    if (!left) {
        return 6170;
    }
    if (!left->packet) {
        return 6130;
    }
    if (!left->samples) {
        return 6125;
    }
    if (left->used >= left->capacity) {
        return 6145;
    }
    if (left->field12 >= left->capacity) {
        return 6150;
    }
    if (left->field10 >= 8) {
        return 6135;
    }
    if (left->field14 >= 8) {
        return 6140;
    }

    if (!center) {
        return 6170;
    }
    if (!center->packet) {
        return 6130;
    }
    if (!center->samples) {
        return 6125;
    }
    if (center->used >= center->capacity) {
        return 6145;
    }
    if (center->field12 >= center->capacity) {
        return 6150;
    }
    if (center->field10 >= 8) {
        return 6135;
    }
    if (center->field14 >= 8) {
        return 6140;
    }

    if (!right) {
        return 6170;
    }
    if (!right->packet) {
        return 6130;
    }
    if (!right->samples) {
        return 6125;
    }
    if (right->used >= right->capacity) {
        return 6145;
    }
    if (right->field12 >= right->capacity) {
        return 6150;
    }
    if (right->field10 >= 8) {
        return 6135;
    }
    if (right->field14 >= 8) {
        return 6140;
    }

    leftDecoder->buffer = left;
    centerDecoder->buffer = center;
    rightDecoder->buffer = right;
    if (D_0024078C == 3) {
        func_00184978(rightDecoder);
        func_00184978(centerDecoder);
        func_00184978(leftDecoder);
    }

    func_001844F0();
    func_0018D3B0(leftDecoder, centerDecoder, rightDecoder,
                  &stepA, &countA, 0, 0, 0,
                  &stepB, &countB, 0, 0, 0,
                  &stepC, &countC, 0, 0, 0);
    func_0018C1E0(stepA, countA, stepB, countB, stepC, countC, 160, left->samples,
                  leftDecoder->state, centerDecoder->state, rightDecoder->state);
    if (D_0024078C == 3) {
        func_00184988(rightDecoder);
        func_00184988(centerDecoder);
        func_00184988(leftDecoder);
    }
    return 0;
}
/* localdecomp:end func_0018DF60 */
