#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/koros_records.h"

/*
 * NTSC-U version of `beam_cannon_turn_to_aim` in
 * src/levels/14_koros/weapons/beam_cannon_set_glows.c. Constants changed from PAL to NTSC-U:
 * 0.0004 -> 0.000277778; 0.02 -> 0.0166667.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/sound.h"
extern void mat3_from_euler_vu0_us(void *, void *);

/* localdecomp:start func_L14_00360A28 */
__asm__(".extern D_L14_001DD880_00360A28, 4");
__asm__(".extern D_L14_001DD884_00360A28, 4");
__asm__(".extern D_L14_001DD888_00360A28, 4");
__asm__(".extern D_L14_001DD88C_00360A28, 4");
__asm__(".extern D_L14_001DD89C_00360A28, 4");
extern f32 D_L14_001DD880_00360A28;
extern f32 D_L14_001DD884_00360A28;
extern f32 D_L14_001DD888_00360A28;
extern f32 D_L14_001DD88C_00360A28;
extern f32 D_L14_001DD89C_00360A28;
extern u8 sound_slots_base_us[];
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 angle_between_us(f32, f32);
extern void sound_stop_us(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);

/*
 * Eases two angles (the moby's +0xF8 and the target's +0x1F4) toward goals with `angle_approach`,
 * returns 1 when both are within tolerance, and then clears the sound handle; otherwise starts one
 * if it is not playing.
 */
s32 beam_cannon_turn_to_aim_us(struct Moby *a0, struct BeamCannonTurnVars *a1) {
    s32 r1 = 0;
    s32 r2 = 0;
    s32 idx;
    struct SoundSlot *e;
    f32 t;
    angle_approach(&a0->rotation.z, &a1->rate_20, 0, a1->slew_1C, D_L14_001DD884_00360A28 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L14_001DD884_00360A28 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L14_001DD880_00360A28 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    mat3_from_euler_vu0_us(&a0->matrix[0], &a0->rotation);
    angle_approach(&a1->unk_1F4, &a1->rate_24, 0, a1->slew_18, D_L14_001DD88C_00360A28 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L14_001DD88C_00360A28 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L14_001DD888_00360A28 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    a1->unk_214 = a1->unk_1F4;
    if (fabs_asm(angle_between_us(a1->slew_1C, a0->rotation.z)) < D_L14_001DD89C_00360A28) {
        a1->rate_20 = 0;
        r1 = 1;
    }
    if (fabs_asm(angle_between_us(a1->slew_18, a1->unk_1F4)) < D_L14_001DD89C_00360A28) {
        a1->rate_24 = 0;
        r2 = 1;
    }
    if (r1 != 0 && r2 != 0) {
        idx = a1->sound_slot;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (e->owner == a0 && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        a1->sound_slot = -1;
    } else if (sound_slot_active_for_moby(a0, a1->sound_slot) == 0) {
        a1->sound_slot = level_l01_sound_play(0x10, 4, a0, 0);
    }
    return r1 && r2;
}
/* localdecomp:end func_L14_00360A28 */
