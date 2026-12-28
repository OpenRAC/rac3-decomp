#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/render_types.h"

extern u8 *moby_array_base_marcadia_us;
extern s32 moby_is_triggered(u8 *);

/* localdecomp:start func_L04_003E32C8 */
typedef struct R_3E5250 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ u8 unk_10;
} R_3E5250;
typedef struct Q_3E5250 {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ R_3E5250 *unk_48;
} Q_3E5250;

extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 D_L04_001D66B0_003E32C8[8];
extern f32 D_001DF1FC_sda;
__asm__(".extern D_001DF1FC_sda, 4");
extern f32 D_001DF1F8_sda;
__asm__(".extern D_001DF1F8_sda, 4");
extern f32 D_001DF200_sda;
__asm__(".extern D_001DF200_sda, 4");
extern s32 D_001DF204_sda;
__asm__(".extern D_001DF204_sda, 4");
extern s32 D_001DF208_sda;
__asm__(".extern D_001DF208_sda, 4");
extern f32 D_001DF20C_sda;
__asm__(".extern D_001DF20C_sda, 4");
extern f32 D_001DF210_sda;
__asm__(".extern D_001DF210_sda, 4");
extern f32 D_001DF214_sda;
__asm__(".extern D_001DF214_sda, 4");
extern u8 *D_001DFE1C_sda;
__asm__(".extern D_001DFE1C_sda, 4");

extern s32 light_bridge_segment_index(void *);
extern s32 moby_group_all_on_sequence(u8 *, s32);
extern void light_bridge_chime(void *);
extern void light_bridge_swing_step(u8 *, f32);
extern f32 light_bridge_target_angle(void *);
extern void light_bridge_draw();
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 timer_tick_us(void *);
extern void approach_float_us(f32, f32, void *);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void draw_callback2_add(void *, void *);

/* Steps a moby's seven-state animation and sound cycle (spawn, idle, animate, wait, active,
 * release), switching states with moby_set_state, tracking whether the hero targets it and fading a
 * value toward 0 or 1. */
void light_bridge_segment_update_us(struct Moby *a0) {
    LightBridgeSegmentPvars *s0;
    vu0_v4 loc;
    s32 r;
    f32 f0;
    vu0_v4 *vp;

    s0 = a0->pvar;
    switch (a0->state) {
    case 0:
        a0->collision = 0;
        s0->unk_74 = light_bridge_segment_index(a0);
        r = rand_below_us(((struct Q_3E5250 *)a0->pclass)->unk_48->unk_10);
        moby_anim_blend_us(a0, 0, r, 1);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (light_bridge_is_switched_on(a0, s0) == 0) break;
        if (moby_group_all_on_sequence((u8 *)a0, 0) == 0) break;
        moby_set_state(a0, 2, -1);
        break;
    case 2:
        if (a0->cur_seq == 0) {
            s32 old = a0->state_time;
            a0->state_time = old + 1;
            if ((s0->unk_74 + 1) * 15 < old) {
                if (s0->unk_74 == 0) moby_play_sound_us(1, 4, a0);
                if (a0->cur_seq == 1) break;
                moby_anim_blend_us(a0, 1, 0, 5);
                break;
            }
        }
        if (a0->prev_seq != 1) break;
        if ((a0->anim_flags & 2) == 0) break;
        moby_set_state(a0, 3, -1);
        if (a0->cur_seq == 2) break;
        moby_anim_blend_us(a0, 2, 0, 5);
        break;
    case 3:
        a0->anim_speed = 0.0f;
        if (moby_group_all_on_sequence((u8 *)a0, 2) == 0) break;
        moby_set_state(a0, 4, -1);
        if (s0->unk_74 == 0) {
            a0->anim_speed = D_001DF1FC_sda + 0.01f;
        } else {
            a0->anim_speed = rand_range_us(D_001DF1F8_sda, D_001DF1FC_sda);
        }
        break;
    case 4:
        if (a0->prev_seq != a0->cur_seq) break;
        if (54.0f < moby_anim_frame_number(a0)) {
#ifdef VERSION_KR
            f0 = rand_range_signed_us(0.0f, D_001DF200_sda) * (DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
#else
            f0 = rand_range_signed_us(0.0f, D_001DF200_sda) * DEG_TO_RAD(1.0f);
#endif
            s0->unk_7C = 1.0f;
#ifdef VERSION_KR
            s0->unk_78 = f0;
#else
            s0->unk_78 = f0 * NTSC_FRAME_TIME;
#endif
            if (s0->moby_index != -1 && moby_is_triggered(moby_array_base_marcadia_us + (s0->moby_index << 8)) != 0) {
                s0->unk_8C = 0.0f;
            } else {
                s0->unk_8C = 1.0f;
            }
            if (a0->cur_seq != 3) moby_anim_blend_us(a0, 3, 0, 1);
            a0->collision = ((struct Q_3E5250 *)a0->pclass)->collision;
            moby_set_state(a0, 5, -1);
            light_bridge_chime(a0);
        }
        break;
    case 5:
        if (s0->unk_74 == 0) draw_callback2_add(light_bridge_draw, a0);
        if (hero_us.ground_moby == a0 && hero_us.ground_frames != 0) {
            if (s0->unk_84 == 0) {
                light_bridge_chime(a0);
                s0->unk_84 = 1;
            }
        } else {
            s0->unk_84 = 0;
        }
        if (timer_tick_us(&s0->timer) != 0 && hero_us.ground_moby == a0 && hero_us.ground_frames != 0) {
            s0->unk_7C = 1.0f;
            r = rand_int_us(D_001DF204_sda, D_001DF208_sda);
            s0->timer = r;
        } else {
            approach_float_us(0.0f, D_001DF20C_sda * NTSC_FRAME_TIME, &s0->unk_7C);
        }
        vp = &a0->rotation;
        loc = *vp;
        f0 = light_bridge_target_angle(a0);
        light_bridge_swing_step((u8 *)a0, f0);
        moby_record_motion_us(s0->unk_30, D_L04_001D66B0_003E32C8, &loc, vp);
        if (s0->moby_index != -1 && moby_is_triggered(D_001DFE1C_sda + (s0->moby_index << 8)) == 0) {
            approach_float_us(1.0f, D_001DF214_sda * NTSC_FRAME_TIME, &s0->unk_8C);
            if (s0->unk_88 != 0 && moby_group_all_on_sequence((u8 *)a0, 3) != 0) {
                moby_set_state(a0, 6, -1);
                a0->collision = 0;
            }
        } else {
            approach_float_us(0.0f, D_001DF210_sda * NTSC_FRAME_TIME, &s0->unk_8C);
        }
        break;
    case 6:
        StepAngleTowardTarget(&a0->rotation, 0, 0.0f, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
        if (a0->cur_seq == 3) {
            s32 old = a0->state_time++;
            if (s0->unk_74 * 15 < old) moby_anim_blend_us(a0, 4, 0, 5);
        } else if (a0->prev_seq == 4 && (a0->anim_flags & 2) != 0) {
            moby_set_state(a0, 1, -1);
            if (a0->cur_seq != 0) moby_anim_blend_us(a0, 0, 0, 5);
        }
        break;
    }
}
/* localdecomp:end func_L04_003E32C8 */
