#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00303F88 */
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct Hero hero_us;
extern Snd80 sound_slots_base_us[];
extern struct Pad *hero_pad_us;
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern u8 *ball_touched_mobys_us[];
extern Ent40A *D_L01_001DC600;
extern struct LavaStreamPoints *lava_stream_points_us;
extern struct LavaPools *lava_pools_us;
__asm__(".extern D_L01_001DC600, 4");
__asm__(".extern D_L01_001DC604, 4");
__asm__(".extern D_L01_001DC608, 4");
extern s32 timer_tick_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern u8 *entity_slot_data(s32, s32);
extern s32 lava_gun_align_16(s32);
extern void projectile_curve_release(s32);
extern void game_spring(void *, void *, f32, f32, f32, f32);
extern void ammo_use(s32, s32);
extern s32 ammo_get(s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void func_L01_004FC518_00303F88(s32, s32);
extern void aim_at_target(void *, void *, void *, f32);
extern void lava_stream_add(void *, void *, void *, s32);
extern void lava_stream_update_us(void *);
extern void lava_stream_tail_effects_us(void *);
extern void lava_pools_update_us(void *);
extern void draw_callback_add(void *, void *);
extern void lava_stream_draw(void *);

/* Update of the Lava Gun: while the fire button is held and there is ammo, the stream's strength
   springs up, ammo drains, a damage ball acts at the nozzle and a stream point is added each
   frame, aimed along the barrel or at the lock-on target. It also sets up the stream and pool
   arrays on its first frame and registers the draw callback. */
void lava_gun_update_us(struct Moby *m) {
    vu0_v4 vec;
    vu0_v4 v;
    LavaGunHit info;
    s32 out;
    s32 j;
    s32 n;
    u8 *mc;
    struct LavaVars *p;
    struct LavaStreamPoints *x;
    struct SoundSlot *row;
    s32 i;
    s32 ok;
    s32 idx;

    i = 0;
    p = m->pvar;
    timer_tick_us(&p->sound_cooldown);
    if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->level >= 2) {
        item_flags_us[0x11] |= 0x20;
    }
    if (hero_us.item_slots[0].state == 3) {
        if (lava_stream_points_us != 0) {
            for (; i < 0x23; i++) {
                x = &lava_stream_points_us[i];
                if (x->curve_slot >= 0) {
                    projectile_curve_release(x->curve_slot);
                    x->curve_slot = -1;
                }
            }
        }
    }
    if (m->state == 0) {
        p->entity_slot = AcquireEntitySlot(m, 0, &out);
        lava_pools_us = (struct LavaPools *)entity_slot_data(m->oclass, p->entity_slot);
        D_L01_001DC600 = (Ent40A *)lava_gun_align_16((s32)lava_pools_us + 0x33E0);
        lava_stream_points_us = (struct LavaStreamPoints *)lava_gun_align_16((s32)D_L01_001DC600 + 0x1F40);
        for (i = 0; i < 0x7D; i++) {
            D_L01_001DC600[i].unk_30 = 1;
        }
        for (i = 0; i < 10; i++) {
            lava_pools_us[i].active = 0;
        }
        for (i = 0; i < 0x23; i++) {
            lava_stream_points_us[i].curve_slot = -1;
        }
        p->next_point = 0;
        p->newest_point = 0;
        p->ring_full = 0;
        p->point_count = 0;
        p->strength_rate = 0;
        p->strength = 0;
        p->scroll_1 = 0;
        p->scroll_2 = 0;
        p->frames_held = 0;
        p->unk_64 = 0;
        m->state = 1;
        p->sound_slot = -1;
    }
    if (hero_us.item_slots[0].state == 3) {
        idx = p->sound_slot;
        if (idx != -1) {
            row = (u8 *)&sound_slots_base_us[idx];
            if (row->owner == m && row->state != 0) {
                sound_stop_us(idx);
            }
        }
        p->sound_slot = -1;
        return;
    }
    moby_point_position_us(m, 0, p);
    ok = 1;
    if (hero_us.state == 0x1D) {
        if (timer_tick_us(&hero_us.aim_fire_delay) == 0) {
            ok = 0;
        }
    } else {
        hero_us.aim_fire_delay = 40;
    }
    if ((hero_pad_us->held & hero_us.item_slots[0].fire_button) != 0 && ok != 0 && ammo_get(-1) != 0 &&
        hero_us.no_firing == 0) {
        game_spring(&p->strength, &p->strength_rate, 10.0f, 0.0075f, 0.002f, 10.0f);
        if (p->frames_held % 10 == 0) {
            ammo_use(-1, 1);
        }
        p->frames_held = p->frames_held + 1;
        if (sound_slot_active_for_moby(m, p->sound_slot) == 0) {
            p->sound_slot = moby_play_sound_us(0, 4, m);
        }
        n = ball_damage_us(p, 0x10, m, 0, 0.5f);
        if (n != 0 && p->sound_cooldown == 0) {
            if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->level >= 4) {
                p->sound_cooldown = 8;
                class_sound_play(1, 0, m, 0xC59);
            } else {
                p->sound_cooldown = 8;
                class_sound_play(1, 0, m, 0x5C9);
            }
        }
        mc = m->matrix;
        for (j = 0; j < n; j++) {
            if (ball_touched_mobys_us[j] != (u8 *)hero_us.body_moby) {
                vec_sub_ab(&v, ball_touched_mobys_us[j] + 0x10, &m->position);
                vec_set_length_us(&v, &v, 1.0f);
                vec_set_length_us(&info, &info, 1.0f);
                if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->level >= 4) {
                    damage_info_fill(&info, m, 0x11010000, (weapon_table_l01_us + item_weapon_rows_us[0x11])->damage, &v);
                } else {
                    damage_info_fill(&info, m, 0x01110000, (weapon_table_l01_us + item_weapon_rows_us[0x11])->damage, &v);
                }
                info.v = *(vu0_v4 *)&v;
                info.v.w = 5627.925f;
                info.unk_20 = 1;
                info.unk_18 = 9;
                info.unk_19 = 1;
                info.oclass = ((struct Moby *)ball_touched_mobys_us[j])->oclass;
                damage_queue(ball_touched_mobys_us[j], &info);
                if (p->sound_cooldown == 0) {
                    if ((weapon_table_l01_us + item_weapon_rows_us[0x11])->level >= 4) {
                        p->sound_cooldown = 8;
                        class_sound_play(1, 0, m, 0xC59);
                    } else {
                        p->sound_cooldown = 8;
                        class_sound_play(1, 0, m, 0x5C9);
                    }
                }
            }
        }
    } else {
        idx = p->sound_slot;
        if (idx != -1) {
            row = (u8 *)&sound_slots_base_us[idx];
            if (row->owner == m && row->state != 0) {
                sound_stop_us(idx);
            }
        }
        p->sound_slot = -1;
        if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) != 0 && ammo_get(-1) == 0 && hero_us.no_firing == 0) {
            moby_play_sound_us(2, 0, m);
        }
        mc = m->matrix;
        game_spring(&p->strength, &p->strength_rate, 0.0f, 0.06f, 0.01f, 0.125f);
        p->frames_held = 0;
    }
    if (hero_us.state == 1) {
        func_L01_004FC518_00303F88(0x1D, 1);
    }
    moby_point_position_us(m, 0, p);
    qzero(&vec);
    vec.y = -1.0f;
    vec_rotate_by_matrix_us(&vec, &vec, mc);
    vec.z = vec.z + 0.02f;
    vec_set_length_us(&vec, &vec, p->strength * 0.05f);
    if ((u8 *)hero_us.lockon_target != 0) {
        *(s32 *)&hero_us.aimed_target = (s32)(u8 *)hero_us.lockon_target;
        aim_at_target(hero_us.lockon_target, p, &vec, p->strength * 0.05f);
        if (level_custom_gravity_us != 0) {
            vec_scale_us(&v, &m->matrix[2], 0.02f);
            vec_add_ab(&vec, &vec, &v);
        } else {
            vec.z = vec.z + 0.02f;
        }
    }
    p->unk_10 = p->from;
    if (hero_us.state != 0) {
        vec_rotate_axis_us(&vec, &vec, &hero_us.body_moby->matrix[1], -0.09817477f);
    }
    if (p->strength != 0.0f) {
        lava_stream_add(m, p, &vec, 40);
    }
    p->scroll_1 = p->scroll_1 - 0.1f;
    if (p->scroll_1 <= -8.0f) {
        p->scroll_1 = p->scroll_1 + 8.0f;
    }
    p->scroll_2 = p->scroll_2 - 0.025f;
    if (p->scroll_2 <= -8.0f) {
        p->scroll_2 = p->scroll_2 + 8.0f;
    }
    if (p->strength != 0.0f) {
        lava_stream_update_us(m);
        lava_stream_tail_effects_us(m);
    } else {
        p->point_count = 0;
        p->next_point = 0;
        p->newest_point = 0;
        p->ring_full = 0;
    }
    lava_pools_update_us(m);
    if (game_mode_current_us != 2 && m->in_view != 0) {
        draw_callback_add(lava_stream_draw, m);
    }
}
/* localdecomp:end func_L01_00303F88 */
