#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
extern s32 timer_tick_short_us(void *);
extern f32 rand_range_us(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void vec_jitter_us(f32 *, f32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L05_0035E4B8 */
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C_sda_0035E4B8;
__asm__(".extern D_001D545C_sda_0035E4B8, 4");
extern u8 progress_flags_us[];
extern u8 area_deaths_us[];
extern u8 hero_position_us[];
extern struct Moby *hero_ground_moby_us;
__asm__(".extern D_001A4F3C, 16");
extern u8 *teleporting_shooter_glow_texture_us __attribute__((section(".data")));
extern s32 *map_path_table_daxx_us[];
extern f32 challenge_damage_scales_daxx_us[];
extern s32 teleporting_shooter_step_passed(struct Moby *, s32);
extern void teleporting_shooter_face_target_us(struct Moby *);
extern u8 *teleporting_shooter_find_target(struct Moby *, void *);
extern void thruster_flames_spawn();
extern void teleport_flash_draw_us(u8 *);
extern void draw_callback_add(void *, void *);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void sound_stop_us(s32);
extern s32 point_in_cuboid_us(u8 *, s32, s32);
extern f32 vec_distance_us(void *, void *);
extern void spline_sample_map_path(s32, s32, void *, void *, s32, f32);
extern s32 moby_state_entered(void *);
extern void moby_pose_chain_us(void *, s32, s32 *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern f32 fast_atan2_us(f32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);
extern int challenge_mode_active(void);
extern u8 *lobbed_shot_spawn(struct Moby *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void moby_sounds_stop(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} TeleportingShooterUpdateData;


static __inline__ s32 *nodes_0035F6E0(struct TeleportingShooterVars *s) {
    return (s32 *)&s->unk_58[40];
}

/* Update of an enemy that teleports in and fires sweeping shots while moving along the spline at
   pvars+0x54. Passing the trigger steps counted by pvars+0xC8 moves it from waiting to shooting;
   after its last stage it teleports out and is removed. Once the level's progress flag for it is
   set it is removed at once. */
void teleporting_shooter_update_us(struct Moby *obj) {
    vu0_v4 a;
    vu0_v4 mat[4];
    vu0_v4 b;
    vu0_v4 c;
    s32 bone;
    struct TeleportingShooterVars *s;
    TeleportingShooterUpdateData *p;
    s32 *t;
    s32 i;
    s32 j;
    s32 k;
    s32 level;
    s32 rate;
    f32 x;
    f32 damage;

    s = obj->pvar;
    if (progress_flags_us[obj->mission + level_current_us * 16] & 0x80) {
        moby_remove_us(obj);
        return;
    }
    if (s->unk_C9 != 31) {
        for (i = 0; i < 5; i++) {
            if (!((s->unk_C9 >> i) & 1)) {
                if (teleporting_shooter_step_passed(obj, i)) {
                    s->unk_C9 |= 1 << i;
                }
            }
        }
    }
    enemy_find_target(obj, 100.0f, 100.0f, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0);
    if (s->sound == -1) {
        if (((u8)obj->mode_flags ^ 1) & 1) {
            s->sound = class_sound_play(0, 4, obj, 0x1666);
        }
    } else if (obj->mode_flags & 1) {
        sound_stop_us(s->sound);
        s->sound = -1;
    }
    for (j = 0; j < 4; j++) {
        if (point_in_cuboid_us(hero_position_us, nodes_0035F6E0(s)[j], 0)) {
            s->unk_CB |= 1 << j;
        }
    }
    switch (obj->state) {
    case 0:
        k = -1;
        if (obj->mode_flags & 2) {
            return;
        }
        if (s->map_path_index != k && *map_path_table_daxx_us[s->map_path_index] >= 2) {
            u8 *n = (u8 *)map_path_table_daxx_us[s->map_path_index];
            x = vec_distance_us(n + 0x10, n + 0x20);
            s->unk_A4 = 0.0f;
            s->unk_A8 = s->unk_A0 * NTSC_FRAME_TIME / x;
            spline_sample_map_path(s->map_path_index, 0, &obj->position, &obj->rotation, 0, s->unk_A4);
        } else {
            s->unk_A8 = s->unk_A0 / 60.0f;
        }
        moby_set_state(obj, 1, -1);
        s->unk_B0 = 1.0f;
        s->unk_B4 = -0.4f;
        s->unk_B8 = -1.0f;
        s->unk_BC = 60;
        s->unk_CB = 0;
        obj->class_byte = 0;
        s->unk_C9 = 0;
        obj->scale = obj->pclass->scale * 0.5f;
        obj->draw_dist = 128;
        s->bone = 0;
        obj->mode_flags &= 0xBFFF;
        s->sound = -1;
        obj->collision = 0;
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(obj, 1);
        break;
    case 1:
        if (hero_ground_moby_us != 0 && hero_ground_moby_us->oclass == 0x1626) {
            break;
        }
        if ((s->unk_C9 >> (s8)s->counter) & 1) {
            s->counter++;
            obj->rotation.z = fast_atan2_us(s->target_info.position.x - obj->position.x,
                                                 s->target_info.position.y - obj->position.y);
            s->unk_A4 = 0.0f;
            s->timer = 60;
            s->unk_CE = 2;
            s->sound = class_sound_play(0, 4, obj, 0x1666);
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(obj)) {
            class_sound_play(2, 0, obj, 0x1666);
        }
        if (timer_tick_short_us(&s->timer)) {
            moby_set_state(obj, 3, -1);
        } else {
            draw_callback_add(teleport_flash_draw_us, obj);
        }
        break;
    case 3:
        teleporting_shooter_face_target_us(obj);
        if ((s->unk_C9 >> (s8)s->counter) & 1) {
            s->counter++;
            s->timer = 60;
            moby_set_state(obj, 4, -1);
        }
        break;
    case 4:
        teleporting_shooter_face_target_us(obj);
        timer_tick_short_us(&s->timer);
        if (s->timer >= 6) {
            break;
        }
        x = obj->scale;
        x *= 0.0009765625f;
        bone = s->bone;
        moby_pose_chain_us(obj, 1, &bone, mat);
        vec_scale_us(&a, &mat[3], x);
        b = a;
        x = 3 - s->timer / 2;
        x *= 0.8f;
        x += 1.5f;
        x *= rand_range_us(0.9f, 1.1f);
        vec_jitter_us((f32 *)&b, 0.3f);
        {
            u8 *f = particle_spawn_on_moby(&b, obj, 0x30204080, -1, 0, x * 210000.0f, 0.0f, 10, 0, -1,
                                      0.92f, rand_below_us(2) ? 0xD0 : 0x30, 0);
            if (f != 0) {
                f[2] = *teleporting_shooter_glow_texture_us;
            }
        }
        if (s->timer != 0) {
            break;
        }
        vec_rotate_by_matrix_us(&a, &a, obj->matrix);
        vec_add_ab(&a, &a, &obj->position);
        vec_sub_ab(&c, &obj->position, &s->target_info.position);
        vec3_cross_us(&c, &c, &obj->matrix[2]);
        vec_set_length_us(&c, &c, s->unk_B0 * 4.0f);
        vec_add_ba(&c, &s->target_info.position, &c);
        vec_jitter_us((f32 *)&c, 0.5f);
        p = teleporting_shooter_find_target(obj, &c);
        if (p != 0) {
            s->unk_B8 = c.z = p->unk_18 + 0.2f;
        } else if (s->unk_B8 > 0.0f) {
            c.z = s->unk_B8;
        }
        damage = 12.0f;
        if (challenge_mode_active()) {
            damage = challenge_damage_scales_daxx_us[D_001D545C_sda_0035E4B8] * damage;
        }
        lobbed_shot_spawn(obj, &a, &c, (s32)p, 60, 0, damage);
        class_sound_play(1, 0, obj, 0x1666);
        s->unk_B0 += s->unk_B4;
        if (s->unk_B0 > 1.0f) {
            s->unk_B0 = 1.0f;
            s->unk_B4 = -s->unk_B4;
        } else if (s->unk_B0 < -1.0f) {
            s->unk_B0 = -1.0f;
            s->unk_B4 = -s->unk_B4;
        }
        if ((s->unk_CB >> ((s8)s->counter - 2)) & 1) {
            s32 n = ((s8)s->counter - 1) * 4;
            if (*(s32 *)((u8 *)nodes_0035F6E0(s) + n) >= 0) {
                moby_set_state(obj, 3, -1);
            } else {
                s->timer = 60;
                s->unk_CE = 1;
                moby_set_state(obj, 8, -1);
            }
            break;
        }
        s->bone ^= 1;
        level = ((AreaDeathEntry *)area_deaths_us)[level_current_us].unk_00;
        rate = 100;
        if (level >= 6) {
            rate = 75;
        } else if (level >= 11) {
            rate = 50;
        } else if (level >= 26) {
            rate = 25;
        } else if (level >= 2) {
            rate = 95 - (level - 2) * 10;
        }
        s->unk_CC = 1;
        s->timer = 6000 / rate;
        break;
    case 5:
    case 6:
    case 7:
        break;
    case 8:
        if (moby_state_entered(obj)) {
            class_sound_play(2, 0, obj, 0x1666);
        }
        if (timer_tick_short_us(&s->timer)) {
            if (s->sound != -1) {
                sound_stop_us(s->sound);
            }
            moby_remove_us(obj);
            return;
        }
        draw_callback_add(teleport_flash_draw_us, obj);
        break;
    }
    if (obj->state >= 3 && obj->state <= 6 && s->map_path_index != -1) {
        f32 end;
        k = s->map_path_index;
        s->unk_A4 += s->unk_A8;
        end = (f32)(*map_path_table_daxx_us[k] - 1);
        if (s->unk_A4 < end) {
            spline_sample_map_path(k, 0, &obj->position, &a, 0, s->unk_A4);
        } else {
            s->unk_A4 = end;
            t = map_path_table_daxx_us[k];
            *(vu0_q *)&obj->position = ((vu0_q *)t)[*t];
        }
    }
    if (((u8)obj->mode_flags ^ 1) & 1) {
        thruster_flames_spawn(obj);
    }
}
/* localdecomp:end func_L05_0035E4B8 */
