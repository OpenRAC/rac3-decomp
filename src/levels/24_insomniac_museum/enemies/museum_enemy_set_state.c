#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* declared by functions of L24_0035AB58.c, which this file was cut from */
s32 museum_enemy_set_state(void *, s32, s32);
void hover_enemy_enter_mode_0035ABD0(void *arg0, s32 arg1) __asm__("func_L24_0035ABD0");

/* localdecomp:start func_L24_0035ACB0 */
#include "vu0.h"
extern u8 sound_slots_base[];
extern f32 hover_enemy_state3_accel, hover_enemy_state3_top_speed, hover_enemy_state3_turn_accel, hover_enemy_state3_turn_decel, hover_enemy_state3_turn_speed;
extern f32 hover_enemy_state3_jitter[] __attribute__((section(".sdata")));
extern f32 hover_enemy_state4_accel, hover_enemy_state4_top_speed, hover_enemy_state4_turn_accel, hover_enemy_state4_turn_decel, hover_enemy_state4_turn_speed;
extern f32 hover_enemy_state6_top_speed, hover_enemy_state6_accel, hover_enemy_state6_decel, hover_enemy_state6_turn_speed, hover_enemy_state6_turn_accel, hover_enemy_state6_turn_decel;
extern f32 hover_enemy_charge_top_speed, hover_enemy_charge_accel;
__asm__(".extern D_L24_001DD5D8, 4");
__asm__(".extern D_L24_001DD5DC, 4");
__asm__(".extern D_L24_001DD5E0, 4");
__asm__(".extern D_L24_001DD5E4, 4");
__asm__(".extern D_L24_001DD5E8, 4");
__asm__(".extern D_L24_001DD5F0, 4");
__asm__(".extern D_L24_001DD5F4, 4");
__asm__(".extern D_L24_001DD5F8, 4");
__asm__(".extern D_L24_001DD5FC, 4");
__asm__(".extern D_L24_001DD600, 4");
__asm__(".extern D_L24_001DD604, 4");
__asm__(".extern D_L24_001DD610, 4");
__asm__(".extern D_L24_001DD614, 4");
__asm__(".extern D_L24_001DD618, 4");
__asm__(".extern D_L24_001DD61C, 4");
__asm__(".extern D_L24_001DD620, 4");
__asm__(".extern D_L24_001DD624, 4");
__asm__(".extern D_L24_001DD628, 4");
__asm__(".extern D_L24_001DD62C, 4");
extern void mover_set_limits(void *, f32, f32, f32, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void hover_enemy_shift_height(void *, f32);
extern void moby_anim_blend(void *, s32, s32, s32);

typedef struct {
    u8 pad0[0x150];
    vu0_v4 v150;
    vu0_v4 target_point;
    vu0_v4 v170;
    u8 pad180[0x198 - 0x180];
    u8 b198;
    u8 pad199[0x1BC - 0x199];
    f32 f1BC;
    u8 spring[0x228 - 0x1C0];
    s32 sound_slot;
} HoverEnemyStatePvars;

/* Puts the moby in a behavior state (its state byte) and, unless the sub-state is -1 or it is
   already in sub-state 5, sets the sub-state too. Each state picks its animation and the
   movement limits of the mover in its pvars; some also start or stop a looping sound or pick a
   new facing target. */
s32 museum_enemy_set_state(void *moby_ptr, s32 state, s32 sub_state) {
    u8 *moby = moby_ptr;
    HoverEnemyStatePvars *pvars = *(HoverEnemyStatePvars **)(moby + 0x68);
    s32 anim = -1;
    s32 mode = 0;
    s32 slot;
    u8 *sound_slot;

    switch (state) {
    case 1:
        mover_set_limits(pvars->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 1;
        break;
    case 2:
    case 5:
        mover_set_limits(pvars->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 2;
        break;
    case 3:
        anim = 10;
        mover_set_limits(pvars->spring, hover_enemy_state3_top_speed * 0.020000001f, hover_enemy_state3_accel * 0.00040000002f, hover_enemy_state3_accel * 0.00040000002f,
                      hover_enemy_state3_turn_speed * 0.017453292f * 0.020000001f, hover_enemy_state3_turn_accel * 0.017453292f * 0.00040000002f, hover_enemy_state3_turn_decel * 0.017453292f * 0.00040000002f);
        pvars->target_point = pvars->v150;
        vec_jitter(&pvars->target_point, hover_enemy_state3_jitter[0]);
        pvars->target_point.z = pvars->v150.z;
        break;
    case 4:
        anim = 11;
        mover_set_limits(pvars->spring, hover_enemy_state4_top_speed * 0.020000001f, hover_enemy_state4_accel * 0.00040000002f, hover_enemy_state4_accel * 0.00040000002f,
                      hover_enemy_state4_turn_speed * 0.017453292f * 0.020000001f, hover_enemy_state4_turn_accel * 0.017453292f * 0.00040000002f, hover_enemy_state4_turn_decel * 0.017453292f * 0.00040000002f);
        pvars->target_point = pvars->v150;
        vec_jitter(&pvars->target_point, hover_enemy_state3_jitter[0]);
        pvars->target_point.z = pvars->v150.z;
        break;
    case 6:
    case 7:
        mover_set_limits(pvars->spring, hover_enemy_state6_top_speed * 0.020000001f, hover_enemy_state6_accel * 0.00040000002f, hover_enemy_state6_decel * 0.00040000002f,
                      hover_enemy_state6_turn_speed * 0.017453292f * 0.020000001f, hover_enemy_state6_turn_accel * 0.017453292f * 0.00040000002f, hover_enemy_state6_turn_decel * 0.017453292f * 0.00040000002f);
        anim = 3;
        break;
    case 8:
        mover_set_limits(pvars->spring, 0.0f, 0.0f, 0.0f,
                      hover_enemy_state6_turn_speed * 0.017453292f * 0.020000001f, hover_enemy_state6_turn_accel * 0.017453292f * 0.00040000002f, hover_enemy_state6_turn_decel * 0.017453292f * 0.00040000002f);
        anim = 9;
        break;
    case 9:
        if (pvars->sound_slot == -1 || (sound_slot = sound_slots_base + (pvars->sound_slot << 7), *(void **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            pvars->sound_slot = moby_play_sound(1, 4, moby);
        }
        qzero(&pvars->v170);
        anim = 5;
        hover_enemy_shift_height(moby, -pvars->f1BC);
        mover_set_limits(pvars->spring, hover_enemy_charge_top_speed * 0.020000001f, hover_enemy_charge_accel * 0.00040000002f, hover_enemy_charge_accel * 0.00040000002f, 0.0f, 0.0f, 0.0f);
        break;
    case 10:
        anim = 5;
        mover_set_limits(pvars->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 11:
        slot = pvars->sound_slot;
        if (slot != -1) {
            sound_slot = sound_slots_base + (slot << 7);
            if (*(void **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                sound_stop(slot);
            }
        }
        anim = 6;
        mode = 2;
        pvars->sound_slot = -1;
        mover_set_limits(pvars->spring, 0.0f, 0.0f, 0.0f,
                      hover_enemy_state6_turn_speed * 0.017453292f * 0.020000001f, hover_enemy_state6_turn_accel * 0.017453292f * 0.00040000002f, hover_enemy_state6_turn_decel * 0.017453292f * 0.00040000002f);
        break;
    }
    if (anim != -1 && moby[0x43] != anim) {
        moby_anim_blend(moby, anim, mode, 2);
    }
    moby[0x20] = state;
    if (sub_state != -1 && moby[0x95] != 5) {
        moby[0x95] = sub_state;
        moby[0xBE] &= ~2;
        pvars->b198 = sub_state;
    }
}
/* localdecomp:end func_L24_0035ACB0 */
