#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const s32 voice_decode_widths[];
extern void voice_read_bits(BitStream *, u8 *, s32);
extern void voice_decode_parameters(VoiceSynth *, s32 *, f32 *, f32 *);
extern void voice_rebuild_spectrum(f32, f32 *, f32 *, f32, s16, s16, s32, s32);
extern void voice_advance_synth(VoiceSynth *, f32 *, s16 *, s32 *, f32 *, s32 *);
extern void *func_00184FF8(void *, const void *, s32);

/* Each voice supplies a spacing and count pair followed by three reserved slots. */
/* localdecomp:start voice_decode_three_frames */
/* voice_decode_three_frames: Unpack 17 codes for each of three decoders. Prepare 80 samples and
 * report the step and count for each harmonic set. Alternate between reusing and consuming the
 * packet. unusedA0, unusedA1, unusedA2, unusedB0, unusedB1, unusedB2, unusedC0, unusedC1 and
 * unusedC2 are unused. */
void voice_decode_three_frames(DecoderHandle *first, DecoderHandle *second, DecoderHandle *third,
                   f32 *stepA, s32 *countA, s32 unusedA0, s32 unusedA1, s32 unusedA2,
                   f32 *stepB, s32 *countB, s32 unusedB0, s32 unusedB1, s32 unusedB2,
                   f32 *stepC, s32 *countC, s32 unusedC0, s32 unusedC1, s32 unusedC2)
{
    f32 frameA[17];
    f32 frameB[17];
    f32 frameC[17];
    s32 codesA[17];
    s32 codesB[17];
    s32 codesC[17];
    BitStream streamA;
    BitStream streamB;
    BitStream streamC;
    u8 valueA;
    u8 valueB;
    u8 valueC;
    s32 position;
    s32 codeIndex;
    s32 sampleIndex;
    VoiceSynth *synthA;
    VoiceSynth *synthB;
    VoiceSynth *synthC;
    VoiceBuffer *bufA;
    VoiceBuffer *bufB;
    VoiceBuffer *bufC;
    s16 *pcmA;
    u16 *sizeA;
    u16 *readA;
    u8 *bitA;
    s16 *pcmB;
    u16 *sizeB;
    u16 *readB;
    u8 *bitB;
    s16 *pcmC;
    u16 *sizeC;
    u16 *readC;
    u8 *bitC;
    u16 capacityA;
    u16 capacityB;
    u16 capacityC;
    u8 *dataA;
    u8 *dataB;
    u8 *dataC;
    f32 *levelA;
    f32 *phaseA;
    f32 *levelB;
    f32 *phaseB;
    f32 *levelC;
    f32 *phaseC;
    f32 *workA;
    f32 *workB;
    f32 *workC;
    s32 savedA;
    s32 savedB;
    s32 savedC;
    s32 shiftA;
    s32 shiftB;
    s32 shiftC;

    synthA = first->state;
    synthB = second->state;
    synthC = third->state;
    workA = synthA->work;
    workB = synthB->work;
    workC = synthC->work;
    bufA = first->buffer;
    bufB = second->buffer;
    bufC = third->buffer;
    pcmA = bufA->samples;
    sizeA = &bufA->sampleCount;
    readA = &bufA->used;
    bitA = &bufA->field10;
    pcmB = bufB->samples;
    sizeB = &bufB->sampleCount;
    readB = &bufB->used;
    bitB = &bufB->field10;
    pcmC = bufC->samples;
    sizeC = &bufC->sampleCount;
    readC = &bufC->used;
    bitC = &bufC->field10;
    dataA = bufA->packet;
    dataB = bufB->packet;
    dataC = bufC->packet;
    capacityA = bufA->capacity;
    capacityB = bufB->capacity;
    capacityC = bufC->capacity;
    position = 0;
    /* Save the bit positions so each encoded frame can supply two half frames. */
    savedA = *readA;
    savedB = *readB;
    savedC = *readC;
    shiftA = *bitA;
    shiftB = *bitB;
    shiftC = *bitC;

    streamA.size = capacityA;
    streamA.bytes = dataA;
    streamA.read = readA;
    streamA.readBit = bitA;
    streamB.size = capacityB;
    streamB.bytes = dataB;
    streamB.read = readB;
    streamB.readBit = bitB;
    streamC.size = capacityC;
    streamC.bytes = dataC;
    streamC.read = readC;
    streamC.readBit = bitC;

    for (codeIndex = 0; codeIndex < 17; codeIndex++) {
        voice_read_bits(&streamA, &valueA, voice_decode_widths[codeIndex]);
        codesA[codeIndex] = valueA;
        voice_read_bits(&streamB, &valueB, voice_decode_widths[codeIndex]);
        codesB[codeIndex] = valueB;
        voice_read_bits(&streamC, &valueC, voice_decode_widths[codeIndex]);
        codesC[codeIndex] = valueC;
    }
    voice_decode_parameters(synthA, codesA, workA, frameA);
    voice_decode_parameters(synthB, codesB, workB, frameB);
    voice_decode_parameters(synthC, codesC, workC, frameC);

    for (sampleIndex = 0; sampleIndex < 80; sampleIndex++) {
        pcmA[sampleIndex] = (s16)(workA[sampleIndex] + 0.5f);
    }
    if (synthA->first == 1) {
        voice_rebuild_spectrum(frameA[4], frameA + 5, synthA->work, synthA->stretch, synthA->offset, synthA->start, 0, 0);
    }
    if (synthB->first == 1) {
        voice_rebuild_spectrum(frameB[4], frameB + 5, synthB->work, synthB->stretch, synthB->offset, synthB->start, 0, 0);
    }
    if (synthC->first == 1) {
        voice_rebuild_spectrum(frameC[4], frameC + 5, synthC->work, synthC->stretch, synthC->offset, synthC->start, 0, 0);
    }
    voice_advance_synth(synthA, frameA, pcmA, &position, stepA, countA);
    voice_advance_synth(synthB, frameB, pcmB, &position, stepB, countB);
    voice_advance_synth(synthC, frameC, pcmC, &position, stepC, countC);
    *sizeA = 80;
    *sizeB = 80;
    *sizeC = 80;

    /* The first pass reuses the same packet on the next half frame. */
    if (!synthA->first) {
        synthA->first = 1;
        func_00184FF8(&synthA->lastPeriod, frameA + 2, 2 * sizeof(f32));
    } else {
        synthA->first = 0;
        *readA = savedA;
        *bitA = shiftA;
    }
    if (!synthB->first) {
        synthB->first = 1;
        func_00184FF8(&synthB->lastPeriod, frameB + 2, 2 * sizeof(f32));
    } else {
        synthB->first = 0;
        *readB = savedB;
        *bitB = shiftB;
    }
    if (!synthC->first) {
        synthC->first = 1;
        func_00184FF8(&synthC->lastPeriod, frameC + 2, 2 * sizeof(f32));
    } else {
        synthC->first = 0;
        *readC = savedC;
        *bitC = shiftC;
    }

    levelA = workA + 514;
    phaseA = workA + 579;
    func_00184FF8(synthA->previousLevel, levelA, 65 * sizeof(f32));
    func_00184FF8(synthA->previousPhase, phaseA, 65 * sizeof(f32));
    levelB = workB + 514;
    phaseB = workB + 579;
    func_00184FF8(synthB->previousLevel, levelB, 65 * sizeof(f32));
    func_00184FF8(synthB->previousPhase, phaseB, 65 * sizeof(f32));
    levelC = workC + 514;
    phaseC = workC + 579;
    func_00184FF8(synthC->previousLevel, levelC, 65 * sizeof(f32));
    func_00184FF8(synthC->previousPhase, phaseC, 65 * sizeof(f32));
}
/* localdecomp:end voice_decode_three_frames */
