#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemy.h"

typedef struct {
    u8 unk_00[0x30];
    f32 unk_30;
    u8 unk_34[0x10];
    u8 unk_44;
    u8 unk_45[0x57];
    f32 unk_9C;
    u8 unk_A0[8];
    s32 unk_A8;
    u8 unk_AC[0x44];
    s32 unk_F0;
    u8 unk_F4[0x1C];
    f32 unk_110[4];
    u8 unk_120[0x40];
    f32 hit_block[4];
    u8 unk_170[0xB0];
    f32 unk_220[4];
    u8 unk_230[4];
    s16 unk_234;
    u8 unk_236[0x9A];
    s32 unk_2D0;
    s32 unk_2D4;
    u8 unk_2D8[4];
    s32 unk_2DC;
    s32 unk_2E0;
    s32 unk_2E4;
    s32 unk_2E8;
    s32 unk_2EC;
    s32 unk_2F0;
    s32 unk_2F4;
    u8 unk_2F8[4];
    s32 unk_2FC;
    f32 point[4];
    f32 unk_310[4];
    s32 unk_320;
    u8 unk_324[4];
    s32 unk_328;
    s32 unk_32C;
} BattleDroneVars;
extern u8 *D_L14_001DF71C_0035D120;

/* localdecomp:start func_L14_0035D120 */
#include "vu0.h"


__asm__(".extern D_L14_001DF71C_0035D120, 16");
extern s32 D_L14_001DF240_0035D120;
extern u8 *D_L14_0021DF80_0035D120[];
extern u8 D_L14_001D66B0_0035D120;

