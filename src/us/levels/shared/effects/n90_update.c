#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"


extern f32 rand_range_us(f32, f32);
#include "vu0.h"
#include "structs/pad.h"
extern void vec_set_length_us(f32 *, s32, f32);


/* localdecomp:start func_L01_00322E68 */
#include "vu0.h"
extern struct Hero hero_us;
extern vu0_v4 D_L01_001E2A40_00322E68;
extern struct Pad *hero_pad_us;
extern s32 game_mode_current_us;
extern s32 n90_fire_delay_us;
extern s32 n90_held_shot_count_us;
extern s32 n90_empty_sound_pending_us;
extern s32 D_L01_001DCA40_00322E68;
__asm__(".extern D_L01_001DCA40_00322E68, 4");
extern f32 n90_left_muzzle_offset_us;
extern f32 n90_right_muzzle_offset_us;
__asm__(".extern D_L01_001DC9E0, 4");
__asm__(".extern D_L01_001DC9F0, 4");
extern vu0_v4 camera_forward_us;
extern u8 D_L01_002AEA10_00322E68[];
/* hydra_gun_update: aim the Spitting Hydra at the locked target each frame and fire on the button. */
void n90_update_us(struct Moby *m) {
    extern void n90_muzzle_draw();
    extern u8 *AcquireEntitySlot(struct Moby *, s32, s32 *);
    extern u8 *align_l01_up_16(u8 *);
    extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
    extern void timer_tick_seconds(void *);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, u8 *, s32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern s32 crosshair_colour_us(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32, u8 *);
    extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
    extern s32 rumble_start(void *, s32);
    extern f32 rand_range_us(f32, f32);
    extern s32 moby_play_sound_us(s32, s32, struct Moby *);
    extern u8 *entity_slot_data(s32, s32);
    extern void func_L01_004FC518_00322E68(s32, s32);
    extern void n90_bullet_spawn_us(void *, struct Moby *, u8 *);
    extern void draw_callback_add(void *, struct Moby *);
    extern void n90_muzzle_flames_spawn_us(struct Moby *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    extern void reticle_marker_add(s32, struct Moby *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    vu0_v4 sp0, sp10, sp20;
    struct N90Vars *vars = m->pvar;
    u8 *obj;
    u8 *P;
    u8 *hero;
    s32 idx;
    s32 found, i;
    f32 f20;
    if (m->state == 0) {
        m->update_dist = 0xFF;
        n90_held_shot_count_us = 0;
        vars->unk_58 = -1;
        m->state = 1;
        idx = (s32)AcquireEntitySlot(m, 0, &found);
        vars->unk_5A = idx;
        if (found == 0) {
            u8 *p = entity_slot_data(m->oclass, (s16)idx);
            s32 v = (s32)align_l01_up_16(p + 0x40);
            for (i = 0; i < 16; i++) {
                ((s32 *)p)[i] = v;
                v += 0x280;
            }
        }
    }
    if (hero_us.state == 1) func_L01_004FC518_00322E68(0x1D, 1);
    if (m->prev_seq == m->cur_seq) {
        if (m->anim_flags & 2) moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    timer_tick_seconds(vars->unk_50);
    vec_rotate_by_matrix_us(&sp0, &n90_left_muzzle_offset_us, m->matrix);
    vec_add_ab(&sp0, &sp0, &m->position);
    *(vu0_v4 *)&vars->position = sp0;
    vec_rotate_by_matrix_us(&sp10, &n90_right_muzzle_offset_us, m->matrix);
    vec_add_ab(&sp10, &sp10, &m->position);
    *(vu0_v4 *)&vars->muzzle_right = sp10;
    vec_set_length_us(&vars->unk_40, &m->matrix[1], -20.0f);
    vec_set_length_us(&vars->aim, hero_us.body_moby->matrix, 1.0f);
    obj = gun_target(&vars->position, &vars->aim, DEG_TO_RAD(3.0f), DEG_TO_RAD(3.0f), 35.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(35.0f), 0);
    if (obj) {
        target_mark_draw(&sp20, obj, 0);
        vec_sub_ba(&vars->aim, &sp20, &vars->position);
        vec_set_length_us(&vars->aim, &vars->aim, 20.0f);
        vec_add_ab(vars, &vars->aim, &sp0);
        if (hero_us.state != 0x1D && hero_us.look_cam_mode == 0) {
            f20 = vec_distance_us(&D_L01_001E2A40_00322E68, &sp20) / 150.0f;
            vars->angle = angle_add_us(vars->angle, DEG_TO_RAD(2.0f));
            f20 = f20 * 0.65f;
            reticle_marker_add(0, m, 0xFF0FFF0F, &sp20, 0x26, -1, 4,
                              fabs_asm(0.9f - f20), -vars->angle, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            hero_us.aimed_target = obj;
        }
    }
    if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
        vec_set_length_us(&vars->aim, &camera_forward_us, 20.0f);
        vec_add_ba(vars, &vars->aim, &sp0);
        reticle_marker_add(0, m, crosshair_colour_us(0.99f, 150.0f), 0, 0x56, -1, 4,
                          0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        hero_us.aimed_target = obj;
    } else {
        if (!obj) {
            vec_set_length_us(&vars->aim, hero_us.body_moby->matrix, 20.0f);
            vec_add_ab(vars, &vars->aim, &sp0);
        }
        hero_us.crosshair_phase = 0;
        hero_us.crosshair_alpha = 0;
    }
    if ((hero_us.no_firing == 0 && game_mode_current_us == 0 && hero_us.item_slots[0].ticks >= 0x17 && m->prev_seq < 2
         && (hero_pad_us->held & hero_us.item_slots[0].fire_button))
        || ((hero_pad_us->held & 8) && hero_us.state == 0x1D)) {
        /* one shot more and the 17-frame hold; the do-while block keeps retail's order (it forms
           &`n90_fire_delay_us` only after both stores) */
        do {
            n90_held_shot_count_us = n90_held_shot_count_us + 1;
            vars->unk_54 = 0x14;
        } while (0);
        if (timer_tick_us((s32)&n90_fire_delay_us)) {
            if (ammo_use(-1, 1)) {
                f20 = 3.0f;
                hero_fire_anim_us(-1, (u8 *)hero_pad_us);
                m->anim_speed = f20;
                if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 0, 0);
                m->anim_speed = f20;
                n90_empty_sound_pending_us = 1;
                vars->unk_58 = (s16)rumble_start(D_L01_002AEA10_00322E68, 0);
                vec_set_length_us(&sp20, &vars->aim, rand_range_us(60.0f, 80.0f) * NTSC_FRAME_TIME);
                moby_play_sound_us(3, 0, m);
                if (D_L01_001DCA40_00322E68) {
                    n90_bullet_spawn_us(&vars->muzzle_right, m, obj);
                    D_L01_001DCA40_00322E68 = 0;
                } else {
                    n90_bullet_spawn_us(&vars->position, m, obj);
                    D_L01_001DCA40_00322E68 = 1;
                }
                n90_fire_delay_us = 10;
                draw_callback_add(n90_muzzle_draw, m);
                n90_muzzle_flames_spawn_us(m);
            } else {
                if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) || n90_empty_sound_pending_us == 1) {
                    moby_play_sound_us(4, 0, m);
                    n90_empty_sound_pending_us = 0;
                }
            }
        }
    } else {
        s32 t;
        hero_fire_stop();
        t = vars->unk_54;
        n90_fire_delay_us = 0;
        if (t <= 0) n90_held_shot_count_us = 0;
    }
    if ((hero_pad_us->held & hero_us.item_slots[0].fire_button) == 0 || ammo_get(-1) == 0
        || hero_us.firing == 0) {
        if (vars->unk_58 < 0) return;
        rumble_stop(vars->unk_58, 0);
        vars->unk_58 = -1;
    }
    {
        s32 h = vars->unk_58;
        if (h > 0) {
            if (rumble_step_active(h - 1, 0) == 0) vars->unk_58 = -1;
        }
    }
}
/* localdecomp:end func_L01_00322E68 */
