#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const s32 D_001C1D30[];
extern void func_0018C108(BitStream *, u8 *, s32);
extern void func_0018DBF0(VoiceSynth *, s32 *, f32 *, f32 *);
extern void func_0018BC50(f32, f32 *, f32 *, f32, s16, s16, s32, s32);
extern void func_0018CBD8(VoiceSynth *, f32 *, s16 *, s32 *, f32 *, s32 *);
extern void *func_00184FF8(void *, const void *, s32);

/* Each voice supplies a spacing and count pair followed by three reserved slots. */
/* localdecomp:start func_0018D3B0 */
void func_0018D3B0(DecoderHandle *first, DecoderHandle *second, DecoderHandle *third,
                   f32 *stepA, s32 *countA, s32 a0, s32 a1, s32 a2,
                   f32 *stepB, s32 *countB, s32 b0, s32 b1, s32 b2,
                   f32 *stepC, s32 *countC, s32 c0, s32 c1, s32 c2)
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
    s32 i;
    s32 j;
    VoiceSynth *a;
    VoiceSynth *b;
    VoiceSynth *c;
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

    a = first->state;
    b = second->state;
    c = third->state;
    workA = a->work;
    workB = b->work;
    workC = c->work;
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

    for (i = 0; i < 17; i++) {
        func_0018C108(&streamA, &valueA, D_001C1D30[i]);
        codesA[i] = valueA;
        func_0018C108(&streamB, &valueB, D_001C1D30[i]);
        codesB[i] = valueB;
        func_0018C108(&streamC, &valueC, D_001C1D30[i]);
        codesC[i] = valueC;
    }
    func_0018DBF0(a, codesA, workA, frameA);
    func_0018DBF0(b, codesB, workB, frameB);
    func_0018DBF0(c, codesC, workC, frameC);

    for (j = 0; j < 80; j++) {
        pcmA[j] = (s16)(workA[j] + 0.5f);
    }
    if (a->first == 1) {
        func_0018BC50(frameA[4], frameA + 5, a->work, a->stretch, a->offset, a->start, 0, 0);
    }
    if (b->first == 1) {
        func_0018BC50(frameB[4], frameB + 5, b->work, b->stretch, b->offset, b->start, 0, 0);
    }
    if (c->first == 1) {
        func_0018BC50(frameC[4], frameC + 5, c->work, c->stretch, c->offset, c->start, 0, 0);
    }
    func_0018CBD8(a, frameA, pcmA, &position, stepA, countA);
    func_0018CBD8(b, frameB, pcmB, &position, stepB, countB);
    func_0018CBD8(c, frameC, pcmC, &position, stepC, countC);
    *sizeA = 80;
    *sizeB = 80;
    *sizeC = 80;

    /* The first pass reuses the same packet on the next half frame. */
    if (!a->first) {
        a->first = 1;
        func_00184FF8(&a->lastPeriod, frameA + 2, 2 * sizeof(f32));
    } else {
        a->first = 0;
        *readA = savedA;
        *bitA = shiftA;
    }
    if (!b->first) {
        b->first = 1;
        func_00184FF8(&b->lastPeriod, frameB + 2, 2 * sizeof(f32));
    } else {
        b->first = 0;
        *readB = savedB;
        *bitB = shiftB;
    }
    if (!c->first) {
        c->first = 1;
        func_00184FF8(&c->lastPeriod, frameC + 2, 2 * sizeof(f32));
    } else {
        c->first = 0;
        *readC = savedC;
        *bitC = shiftC;
    }

    levelA = workA + 514;
    phaseA = workA + 579;
    func_00184FF8(a->previousLevel, levelA, 65 * sizeof(f32));
    func_00184FF8(a->previousPhase, phaseA, 65 * sizeof(f32));
    levelB = workB + 514;
    phaseB = workB + 579;
    func_00184FF8(b->previousLevel, levelB, 65 * sizeof(f32));
    func_00184FF8(b->previousPhase, phaseB, 65 * sizeof(f32));
    levelC = workC + 514;
    phaseC = workC + 579;
    func_00184FF8(c->previousLevel, levelC, 65 * sizeof(f32));
    func_00184FF8(c->previousPhase, phaseC, 65 * sizeof(f32));
}
/* localdecomp:end func_0018D3B0 */
