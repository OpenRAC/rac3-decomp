#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"


/* declared by functions of L32_003BE008.c, which this file was cut from */
void flame_jet_warmup(void *);
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L32_003BED60 */
extern u8 sound_slots_base[];
extern f32 flame_jet_base_spin_a;
extern f32 flame_jet_base_spin_b;
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern s32 class_sound_play(s32, s32, s32, s32);

/* The warm-up state of the flame jet: spins the base sprites, keeps a sound looping and switches
   to burning when the timer runs out. */
void flame_jet_warmup(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    FlameJetWarmupFlameJetVars *pvars;
    struct SoundSlot *sound_slot;
    f32 angle_a;
    f32 angle_b;

    pvars = moby->pvar;
    angle_a = angle_add(pvars->unk_0C, flame_jet_base_spin_a);
    pvars->unk_0C = angle_a;
    angle_b = angle_add(pvars->unk_10, flame_jet_base_spin_b);
    pvars->unk_10 = angle_b;
    if (pvars->sound != -1) {
        sound_slot = sound_slots_base + pvars->sound * 0x80;
        if (sound_slot->owner == moby) {
            if (sound_slot->state != 0) {
                goto skip;
            }
        }
    }
    pvars->sound = class_sound_play(10, 4, (s32)moby, 0x19D1);
skip:
    if (timer_tick(pvars->unk_04) != 0) {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003BED60 */
