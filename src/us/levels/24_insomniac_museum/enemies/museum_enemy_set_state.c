#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"
#include "structs/sound.h"

s32 museum_enemy_set_state_us(void *, s32, s32);

/* localdecomp:start func_L24_00359B80 */
#include "vu0.h"
extern u8 sound_slots_base_us[];
extern f32 D_L24_001DD618_00359B80, D_L24_001DD61C_00359B80, D_L24_001DD620_00359B80, D_L24_001DD624_00359B80, D_L24_001DD628_00359B80;
extern f32 D_L24_001DD630_00359B80[] __attribute__((section(".sdata")));
extern f32 D_L24_001DD634_00359B80, hover_enemy_state4_top_speed_us, hover_enemy_state4_turn_accel_us, hover_enemy_state4_turn_decel_us, hover_enemy_state4_turn_speed_us;
extern f32 hover_enemy_state6_top_speed_us, hover_enemy_state6_accel_us, hover_enemy_state6_decel_us, hover_enemy_state6_turn_speed_us, hover_enemy_state6_turn_accel_us, hover_enemy_state6_turn_decel_us;
extern f32 hover_enemy_charge_top_speed_us, hover_enemy_charge_accel_us;
__asm__(".extern D_L24_001DD618_00359B80, 4");
__asm__(".extern D_L24_001DD61C_00359B80, 4");
__asm__(".extern D_L24_001DD620_00359B80, 4");
__asm__(".extern D_L24_001DD624_00359B80, 4");
__asm__(".extern D_L24_001DD628_00359B80, 4");
__asm__(".extern D_L24_001DD630_00359B80, 4");
__asm__(".extern D_L24_001DD634_00359B80, 4");
__asm__(".extern D_L24_001DD638, 4");
__asm__(".extern D_L24_001DD63C, 4");
__asm__(".extern D_L24_001DD640, 4");
__asm__(".extern D_L24_001DD644, 4");
__asm__(".extern D_L24_001DD650, 4");
__asm__(".extern D_L24_001DD654, 4");
__asm__(".extern D_L24_001DD658, 4");
__asm__(".extern D_L24_001DD65C, 4");
__asm__(".extern D_L24_001DD660, 4");
__asm__(".extern D_L24_001DD664, 4");
__asm__(".extern D_L24_001DD668, 4");
__asm__(".extern D_L24_001DD66C, 4");
extern void mover_set_limits(void *, f32, f32, f32, f32, f32, f32);
extern void vec_jitter_us(void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void hover_enemy_shift_height(void *, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);


/* Each state picks its animation and the movement limits of the mover in its pvars; some also
   start or stop a looping sound or pick a new facing target. */
s32 museum_enemy_set_state_us(void *moby, s32 state, s32 behavior) {
    struct Moby *a = moby;
    struct MuseumEnemyVars *s = a->pvar;
    s32 anim = -1;
    s32 mode = 0;
    s32 idx;
    struct SoundSlot *e;

    switch (state) {
    case 1:
        mover_set_limits(s->mover, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 1;
        break;
    case 2:
    case 5:
        mover_set_limits(s->mover, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 2;
        break;
    case 3:
        anim = 10;
        mover_set_limits(s->mover, D_L24_001DD61C_00359B80 * NTSC_FRAME_TIME, D_L24_001DD618_00359B80 * 0.00027777778450399637f, D_L24_001DD618_00359B80 * 0.00027777778450399637f,
                      D_L24_001DD628_00359B80 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, D_L24_001DD620_00359B80 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L24_001DD624_00359B80 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
        s->target_point = s->target_point2;
        vec_jitter_us(&s->target_point, D_L24_001DD630_00359B80[0]);
        s->target_point.z = s->target_point2.z;
        break;
    case 4:
        anim = 11;
        mover_set_limits(s->mover, hover_enemy_state4_top_speed_us * NTSC_FRAME_TIME, D_L24_001DD634_00359B80 * 0.00027777778450399637f, D_L24_001DD634_00359B80 * 0.00027777778450399637f,
                      hover_enemy_state4_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, hover_enemy_state4_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, hover_enemy_state4_turn_decel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
        s->target_point = s->target_point2;
        vec_jitter_us(&s->target_point, D_L24_001DD630_00359B80[0]);
        s->target_point.z = s->target_point2.z;
        break;
    case 6:
    case 7:
        mover_set_limits(s->mover, hover_enemy_state6_top_speed_us * NTSC_FRAME_TIME, hover_enemy_state6_accel_us * 0.00027777778450399637f, hover_enemy_state6_decel_us * 0.00027777778450399637f,
                      hover_enemy_state6_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, hover_enemy_state6_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, hover_enemy_state6_turn_decel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
        anim = 3;
        break;
    case 8:
        mover_set_limits(s->mover, 0.0f, 0.0f, 0.0f,
                      hover_enemy_state6_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, hover_enemy_state6_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, hover_enemy_state6_turn_decel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
        anim = 9;
        break;
    case 9:
        if (s->sound_slot == -1 || (e = sound_slots_base_us + (s->sound_slot << 7), e->owner != a) || e->state == 0) {
            s->sound_slot = moby_play_sound_us(1, 4, a);
        }
        qzero(&s->unk_170);
        anim = 5;
        hover_enemy_shift_height(a, -s->unk_1BC);
        mover_set_limits(s->mover, hover_enemy_charge_top_speed_us * NTSC_FRAME_TIME, hover_enemy_charge_accel_us * 0.00027777778450399637f, hover_enemy_charge_accel_us * 0.00027777778450399637f, 0.0f, 0.0f, 0.0f);
        break;
    case 10:
        anim = 5;
        mover_set_limits(s->mover, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 11:
        idx = s->sound_slot;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (e->owner == a && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        anim = 6;
        mode = 2;
        s->sound_slot = -1;
        mover_set_limits(s->mover, 0.0f, 0.0f, 0.0f,
                      hover_enemy_state6_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, hover_enemy_state6_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, hover_enemy_state6_turn_decel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f);
        break;
    }
    if (anim != -1 && a->cur_seq != anim) {
        moby_anim_blend_us(a, anim, mode, 3);
    }
    a->state = state;
    if (behavior != -1 && a->behavior != 5) {
        a->behavior = behavior;
        a->pending_flags &= ~2;
        s->sub_state = behavior;
    }
}
/* localdecomp:end func_L24_00359B80 */
