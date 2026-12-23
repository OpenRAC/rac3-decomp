#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/weapons/lava_gun_update.h"
#include "vu0.h"

/* localdecomp:start func_L01_003041A0 */
typedef struct {
    u8 p0[1];
    u8 b1;
    u8 p2[0x6A];
    f32 f6C;
    u8 p70[0x80];
} LavaGunWeaponRow;
typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 w20;
} LavaGunHit;
typedef struct {
    u8 p0[0x30];
    s32 w30;
    u8 p34[0xC];
} Ent40A_003041A0;
typedef struct {
    u8 p0[0x38];
    s32 curve_slot;
    u8 p3C[4];
} LavaStreamPoint;
typedef struct {
    u8 p0[0x514];
    s32 active;
    u8 p518[0x530 - 0x518];
} LavaPoolSlot;
typedef struct {
    u8 p0[0x80];
} LavaGunSoundSlot;
typedef struct {
    vu0_q q0;
    vu0_q q10;
    u8 p20[0x14];
    s32 entity_slot;
    s32 sound_slot;
    s32 next_point;
    s32 ring_full;
    s32 point_count;
    s32 newest_point;
    u8 p4C[4];
    f32 strength;
    s32 strength_rate;
    f32 scroll_1;
    f32 scroll_2;
    s32 frames_held;
    s32 w64;
    s32 sound_cooldown;
} LavaGunVars;
typedef struct {
    u8 p0[0xBD8];
    s32 wBD8;
    u8 pBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 p1214[0x1224 - 0x1214];
    s32 w1224;
    u8 p1228[0x1430 - 0x1228];
    u8 *target;
    u8 p1434[0x25C0 - 0x1434];
    u8 *moby;
    s32 w25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 p25EE[0x28BC - 0x25EE];
    s32 w28BC;
} LavaGunHeroView;
typedef struct {
    u8 p0[0x1A0];
    s32 buttons_held;
    s32 buttons_pressed;
} LavaGunPadView;
extern u8 item_weapon_rows[];
extern u8 item_flags[];
extern LavaGunWeaponRow weapon_table_l01[];
extern LavaGunHeroView hero;
extern LavaGunSoundSlot sound_slots_base[];
extern LavaGunPadView *hero_pad;
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern u8 *ball_touched_mobys[];
extern Ent40A_003041A0 *D_L01_001DC5C0;
extern LavaStreamPoint *lava_stream_points;
extern LavaPoolSlot *lava_pools;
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
void lava_gun_update(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 direction;
    LavaGunHit hit;
    s32 out;
    s32 j;
    s32 hit_count;
    u8 *matrix;
    LavaGunVars *pvars;
    LavaStreamPoint *point;
    u8 *row;
    s32 i;
    s32 can_fire;
    s32 sound_slot;

    i = 0;
    pvars = *(LavaGunVars **)(moby + 0x68);
    timer_tick(&pvars->sound_cooldown);
    if ((weapon_table_l01 + item_weapon_rows[0x11])->b1 >= 2) {
        item_flags[0x11] |= 0x20;
    }
    if (hero.w1224 == 3) {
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
    if (moby[0x20] == 0) {
        pvars->entity_slot = AcquireEntitySlot(moby, 0, &out);
        lava_pools = (LavaPoolSlot *)entity_slot_data(*(s16 *)(moby + 0xAA), pvars->entity_slot);
        D_L01_001DC5C0 = (Ent40A_003041A0 *)lava_gun_align_16((s32)lava_pools + 0x33E0);
        lava_stream_points = (LavaStreamPoint *)lava_gun_align_16((s32)D_L01_001DC5C0 + 0x1F40);
        for (i = 0; i < 0x7D; i++) {
            D_L01_001DC5C0[i].w30 = 1;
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
        pvars->w64 = 0;
        moby[0x20] = 1;
        pvars->sound_slot = -1;
    }
    if (hero.w1224 == 3) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            row = (u8 *)&sound_slots_base[sound_slot];
            if (*(u8 **)(row + 0xDC) == moby && row[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        return;
    }
    moby_point_position(moby, 0, pvars);
    can_fire = 1;
    if (hero.w25C4 == 0x1D) {
        if (timer_tick(&hero.w28BC) == 0) {
            can_fire = 0;
        }
    } else {
        hero.w28BC = 0x21;
    }
    if ((hero_pad->buttons_held & hero.w1210) != 0 && can_fire != 0 && ammo_get(-1) != 0 &&
        hero.b25ED == 0) {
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
            if ((weapon_table_l01 + item_weapon_rows[0x11])->b1 >= 4) {
                pvars->sound_cooldown = 7;
                class_sound_play(1, 0, moby, 0xC59);
            } else {
                pvars->sound_cooldown = 7;
                class_sound_play(1, 0, moby, 0x5C9);
            }
        }
        matrix = moby + 0xC0;
        for (j = 0; j < hit_count; j++) {
            if (ball_touched_mobys[j] != hero.moby) {
                vec_sub_ab(&direction, ball_touched_mobys[j] + 0x10, moby + 0x10);
                vec_set_length(&direction, &direction, 1.0f);
                vec_set_length(&hit, &hit, 1.0f);
                if ((weapon_table_l01 + item_weapon_rows[0x11])->b1 >= 4) {
                    damage_info_fill(&hit, moby, 0x11010000, (weapon_table_l01 + item_weapon_rows[0x11])->f6C, &direction);
                } else {
                    damage_info_fill(&hit, moby, 0x01110000, (weapon_table_l01 + item_weapon_rows[0x11])->f6C, &direction);
                }
                hit.v = *(vu0_v4 *)&direction;
                hit.v.w = 5627.925f;
                hit.w20 = 1;
                hit.b18 = 9;
                hit.b19 = 1;
                hit.h1A = *(u16 *)(ball_touched_mobys[j] + 0xAA);
                damage_queue(ball_touched_mobys[j], &hit);
                if (pvars->sound_cooldown == 0) {
                    if ((weapon_table_l01 + item_weapon_rows[0x11])->b1 >= 4) {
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
            if (*(u8 **)(row + 0xDC) == moby && row[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if ((hero_pad->buttons_pressed & hero.w1210) != 0 && ammo_get(-1) == 0 && hero.b25ED == 0) {
            moby_play_sound(2, 0, moby);
        }
        matrix = moby + 0xC0;
        game_spring(&pvars->strength, &pvars->strength_rate, 0.0f, 0.072000004f, 0.012f, 0.15f);
        pvars->frames_held = 0;
    }
    if (hero.w25C4 == 1) {
        hero_change_state(0x1D, 1);
    }
    moby_point_position(moby, 0, pvars);
    qzero(&velocity);
    velocity.y = -1.0f;
    vec_rotate_by_matrix(&velocity, &velocity, matrix);
    velocity.z = velocity.z + 0.02f;
    vec_set_length(&velocity, &velocity, pvars->strength * 0.05f);
    if (hero.target != 0) {
        hero.wBD8 = (s32)hero.target;
        aim_at_target(hero.target, pvars, &velocity, pvars->strength * 0.05f);
        if (level_custom_gravity != 0) {
            vec_scale(&direction, moby + 0xE0, 0.02f);
            vec_add_ab(&velocity, &velocity, &direction);
        } else {
            velocity.z = velocity.z + 0.02f;
        }
    }
    pvars->q10 = pvars->q0;
    if (hero.w25C4 != 0) {
        vec_rotate_axis(&velocity, &velocity, hero.moby + 0xD0, -0.09817477f);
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
    if (game_mode_current != 2 && moby[0x31] != 0) {
        draw_callback_add(lava_stream_draw, moby);
    }
}
/* localdecomp:end func_L01_003041A0 */
