#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/weapons/lava_gun_update.h"
#include "pvars/shared_audio.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_003041A0 */
extern u8 item_weapon_rows[];
extern u8 item_flags[];
extern struct WeaponRow weapon_table_l01[];
extern struct Hero hero;
extern Snd80 sound_slots_base[];
extern struct Pad *hero_pad;
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern u8 *ball_touched_mobys[];
extern Ent40A *D_L01_001DC5C0;
extern struct LavaStreamPoints *lava_stream_points;
extern struct LavaPools *lava_pools;
__asm__(".extern D_L01_001DC5C0, 4");
__asm__(".extern D_L01_001DC5C4, 4");
__asm__(".extern D_L01_001DC5C8, 4");
extern s32 timer_tick(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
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
extern void hero_change_state(s32, s32);
extern void aim_at_target(void *, void *, void *, f32);
extern void lava_stream_add(void *, void *, void *, s32);
extern void lava_stream_update(void *);
extern void lava_stream_tail_effects(void *);
extern void lava_pools_update(void *);
extern void draw_callback_add(void *, void *);
extern void lava_stream_draw(void *);

/* Update of the Lava Gun: while the fire button is held and there is ammo, the stream's strength
   springs up, ammo drains, a damage ball acts at the nozzle and a stream point is added each
   frame, aimed along the barrel or at the lock-on target. It also sets up the stream and pool
   arrays on its first frame and registers the draw callback. */
void lava_gun_update(struct Moby *moby) {
    vu0_v4 velocity;
    vu0_v4 direction;
    LavaGunHit hit;
    s32 out;
    s32 j;
    s32 hit_count;
    u8 *matrix;
    struct LavaVars *pvars;
    struct LavaStreamPoints *point;
    struct SoundSlot *row;
    s32 i;
    s32 can_fire;
    s32 sound_slot;

    i = 0;
    pvars = moby->pvar;
    timer_tick(&pvars->sound_cooldown);
    if ((weapon_table_l01 + item_weapon_rows[0x11])->level >= 2) {
        item_flags[0x11] |= 0x20;
    }
    if (hero.item_slots[0].state == 3) {
        if (lava_stream_points != 0) {
            for (; i < 0x23; i++) {
                point = &lava_stream_points[i];
                if (point->curve_slot >= 0) {
                    projectile_curve_release(point->curve_slot);
                    point->curve_slot = -1;
                }
            }
        }
    }
    if (moby->state == 0) {
        pvars->entity_slot = AcquireEntitySlot(moby, 0, &out);
        lava_pools = (struct LavaPools *)entity_slot_data(moby->oclass, pvars->entity_slot);
        D_L01_001DC5C0 = (Ent40A *)lava_gun_align_16((s32)lava_pools + 0x33E0);
        lava_stream_points = (struct LavaStreamPoints *)lava_gun_align_16((s32)D_L01_001DC5C0 + 0x1F40);
        for (i = 0; i < 0x7D; i++) {
            D_L01_001DC5C0[i].unk_30 = 1;
        }
        for (i = 0; i < 10; i++) {
            lava_pools[i].active = 0;
        }
        for (i = 0; i < 0x23; i++) {
            lava_stream_points[i].curve_slot = -1;
        }
        pvars->next_point = 0;
        pvars->newest_point = 0;
        pvars->ring_full = 0;
        pvars->point_count = 0;
        pvars->strength_rate = 0;
        pvars->strength = 0;
        pvars->scroll_1 = 0;
        pvars->scroll_2 = 0;
        pvars->frames_held = 0;
        pvars->unk_64 = 0;
        moby->state = 1;
        pvars->sound_slot = -1;
    }
    if (hero.item_slots[0].state == 3) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            row = (u8 *)&sound_slots_base[sound_slot];
            if (row->owner == moby && row->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        return;
    }
    moby_point_position(moby, 0, pvars);
    can_fire = 1;
    if (hero.state == 0x1D) {
        if (timer_tick(&hero.aim_fire_delay) == 0) {
            can_fire = 0;
        }
    } else {
        hero.aim_fire_delay = 0x21;
    }
    if ((hero_pad->held & hero.item_slots[0].fire_button) != 0 && can_fire != 0 && ammo_get(-1) != 0 &&
        hero.no_firing == 0) {
        game_spring(&pvars->strength, &pvars->strength_rate, 10.0f, 0.009000001f, 0.0024f, 12.0f);
        if (pvars->frames_held % 10 == 0) {
            ammo_use(-1, 1);
        }
        pvars->frames_held = pvars->frames_held + 1;
        if (sound_slot_active_for_moby(moby, pvars->sound_slot) == 0) {
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        hit_count = ball_damage(pvars, 0x10, moby, 0, 0.5f);
        if (hit_count != 0 && pvars->sound_cooldown == 0) {
            if ((weapon_table_l01 + item_weapon_rows[0x11])->level >= 4) {
                pvars->sound_cooldown = 7;
                class_sound_play(1, 0, moby, 0xC59);
            } else {
                pvars->sound_cooldown = 7;
                class_sound_play(1, 0, moby, 0x5C9);
            }
        }
        matrix = moby->matrix;
        for (j = 0; j < hit_count; j++) {
            if (ball_touched_mobys[j] != (u8 *)hero.body_moby) {
                vec_sub_ab(&direction, ball_touched_mobys[j] + 0x10, &moby->position);
                vec_set_length(&direction, &direction, 1.0f);
                vec_set_length(&hit, &hit, 1.0f);
                if ((weapon_table_l01 + item_weapon_rows[0x11])->level >= 4) {
                    damage_info_fill(&hit, moby, 0x11010000, (weapon_table_l01 + item_weapon_rows[0x11])->damage, &direction);
                } else {
                    damage_info_fill(&hit, moby, 0x01110000, (weapon_table_l01 + item_weapon_rows[0x11])->damage, &direction);
                }
                hit.v = *(vu0_v4 *)&direction;
                hit.v.w = 5627.925f;
                hit.unk_20 = 1;
                hit.unk_18 = 9;
                hit.unk_19 = 1;
                hit.oclass = ((struct Moby *)ball_touched_mobys[j])->oclass;
                damage_queue(ball_touched_mobys[j], &hit);
                if (pvars->sound_cooldown == 0) {
                    if ((weapon_table_l01 + item_weapon_rows[0x11])->level >= 4) {
                        pvars->sound_cooldown = 7;
                        class_sound_play(1, 0, moby, 0xC59);
                    } else {
                        pvars->sound_cooldown = 7;
                        class_sound_play(1, 0, moby, 0x5C9);
                    }
                }
            }
        }
    } else {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            row = (u8 *)&sound_slots_base[sound_slot];
            if (row->owner == moby && row->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if ((hero_pad->pressed & hero.item_slots[0].fire_button) != 0 && ammo_get(-1) == 0 && hero.no_firing == 0) {
            moby_play_sound(2, 0, moby);
        }
        matrix = moby->matrix;
        game_spring(&pvars->strength, &pvars->strength_rate, 0.0f, 0.072000004f, 0.012f, 0.15f);
        pvars->frames_held = 0;
    }
    if (hero.state == 1) {
        hero_change_state(0x1D, 1);
    }
    moby_point_position(moby, 0, pvars);
    qzero(&velocity);
    velocity.y = -1.0f;
    vec_rotate_by_matrix(&velocity, &velocity, matrix);
    velocity.z = velocity.z + 0.02f;
    vec_set_length(&velocity, &velocity, pvars->strength * 0.05f);
    if ((u8 *)hero.lockon_target != 0) {
        *(s32 *)&hero.aimed_target = (s32)(u8 *)hero.lockon_target;
        aim_at_target(hero.lockon_target, pvars, &velocity, pvars->strength * 0.05f);
        if (level_custom_gravity != 0) {
            vec_scale(&direction, &moby->matrix[2], 0.02f);
            vec_add_ab(&velocity, &velocity, &direction);
        } else {
            velocity.z = velocity.z + 0.02f;
        }
    }
    pvars->unk_10 = pvars->from;
    if (hero.state != 0) {
        vec_rotate_axis(&velocity, &velocity, &hero.body_moby->matrix[1], -0.09817477f);
    }
    if (pvars->strength != 0.0f) {
        lava_stream_add(moby, pvars, &velocity, 0x21);
    }
    pvars->scroll_1 = pvars->scroll_1 - 0.1f;
    if (pvars->scroll_1 <= -8.0f) {
        pvars->scroll_1 = pvars->scroll_1 + 8.0f;
    }
    pvars->scroll_2 = pvars->scroll_2 - 0.025f;
    if (pvars->scroll_2 <= -8.0f) {
        pvars->scroll_2 = pvars->scroll_2 + 8.0f;
    }
    if (pvars->strength != 0.0f) {
        lava_stream_update(moby);
        lava_stream_tail_effects(moby);
    } else {
        pvars->point_count = 0;
        pvars->next_point = 0;
        pvars->newest_point = 0;
        pvars->ring_full = 0;
    }
    lava_pools_update(moby);
    if (game_mode_current != 2 && moby->in_view != 0) {
        draw_callback_add(lava_stream_draw, moby);
    }
}
/* localdecomp:end func_L01_003041A0 */
