/* Near miss of func_0018D8E0 (src/mp_core/18D8E0.c), flags -O2 -G8 -fopt-stack
   -mno-check-zero-division (the file's line): 111 diff (tools/check.py --target mp_core);
   102 with -O2 -G64 -mno-check-zero-division @ps2as, the neighbouring ranges' line (the line
   is unchanged as it does not match).
   What differs: this C hoists the loop's 100.0f constant into $f21, which pushes 80.0f to
   $f22 and shifts the rest; the original rebuilds 100.0f in the loop (lui/mtc1 to $f0). The
   pointers advanced by 0x42C, the `offset` base, the `position = 80.0f` and `first = 1`
   locals and the ternary select give the original's frame and loop shape. The loop
   optimizer's threshold (loop.c, `threshold -= 3` per move) moves everything in its second
   pass; the original needs at least one more RTL insn there. Tried without success: a local
   base pointer, offset in the for header, the call result in a local, a goto on failure, a
   u8 base.
   It allocates the three voice synths and their shared work area: per synth a 0x10B0 slice
   of work and of the scratchpad, the five 0x42C-float tables, a phase table
   (func_0018D068) and its defaults. */
#include "structs/mp_voice_encoder.h"

extern void *(*D_00240780)(s32, s32);
extern void *func_0011C400(s32, s32);
extern void *func_00184F30(void *, s32, s32);
extern s32 func_0018D068(SynthPhase **);

s32 func_0018D8E0(VoiceSynth **outA, VoiceSynth **outB, VoiceSynth **outC)
{
    VoiceSynth *a;
    VoiceSynth *b;
    VoiceSynth *c;
    VoiceSynth *synth;
    u8 *work;
    s32 i;
    f32 position;
    s32 first;
    f32 *window;
    f32 *previousLevel;
    f32 *previousPhase;
    f32 *phases;
    f32 *levels;
    s32 offset;

    if (!outA || !outB || !outC) {
        return 1;
    }
    *outA = 0;
    *outB = 0;
    *outC = 0;
    a = D_00240780(1, sizeof(*a));
    if (!a) {
        return 1;
    }
    *outA = a;
    b = D_00240780(1, sizeof(*b));
    if (!b) {
        return 1;
    }
    *outB = b;
    c = D_00240780(1, sizeof(*c));
    if (!c) {
        return 1;
    }
    *outC = c;
    work = func_0011C400(16, 0x3210);
    if (!work) {
        return 1;
    }
    window = (f32 *)0x70000A10;
    previousLevel = (f32 *)0x70000B50;
    previousPhase = (f32 *)0x70000C60;
    phases = (f32 *)0x70000D70;
    levels = (f32 *)0x70000F10;
    offset = 0;
    position = 80.0f;
    first = 1;
    for (i = 0; i < 3; i++) {
        synth = i == 0 ? a : i == 1 ? b : i == 2 ? c : 0;
        synth->allocation = work + i * 0x10B0;
        synth->window = window + i * 0x42C;
        synth->previousLevel = previousLevel + i * 0x42C;
        synth->previousPhase = previousPhase + i * 0x42C;
        synth->phases = phases + i * 0x42C;
        synth->levels = levels + i * 0x42C;
        synth->work = (f32 *)(0x70000000 + offset);
        synth->base = synth->work;
        if (func_0018D068(&synth->phase)) {
            return 1;
        }
        synth->voice = i;
        synth->gain = 1.0f;
        synth->lastPeriod = 100.0f;
        synth->pitchScale = 1.0f;
        synth->pitchBias = 0.0f;
        synth->stretch = 1.0f;
        synth->offset = 0;
        synth->start = 0;
        synth->rate = 1.0f;
        synth->voicing = 1.0f;
        synth->volume = 1.0f;
        synth->duration = 1.0f;
        synth->position = position;
        synth->counter = 0;
        synth->pad5E = 0;
        synth->limit = 100;
        synth->active = 1;
        synth->first = first;
        offset += 0x10B0;
    }
    func_00184F30(a->allocation, 0, 0x3210);
    return 0;
}
