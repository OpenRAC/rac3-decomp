#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/sound.h"

/* declared by functions of L34_003515A0.c, which this file was cut from */
void moby_set_state(s32, s32, s32);
extern u8 sound_slots_base[];
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick(void *);
extern void sound_stop(s32);

/* localdecomp:start func_L34_00352718 */
typedef struct VidcomicFlameJetVarsLocal {
    s32 period;
    f32 on_start;
    f32 on_end;
    s32 frames_on;
    s32 strength_frames;
    s32 reach_frames;
    s32 sound;
    u8 pad1C[4];
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
} VidcomicFlameJetVars;

extern s32 vidcomic_frame_counter_l34;
extern void vidcomic_flame_jet_emit(void *, f32, f32);

/* Update of a flame jet on a timed cycle: between the two points of its period it is on (state
   2), ramping up; afterwards it dies down (state 1). Its sound loops while there is flame. */
void vidcomic_flame_jet_update(struct Moby *moby) {
    struct VidcomicFlameJetVars *pvars = moby->pvar;
    f32 phase = (f32)(vidcomic_frame_counter_l34 % pvars->period) / (f32)pvars->period;
    struct SoundSlot *sound;
    s32 frames_on;
    f32 strength;
    f32 reach;

    switch (moby->state) {
    case 0:
        pvars->unk_2C = 0;
        pvars->unk_20 = 0;
        pvars->unk_24 = 0;
        pvars->unk_28 = 0;
        pvars->sound = -1;
        moby_set_state((s32)moby, 1, -1);
        break;
    case 1:
        if (timer_tick(&pvars->strength_frames) == 0 || timer_tick(&pvars->reach_frames) == 0) {
            vidcomic_flame_jet_emit(moby, (f32)pvars->strength_frames * 0.125f, (f32)pvars->reach_frames / 18.0f);
            if (pvars->sound != -1) {
                sound = sound_slots_base + (pvars->sound << 7);
                if (sound->owner == moby && sound->state != 0) {
                    goto check1;
                }
            }
            pvars->sound = moby_play_sound(0, 4, moby);
        } else {
            if (pvars->sound != -1) {
                sound = sound_slots_base + (pvars->sound << 7);
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(pvars->sound);
                }
            }
            pvars->sound = -1;
        }
    check1:
        if (phase < pvars->on_end && pvars->on_start < phase) {
            pvars->frames_on = 0;
            pvars->strength_frames = 0;
            moby_set_state((s32)moby, 2, -1);
        }
        break;
    case 2:
        frames_on = ++pvars->frames_on;
        strength = 1.0f;
        reach = strength;
        if (frames_on < 17) {
            strength = (f32)frames_on / 17.0f;
        }
        if (frames_on < 46) {
            reach = (f32)frames_on / 46.0f;
        }
        vidcomic_flame_jet_emit(moby, strength, reach);
        if (pvars->sound != -1) {
            sound = sound_slots_base + (pvars->sound << 7);
            if (sound->owner == moby && sound->state != 0) {
                goto check2;
            }
        }
        pvars->sound = moby_play_sound(0, 4, moby);
    check2:
        if (pvars->on_end < phase || phase < pvars->on_start) {
            pvars->strength_frames = 8;
            pvars->reach_frames = 18;
            moby_set_state((s32)moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_00352718 */
