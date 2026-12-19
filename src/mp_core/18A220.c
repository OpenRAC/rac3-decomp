#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern f32 func_0018A638(f32 *);
extern f32 func_00189FB0(f32);
extern void func_0018A7A0(VoiceGate *, f32);
extern void func_0018A838(s16, VoiceGate *, f32, f32);
extern void func_0018A8D8(VoiceGate *, f32);
extern s32 func_0018AB80(s16, u16, VoiceGate *, f32);
extern s32 func_0018AC40(VoiceGate *, s16, f32);
extern void func_0018A508(u8, VoiceHistogram *);
extern s16 func_0018A370(VoiceHistogram *, s16);
extern void func_0018A640(VoiceHistogram *);

/* localdecomp:start func_0018A220 */
s32 func_0018A220(VoiceActivity *activity, f32 energy, f32 confidence)
{
    f32 mean;
    f32 level;
    u8 bin;
    s16 enabled;

    activity->energy = energy;
    activity->confidence = confidence;
    mean = func_0018A638((f32 *)activity->histogram);
    enabled = activity->target >= 0;
    if (!activity->sensitivity) {
        activity->sensitivity = 1;
    }
    if (!activity->hold) {
        activity->hold = 90;
    }

    level = func_00189FB0(energy);
    bin = (u8)(level + 0.5f);
    func_0018A7A0(activity->gate, energy);
    func_0018A838(activity->sensitivity, activity->gate, level, mean);
    func_0018A8D8(activity->gate, energy);
    activity->active = func_0018AB80(activity->sensitivity, activity->hold, activity->gate, level);

    if (func_0018AC40(activity->gate, enabled, confidence)) {
        func_0018A508(bin, activity->histogram);
        if (activity->adjust) {
            activity->gain = func_0018A370(activity->histogram, activity->target);
        }
    } else {
        func_0018A640(activity->histogram);
    }
    return 0;
}
/* localdecomp:end func_0018A220 */

extern f32 func_00136D28(f32, f32);

/* localdecomp:start func_0018A370 */
s16 func_0018A370(VoiceHistogram *hist, s16 target)
{
    s32 positive = target > 0;
    s32 desired = positive ? target : 176;
    f32 delta = desired - hist->mean;
    f32 gain;
    f32 adjustment;

    if (delta <= 16.0f && delta >= -16.0f) {
        adjustment = 0.0f;
    } else if (delta < -16.0f) {
        adjustment = delta + 16.0f;
    } else {
        adjustment = delta - 16.0f;
    }
    if (adjustment == 0.0f) {
        return 0;
    }
    if (adjustment < 0.0f) {
        gain = -func_00136D28(10.0f, -adjustment * 0.01764706f);
        if (gain < -1.0592537f) {
            gain = -1.0592537f;
        }
        return (s16)((gain + 1.0f) * 4000.0f);
    } else {
        gain = func_00136D28(10.0f, adjustment * 0.01764706f);
        if (gain > 1.0592537f) {
            gain = 1.0592537f;
        }
        return (s16)((gain - 1.0f) * 4000.0f);
    }
}
/* localdecomp:end func_0018A370 */

/* localdecomp:start func_0018A508 */
void func_0018A508(u8 level, VoiceHistogram *hist)
{
    s32 bin = level >> 3;
    f32 total;
    s32 i;

    total = hist->bins[bin] = (hist->bins[bin] - 1.0f) * 0.96875f + 1.0f;
    for (i = 0; i < bin; i++) {
        hist->bins[i] *= 0.96875f;
        total += hist->bins[i];
    }
    for (i = bin + 1; i < 33; i++) {
        hist->bins[i] *= 0.96875f;
        total += hist->bins[i];
    }
    hist->mean = 0.0f;
    for (i = 0; i < 33; i++) {
        hist->mean += i * hist->bins[i] / total;
    }
    hist->age = 0;
    hist->mean *= 8.0f;
}
/* localdecomp:end func_0018A508 */
