#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

extern s32 D_L23_001DE0D8_003A2CA8;
extern s32 D_L23_001DE0DC_003A2CA8;
extern f32 D_L23_001DE0E0_003A2CA8;

/* localdecomp:start func_L23_003A2CA8 */
#include "common.h"
#include "vu0.h"


extern struct Hero hero_us;
extern s32 hero_moby[];
extern s32 frame_counter_holostar;
extern struct Moby *holostar_boss_moby;
extern u8 *D_L23_001DE2D0_3A4460;
__asm__(".extern D_L23_001DE2D0_3A4460, 4");
extern f32 wave_enemy_fire_anim_frame_us;
__asm__(".extern D_L23_001DE070, 4");
extern f32 wave_enemy_walk_speed_us;
__asm__(".extern D_L23_001DE074, 4");
extern f32 D_L23_001DE078_003A2CA8;
__asm__(".extern D_L23_001DE078_003A2CA8, 4");
extern f32 D_L23_001DE07C_003A2CA8;
__asm__(".extern D_L23_001DE07C_003A2CA8, 4");
extern f32 D_L23_001DE080_003A2CA8;
__asm__(".extern D_L23_001DE080_003A2CA8, 4");
extern f32 D_L23_001DE084_003A2CA8;
__asm__(".extern D_L23_001DE084_003A2CA8, 4");
extern f32 D_L23_001DE088_003A2CA8;
__asm__(".extern D_L23_001DE088_003A2CA8, 4");
extern f32 D_L23_001DE08C_003A2CA8;
__asm__(".extern D_L23_001DE08C_003A2CA8, 4");
extern f32 D_L23_001DE090_003A2CA8;
__asm__(".extern D_L23_001DE090_003A2CA8, 4");
extern f32 D_L23_001DE094_003A2CA8;
__asm__(".extern D_L23_001DE094_003A2CA8, 4");
extern f32 D_L23_001DE098_003A2CA8;
__asm__(".extern D_L23_001DE098_003A2CA8, 4");
extern f32 wave_spawn_hero_distance_min_us;
__asm__(".extern D_L23_001DE0B0, 4");
extern f32 wave_spawn_front_distance_min_us;
__asm__(".extern D_L23_001DE0B4, 4");
extern s32 D_L23_001DE0D0_003A2CA8;
__asm__(".extern D_L23_001DE0D0_003A2CA8, 4");
__asm__(".extern D_L23_001DE0D8_003A2CA8, 4");
__asm__(".extern D_L23_001DE0DC_003A2CA8, 4");
__asm__(".extern D_L23_001DE0E0_003A2CA8, 4");
extern s32 wave_enemy_alive_count_us;
__asm__(".extern D_L23_001DE0D4, 4");
extern s32 D_L23_001DE0E4_003A2CA8;
__asm__(".extern D_L23_001DE0E4_003A2CA8, 4");
extern s32 D_L23_001DE0E8_003A2CA8;
__asm__(".extern D_L23_001DE0E8_003A2CA8, 4");
extern struct AreaTable *area_table_holostar_us;
__asm__(".extern D_L23_001DEDCC, 16");
extern WaveSpawnCuboid *cuboid_array_holostar_us;
__asm__(".extern D_L23_001DF2C0, 16");
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern s32 moby_group_count_holostar_us;
__asm__(".extern D_L23_001DF218, 16");
extern u16 *moby_groups_holostar_us[];
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern void StepAngleTowardTarget(f32 *, s32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void wave_enemy_die(void *);
extern void wave_enemy_walk(u8 *, f32 *, f32, f32);
extern void wave_enemy_fire(void *, void *);
extern void wave_enemy_post_update(void *);
extern void wave_enemy_upkeep(u8 *);


/* Update of the fight's walking enemy: wanders, approaches, circles, surrounds and shoots at the
   hero, reacts to knockback, and after dying waits for the wave to respawn it at a free point
   away from the hero. */
void wave_enemy_update_us(struct Moby *m)
{
    struct WaveEnemyVars *v;
    s32 r;
    f32 d;
    f32 range;
    s32 ok;
    s32 keep;
    s32 start;
    WaveSpawnPath *path;
    WaveSpawnCuboid *node;
    u16 *p;
    struct Moby *o;
    s32 id;
    f32 t[4];
    vu0_q b[2];
    f32 a;
    f32 ang;

    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    v = m->pvar;
    wave_enemy_upkeep(m);
    switch (m->behavior) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (moby_substate_entered(m) != 0) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
        }
        break;
    }
    switch (m->state) {
    case 1:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0x14);
            }
        }
        if (v->timer == 0) {
            v->heading = rand_range_us(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
            v->timer = rand_int_us(0x3C, 240);
        }
        if (!(((WaveEnemyUpdateVars *)holostar_boss_moby->pvar)->unk_30 <= 0.0f) && v->unk_24C != 0) {
            if ((frame_counter_holostar & 0x3F) == (((s32)m >> 8) & 0x3F)) {
                *(vu0_q *)&v->target = *(vu0_q *)&hero_us.pos;
                v->heading = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
            }
            wave_enemy_walk(m, &v->target.x, v->heading, wave_enemy_walk_speed_us);
        } else {
            wave_enemy_walk(m, &v->target.x, v->heading, wave_enemy_walk_speed_us);
        }
        {
            f32 dist = dist2_xy(&m->position, &hero_us.pos);
            if (!(((WaveEnemyUpdateVars *)holostar_boss_moby->pvar)->unk_30 <= 0.0f) && dist < D_L23_001DE080_003A2CA8) {
                moby_set_state(m, 2, 1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0x14);
            }
            v->unk_250 = hero_moby[0];
        }
        if ((frame_counter_holostar & 0x1F) == (((s32)m >> 8) & 0x1F)) {
            *(vu0_q *)&v->target = *(vu0_q *)&hero_us.pos;
            v->heading = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
            t[0] = fast_cos_us(v->heading) * (D_L23_001DE094_003A2CA8 - 1.0f);
            t[1] = fast_sin_us(v->heading) * (D_L23_001DE094_003A2CA8 - 1.0f);
            t[2] = 0;
            vec_sub_ab(&v->target.x, &v->target.x, t);
        }
        wave_enemy_walk(m, &v->target.x, v->heading, D_L23_001DE078_003A2CA8);
        moby_set_state(m, 3, 2);
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0xA);
            }
        }
        if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7)) {
            v->target.x = fast_cos_us(hero_us.rot.z + v->unk_244) * D_L23_001DE084_003A2CA8;
            v->target.y = fast_sin_us(hero_us.rot.z + v->unk_244) * D_L23_001DE084_003A2CA8;
            v->target.z = 0;
            vec_add_ab(&v->target.x, &v->target.x, &hero_us.pos);
            v->heading = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        }
        wave_enemy_walk(m, &v->target.x, v->heading, D_L23_001DE07C_003A2CA8);
        {
            f32 dist;

            dist = dist2_xy(&m->position, &hero_us.pos);
            if (dist < D_L23_001DE090_003A2CA8) {
                moby_set_state(m, 4, -1);
            } else if (D_L23_001DE098_003A2CA8 < dist) {
                moby_set_state(m, 2, 1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0xA);
            }
        }
        if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7)) {
            *(vu0_q *)&v->target = *(vu0_q *)&hero_us.pos;
            v->heading = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
            t[0] = fast_cos_us(v->heading) * D_L23_001DE094_003A2CA8;
            t[1] = fast_sin_us(v->heading) * D_L23_001DE094_003A2CA8;
            t[2] = 0;
            vec_sub_ab(&v->target.x, &v->target.x, t);
        }
        wave_enemy_walk(m, &v->target.x, v->heading, wave_enemy_walk_speed_us);
        {
            f32 dist;

            dist = dist2_xy(&m->position, &hero_us.pos);
            if (D_L23_001DE098_003A2CA8 < dist) {
                moby_set_state(m, 2, 1);
            } else if (D_L23_001DE090_003A2CA8 < dist) {
                moby_set_state(m, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 0xA);
            }
        }
        keep = 0;
        d = dist2_xy(&m->position, &hero_us.pos);
        if (D_L23_001DE0D0_003A2CA8 < 9 && d < D_L23_001DE098_003A2CA8 && D_L23_001DE088_003A2CA8 < d) {
            if (angle_between_us(m->rotation.z, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y)) < 0.5235988f) {
                keep = 1;
            }
        }
        if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7)) {
            a = fast_atan2_us(m->position.x - hero_us.pos.x, m->position.y - hero_us.pos.y);
            StepAngleTowardTarget(&a, 0, hero_us.rot.z + v->unk_244, DEG_TO_RAD(20.0f));
            v->target.x = fast_cos_us(a) * D_L23_001DE08C_003A2CA8;
            v->target.y = fast_sin_us(a) * D_L23_001DE08C_003A2CA8;
            v->target.z = 0;
            vec_add_ab(&v->target.x, &v->target.x, &hero_us.pos);
            v->heading = fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y);
        }
        wave_enemy_walk(m, &v->target.x, v->heading, wave_enemy_walk_speed_us);
        if (keep == 0) {
            if (1.0f < D_L23_001DE0E0_003A2CA8 && d < D_L23_001DE088_003A2CA8) {
                moby_set_state(m, 5, -1);
            } else {
                moby_set_state(m, 2, 1);
            }
        }
        if (anim_frame_reached_us(m, wave_enemy_fire_anim_frame_us) != 0) {
            b[0] = *(vu0_q *)&hero_us.pos;
            b[1] = *(vu0_q *)&hero_us.pickup_point;
            math_lerp_vec4_us(t, &b[0], &b[1], rand_range_us(0.4f, 1.2f));
            wave_enemy_fire(m, t);
        }
        break;
    case 6:
        r = enemy_knockback_update(m, &v->reaction);
        if (r & 1) {
            wave_enemy_die(m);
        } else if (r & 2) {
            moby_set_state(m, 2, 1);
        }
        wave_enemy_walk(m, (f32 *)&m->position, m->rotation.z, D_L23_001DE07C_003A2CA8);
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            wave_enemy_alive_count_us = wave_enemy_alive_count_us - 1 < 0 ? 0 : wave_enemy_alive_count_us - 1;
        }
        if (wave_enemy_alive_count_us < D_L23_001DE0DC_003A2CA8 && D_L23_001DE0D8_003A2CA8 != 0 && D_L23_001DE0E8_003A2CA8 <= frame_counter_holostar) {
            if (D_L23_001DE0E0_003A2CA8 <= 1.0f) {
                D_L23_001DE0E8_003A2CA8 = frame_counter_holostar + 0x3C;
            }
            v->unk_24C = 1.0f <= D_L23_001DE0E0_003A2CA8;
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        path = &((WaveSpawnPath *)&area_table_holostar_us->paths)[v->path_index2];
        start = D_L23_001DE0E4_003A2CA8;
        do {
            id = path->ids[D_L23_001DE0E4_003A2CA8];
            node = &cuboid_array_holostar_us[id];
            D_L23_001DE0E4_003A2CA8++;
            if (D_L23_001DE0E4_003A2CA8 >= path->count) {
                D_L23_001DE0E4_003A2CA8 = 0;
            }
            ok = 1;
            range = dist2_xy(&node->pos, &hero_us.pos);
            if (range < wave_spawn_hero_distance_min_us) {
                ok = 0;
            }
            ang = fast_atan2_us(node->pos.v[0] - hero_us.pos.x, node->pos.v[1] - hero_us.pos.y);
            if (range < wave_spawn_front_distance_min_us) {
                if (fabs_asm(angle_sub_us(hero_us.rot.z, ang)) < 0.785398f) {
                    ok = 0;
                }
            }
            p = moby_groups_holostar_us[m->group];
            while (m->group != 0xFF && m->group <= moby_group_count_holostar_us && p != 0 &&
                   ((s16)p[-1] >= 0 || p == moby_groups_holostar_us[m->group])) {
                o = moby_array_holostar_us + ((*p & 0x7FFF) << 8);
                if (o == 0) {
                    break;
                }
                if (o != m && (o->mode_flags & 1) == 0) {
                    if (point_in_cuboid_us(&o->position, id, 0) != 0) {
                        ok = 0;
                        break;
                    }
                }
                p++;
            }
            if (ok != 0) {
                *(vu0_q *)&v->target = *(vu0_q *)&m->position = *(vu0_q *)&v->unk_2B0 = *(vu0_q *)&node->pos;
                ((EnemyWaveSetView *)&m->position)->v[2] = raycast_down_height_us(&m->position, 0, 0, 0.5f) + v->walker_radius;
                wave_enemy_alive_count_us += 1;
                if (D_L23_001DE0D8_003A2CA8 > 0) {
                    D_L23_001DE0D8_003A2CA8 -= 1;
                }
                v->reaction.flags = 0;
                m->mode_flags &= 0xFFBE;
                m->mode_flags |= m->pclass->mode_flags & 0x1000;
                m->collision = m->pclass->collision;
                moby_set_state(m, 1, 0);
                break;
            }
        } while (D_L23_001DE0E4_003A2CA8 != start);
        break;
    }
    wave_enemy_post_update(m);
}
/* localdecomp:end func_L23_003A2CA8 */
