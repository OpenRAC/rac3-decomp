#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

typedef struct FlameJetVars {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetVars;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    FlameJetVars *f68;
} S_003BED60_arg;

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
    S_003BED60_arg *moby = moby_ptr;
    FlameJetVars *pvars;
    u8 *sound_slot;
    f32 angle_a;
    f32 angle_b;

    pvars = moby->f68;
    angle_a = angle_add(pvars->f0C, flame_jet_base_spin_a);
    pvars->f0C = angle_a;
    angle_b = angle_add(pvars->f10, flame_jet_base_spin_b);
    pvars->f10 = angle_b;
    if (pvars->f3C != -1) {
        sound_slot = sound_slots_base + pvars->f3C * 0x80;
        if (*(void **)(sound_slot + 0xDC) == moby) {
            if (sound_slot[0xD0] != 0) {
                goto skip;
            }
        }
    }
    pvars->f3C = class_sound_play(10, 4, (s32)moby, 0x19D1);
skip:
    if (timer_tick(pvars->f04) != 0) {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003BED60 */