extern s32 battledrone_perceive(u8*a0);
extern void battledrone_release_reserve(u8*a0);
extern s32 battledrone_has_clear_shot(struct Moby *);
extern void battledrone_tick(struct Moby *);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_killed_default(void *);
extern s32 crate_debris_spawn_us(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 func_L01_0032FE90_0035D120(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void moby_sounds_stop(void *, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void walker_step_facing_point(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 enemy_streak_shot_spawn_us(void *, f32, void *, void *, s32);
extern s32 moby_state_entered(void *);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern void walker_set_path(void *, void *, s32, s32);

/* Per-frame update of the battle drone. The mode reacts to seeing or losing a target, hits and
   release from reserve; the state then runs the behavior: idling, walking to a point or along a
   path, wandering around its spot and shooting at the target when it has a clear line. */
void battledrone_update_us(struct Moby *m) {
    BattleDroneVars *v = m->pvar;
    vu0_v4 p90;
    vu0_v4 pA0;

    if (battledrone_perceive(m)) {
        moby_remove_us(m);
        return;
    }
    switch (m->behavior) {
    case 0:
        if (v->unk_234 == 1 && timer_tick_us(&v->unk_2DC)) {
            moby_set_state(m, 3, 2);
            if (v->unk_2E8 != -1) {
                moby_set_state(m, 6, -1);
                if (v->unk_2F0 != 0 && m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
            } else {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
                moby_set_state(m, 4, -1);
            }
            break;
        }
        if (v->unk_2E0 != 0 && timer_tick_us(&v->unk_2DC)) {
            v->unk_2E0 = 0;
            if (v->unk_2D4 < 300) {
                v->unk_2D4 = rand_int_us(0x1E0, 600);
            }
        }
        break;
    case 1:
        if (v->unk_234 == 1) {
            moby_set_state(m, 3, 2);
            if (v->unk_2E8 != -1) {
                moby_set_state(m, 6, -1);
                if (v->unk_2F0 != 0 && m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
            } else {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
                moby_set_state(m, 4, -1);
            }
        }
        break;
    case 2:
        if (v->unk_234 != 1) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 10);
            }
            moby_set_state(m, 2, 1);
            v->unk_2D4 = rand_int_us(0x244, 600);
        }
        break;
    case 3: {
        s32 r = enemy_knockback_update(m, v->hit_block);
        s32 s0;
        if ((r & 1) || v->unk_30 <= 0.0f) {
            moby_killed_default(m);
            battledrone_release_reserve(m);
            crate_debris_spawn_us(m, 0x7FFF, &D_L14_001D66B0_0035D120, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            moby_play_sound_us(0xE, 0, m);
            func_L01_0032FE90_0035D120(&m->position.x, 0, 3, 3, 3, 5, 3, 0, 0.85f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(m);
            return;
        }
        if (r & 2) {
            if (v->unk_234 == 1) {
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 10);
                }
                s0 = v->unk_2E8;
                if (s0 != -1) {
                    moby_set_state(m, 6, 2);
                    if (v->unk_2F0 != 0 && m->cur_seq != 5) {
                        moby_anim_blend_us(m, 5, 0, 7);
                    }
                } else {
                    moby_set_state(m, 4, 2);
                    if (m->cur_seq != 5) {
                        moby_anim_blend_us(m, 5, 0, 10);
                    }
                    if (v->unk_2EC != s0) {
                        if (m->cur_seq != 5) {
                            moby_anim_blend_us(m, 5, 0, 10);
                        }
                        moby_set_state(m, 7, 2);
                    }
                }
            } else {
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 10);
                }
                moby_set_state(m, 2, 1);
                v->unk_2D4 = rand_int_us(0x244, 600);
            }
        }
        break;
    }
    case 7:
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        if (v->unk_32C != 0) {
            v->unk_328 = 0;
            moby_set_state(m, 3, 2);
            if (v->unk_2E8 != -1) {
                moby_set_state(m, 6, -1);
                if (v->unk_2F0 != 0 && m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
            } else {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
                moby_set_state(m, 4, -1);
            }
            teleport_fade_start(m, &m->position.x, &m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
        }
        break;
    case 5:
        if (v->unk_2D0 == 2) {
            moby_set_state(m, 1, 0);
        } else {
            f32 h = raycast_down_height_us(&m->position.x, 0, m, 1.0f);
            if (h > 0.0f) {
                m->position.z = h;
            }
        }
        break;
    }

    switch (m->state) {
    case 1:
    case 5:
    case 9:
        break;
    case 2:
        if (m->prev_seq == 0 && rand_below_us(100) == 0) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
        }
        if (m->prev_seq == 1 && (m->anim_flags & 2) && m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        break;
    case 10:
        if (D_L14_001DF240_0035D120 >= 3) {
            u8 *e = D_L14_001DF71C_0035D120 + (v->unk_320 << 8);
            struct DamageRecord *q = moby_damage_record_us(e);
            if (e == 0 || e[0x20] == 0xFE || e[0x20] == 0xFD || q->health <= 0.0f) {
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, &m->position.x, &m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
            }
        }
        break;
    case 3:
        if (v->unk_2E4 == 2) {
            walker_step_facing_point(m, v->unk_220);
        } else {
            walker_turn_towards(m, fast_atan2_us(v->unk_220[0] - m->position.x, v->unk_220[1] - m->position.y));
        }
        if (vec_distance_xy_us(&m->position.x, v->unk_220) < 10.0f) {
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 10);
            }
            moby_set_state(m, 4, -1);
        }
        break;
    case 6: {
        u8 *tp = D_L14_0021DF80_0035D120[v->unk_2E8];
        walker_follow_path_by_index(m, v->unk_2E8);
        if (vec_distance_xy_us(&m->position.x, tp + (*(s32 *)tp << 4)) < (f32)v->unk_2E4 * 0.5f) {
            s32 five = 5;
            moby_set_state(m, 4, -1);
            if (m->cur_seq != five) {
                moby_anim_blend_us(m, 5, 0, 10);
            }
            if (v->unk_2EC != -1) {
                if (m->cur_seq != five) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 7, -1);
            }
        }
        if (m->prev_seq == 5) {
            v->unk_A8 |= 0x10;
            walker_turn_towards(m, fast_atan2_us(v->unk_220[0] - m->position.x, v->unk_220[1] - m->position.y));
            if (battledrone_has_clear_shot(m) && m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 2);
            }
        }
        if (m->prev_seq == 6) {
            v->unk_A8 |= 0x10;
            walker_turn_towards(m, fast_atan2_us(v->unk_220[0] - m->position.x, v->unk_220[1] - m->position.y));
            if (anim_frame_reached_us(m, 1.0f)) {
                moby_point_position_us(m, 0, &p90);
                vec_sub_ab(&pA0, v->unk_220, &p90);
                vec_set_length_us(&pA0, &pA0, 0.25f);
                enemy_streak_shot_spawn_us(m, (f32)v->unk_44, &pA0, &p90, 0);
            }
            if ((m->anim_flags & 2) && m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 2);
            }
        }
        break;
    }
    case 4:
        if (moby_state_entered(m)) {
            f32 h, k;
            *(vu0_q *)v->unk_310 = *(vu0_q *)&m->position;
            h = rand_angle_us();
            k = rand_range_us(2.0f, 2.5f);
            qzero(v->point);
            v->point[0] = fast_cos_us(h) * k;
            v->point[1] = fast_sin_us(h) * k;
            vec_add_ab(v->point, v->unk_310, v->point);
            walker_set_params(m, 0.0013888889f, 0.025000002f, 0.0069813174f, 0.20943953f);
        }
        {
            f32 h;
            walker_turn_towards(m, fast_atan2_us(v->unk_220[0] - m->position.x, v->unk_220[1] - m->position.y));
            h = raycast_down_height_us(&m->position.x, 0, 0, 0.5f);
            if (h < m->position.z) {
                moby_offset_along_gravity(m, v->unk_110, v->unk_110, v->unk_9C);
                if (m->position.z < h) {
                    m->position.z = h;
                }
            }
        }
        v->unk_A8 |= 0x10;
        walker_step_facing_point(m, v->point);
        if (vec_distance_xy_us(&m->position.x, v->point) < 0.5f || v->unk_F0 >= 20) {
            f32 h, k;
            h = rand_angle_us();
            k = rand_range_us(2.0f, 2.5f);
            qzero(v->point);
            v->point[0] = fast_cos_us(h) * k;
            v->point[1] = fast_sin_us(h) * k;
            vec_add_ab(v->point, v->unk_310, v->point);
        }
        if (battledrone_has_clear_shot(m) && timer_tick_us(&v->unk_2FC) && m->prev_seq == 5) {
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 3);
            }
        } else if (m->prev_seq != 6 && m->cur_seq != 6 && m->cur_seq != 5) {
            moby_anim_blend_us(m, 5, 0, 3);
        }
        if (anim_frame_reached_us(m, 1.0f) && m->prev_seq == 6) {
            moby_point_position_us(m, 0, &p90);
            vec_sub_ba(&pA0, v->unk_220, &p90);
            vec_set_length_us(&pA0, &pA0, 0.25f);
            enemy_streak_shot_spawn_us(m, (f32)v->unk_44, &pA0, &p90, 0);
            v->unk_2FC = 120;
        }
        if (anim_frame_reached_us(m, 25.0f) && m->prev_seq == 6) {
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 5);
            }
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 11:
        if (m->anim_flags & 2) {
            moby_set_state(m, 4, -1);
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 6);
            }
            v->unk_2FC = 120;
        }
        break;
    case 7: {
        f32 h;
        walker_turn_towards(m, fast_atan2_us(v->unk_220[0] - m->position.x, v->unk_220[1] - m->position.y));
        h = raycast_down_height_us(&m->position.x, 0, 0, 0.5f);
        moby_offset_along_gravity(m, v->unk_110, v->unk_110, v->unk_9C);
        if (m->position.z < h) {
            m->position.z = h;
        }
        if (battledrone_has_clear_shot(m) && timer_tick_us(&v->unk_2FC)) {
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 3);
            }
        } else if (m->cur_seq != 5) {
            moby_anim_blend_us(m, 5, 0, 3);
        }
        if (anim_frame_reached_us(m, 3.5f) && m->prev_seq == 6) {
            moby_point_position_us(m, 0, &p90);
            vec_sub_ab(&pA0, v->unk_220, &p90);
            vec_set_length_us(&pA0, &pA0, 0.25f);
            enemy_streak_shot_spawn_us(m, (f32)v->unk_44, &pA0, &p90, 0);
        }
        if ((m->anim_flags & 2) && m->prev_seq == 6) {
            u8 *p;
            f32 d1, d2;
            v->unk_2FC = 60;
            moby_set_state(m, 8, -1);
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 10);
            }
            p = D_L14_0021DF80_0035D120[v->unk_2EC];
            d1 = vec_distance_xy_us(&m->position.x, p + 0x10);
            d2 = vec_distance_xy_us(&m->position.x, p + (*(s32 *)p << 4));
            if (d2 < d1) {
                walker_set_path(m, D_L14_0021DF80_0035D120[v->unk_2EC], 0, *(s32 *)p - 1);
            } else {
                walker_set_path(m, D_L14_0021DF80_0035D120[v->unk_2EC], *(s32 *)p - 1, 0);
            }
            if (v->unk_2F4 != 0) {
                moby_set_state(m, 8, -1);
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 7);
                }
            }
        }
        break;
    }
    case 8:
        if (walker_follow_path_by_index(m, v->unk_2EC)) {
            moby_set_state(m, 7, -1);
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 10);
            }
        }
        if (m->prev_seq == 5) {
            v->unk_A8 |= 0x10;
            walker_turn_towards(m, fast_atan2_us(v->unk_220[0] - m->position.x, v->unk_220[1] - m->position.y));
            if ((anim_frame_reached_us(m, 1.0f) || anim_frame_reached_us(m, 10.0f) || anim_frame_reached_us(m, 20.0f)) && battledrone_has_clear_shot(m)) {
                moby_point_position_us(m, 0, &p90);
                vec_sub_ab(&pA0, v->unk_220, &p90);
                vec_set_length_us(&pA0, &pA0, 0.25f);
                enemy_streak_shot_spawn_us(m, (f32)v->unk_44, &pA0, &p90, 0);
            }
        }
        break;
    }
    battledrone_tick(m);
}
/* localdecomp:end func_L14_0035D120 */
