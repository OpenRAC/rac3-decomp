#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/spline.h"
#include "structs/sound.h"
#include "structs/globals_enemies.h"
#include "structs/enemies_types.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"


/* localdecomp:start func_L01_003A3228 */
#include "vu0.h"
extern u8 story_flags_us[];
extern u8 sound_slots_base_us[];
extern s32 level_current_us;
extern u8 zero_vector_us_l01[8];
extern struct ShapeGroupTable *shape_group_table_veldin_us;
extern u8 *moby_array_base_veldin_us;
extern u8 *level_cuboids_l01_us;
extern u8 *map_path_table_veldin_us[];
extern s32 tyhrranoid_saucer_height_ease_frames_us;
__asm__(".extern D_L01_001DE2F8, 4");
extern s32 tyhrranoid_saucer_common_update(struct Moby *);
extern void tyhrranoid_saucer_remove(struct Moby *, s32);
extern void tyhrranoid_saucer_on_killed(void *);
extern void tyhrranoid_saucer_post_update_us(struct Moby *);
extern u8 *muzzle_flash_spawn(struct Moby *, GatlingVec4 *, GatlingVec4 *, f32);
extern u8 *tyhrranoid_saucer_shot_spawn(struct Moby *, vu0_q *, vu0_q *, int, f32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 timer_tick_us(s32 *);
extern s32 timer_tick_short_us(s32 *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(u8 *, GatlingVec4 *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern struct DamageRecord *moby_damage_record_us(u8 *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
extern f32 cosine_ease_us(f32, f32, f32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_class_change(void *, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void approach_eased_us(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 point_in_shape_group(void *, s32);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_sounds_stop(TyhrranoidSaucerUpdateView *, int);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);


/*
 * Per-frame update of the Tyhrranoid saucer. After the common checks it first picks what to do
 * next from the substate, then runs the current state: following paths, moving between cuboids,
 * dropping the Tyhrranoids it carries and firing shots.
 */
void tyhrranoid_saucer_update_us(struct Moby *m) {
    struct TyhrranoidSaucerVars *pv = (m->pvar);
    s32 color;
    s32 st;
    s32 h;
    s32 flag;
    struct Moby *p;
    struct DamageRecord *r;
    s32 *path;
    f32 d;
    f32 a;
    f32 rr;
    s32 id;
    s32 i;
    u8 *e;
    s32 k;
    vu0_v4 *dst;
    vu0_v4 *pos;
    SaucerDropVtable *t;
    struct SoundSlot *ee;
    s32 *ids;
    s32 j;
    struct MobyClass *o;

    if (tyhrranoid_saucer_common_update(m) != 0) {
        tyhrranoid_saucer_remove(m, 1);
        return;
    }
    if (story_flags_us[0x7C] != 0 && pv->unk_3C4 == 0) {
        if (moby_class_change(m, 0x1F08, 0x18AD) != 0) {
            (m->oclass) = 0x18AD;
            pv->unk_3C4 = 1;
        }
    } else if ((level_current_us == 0xD || level_current_us == 0x10 || level_current_us == 0x1D || level_current_us == 0xC || level_current_us == 0x45) && pv->unk_3C4 == 0 && story_flags_us[0x7C] == 0) {
        pv->unk_3C4 = 1;
        moby_class_change(m, 0x1EDA, 0x18AD);
        (m->oclass) = 0x18AD;
    }
    color = 1;
    if (pv->damage.infected != 0) color = 0x10001;
    if (pv->sound == -1 || (ee = (struct SoundSlot *)(sound_slots_base_us + pv->sound * 0x80), ee->owner != m) || ee->state == 0) {
        pv->sound = moby_play_sound_us(1, 4, m);
    }
    switch ((m->behavior)) {
    case 0:
        if (moby_substate_entered(m) != 0 && pv->timer_2E6 == 0) {
            pv->timer_2E6 = rand_int_us(0, 0x1E);
        }
        if (pv->unk_344 != 0) {
            (m->collision) = 0;
            (m->mode_flags) = ((m->mode_flags) | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
        }
        flag = 0;
        h = pv->unk_39C;
        if (h == -1) {
            flag = 1;
        } else {
            p = moby_array_base_veldin_us + h * 0x100;
            r = moby_damage_record_us(p);
            if (p == 0 || (p->state) == 0xFE || (p->state) == 0xFD || (r != 0 && r->health <= 0.0f)) {
                flag = 1;
            }
        }
        if (pv->group != 0xFF && moby_group_count(pv->group, -1, 1) != 0) {
            flag = 0;
        }
        if (pv->target_info.valid == 1 && timer_tick_short_us((s32 *)&pv->timer_2E6) != 0 && flag != 0) {
            if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, 3);
            if (pv->unk_344 != 0) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xE, -1);
            } else if (pv->map_path_index != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 8, -1);
            } else if (pv->drop_path_index_348 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 9, -1);
            } else if (pv->drop_path_index_34C != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 9, -1);
            } else if (pv->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xA, -1);
            } else if (pv->rec_index != -1 && shape_group_table_veldin_us->recs[pv->rec_index].unk_12 != 0) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xB, -1);
            }
        } else if (pv->unk_2E8 != 0 && pv->timer_2E6 <= 0) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 4, 2);
            pv->unk_2E8 = 0;
            if (pv->timer_2E0 < 300) {
                pv->timer_2E0 = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->target_info.valid == 1) {
            if (pv->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xA, -1);
                if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
            } else if (pv->rec_index != -1 && shape_group_table_veldin_us->recs[pv->rec_index].unk_12 != 0) {
                if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xB, -1);
            } else {
                if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, 3);
            }
        }
        break;
    case 2:
        if (pv->target_info.valid == 1) {
            if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, 3);
        } else if (pv->timer_2E0 == 0) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 1, 0);
        }
        break;
    case 3:
        if (pv->target_info.valid != 1 && moby_substate_entered(m) == 0 && (m->state) != 8) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 5, 2);
            if ((m->cur_seq) != 0) moby_anim_blend_us(m, 0, 0, 10);
            pv->timer_2E0 = rand_int_us(0x244, 0x258);
        }
        break;
    case 4:
        k = enemy_knockback_update(m, &pv->reaction);
        if ((k & 1) || pv->damage.health <= 0.0f) {
            h = pv->sound;
            if (h != -1) {
                struct SoundSlot *e4 = (struct SoundSlot *)(sound_slots_base_us + h * 128);
                if ((u8 *)e4->owner == m && e4->state != 0) {
                    sound_stop_us(h);
                }
            }
            pv->sound = -1;
            moby_play_sound_us(2, 0, m);
            tyhrranoid_saucer_on_killed(m);
            explosion_spawn_us(&m->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            tyhrranoid_saucer_remove((struct Moby *)m, 1);
            return;
        }
        if (k & 2) {
            if (pv->target_info.valid == 1) {
                if (pv->unk_314 == -1) {
                    if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                    moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, 3);
                } else if (pv->rec_index != -1 && shape_group_table_veldin_us->recs[pv->rec_index].unk_12 != 0) {
                    if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                    moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xB, -1);
                } else {
                    moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xA, -1);
                    if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                }
            } else {
                if ((m->cur_seq) != 0) moby_anim_blend_us(m, 0, 0, 10);
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 4, 2);
                pv->timer_2E0 = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    switch ((m->state)) {
    case 1:
        walker_step_in_place_yaw(m, (m->rotation.z));
        k = (m->anim_flags);
        k &= 2;
        if (k && (pv->unk_310 == 0 || pv->path_index != -1)) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 2, -1);
            if ((m->cur_seq) != 0) moby_anim_blend_us(m, 0, 0, 10);
            if (pv->path_index != -1) {
                path = (s32 *)map_path_table_veldin_us[pv->path_index];
                d = vec_distance_xy_us(&m->position, ((SplinePath *) path)->points);
                if (vec_distance_xy_us(&m->position, (u8 *)path + *path * 0x10) < d) {
                    walker_set_path(m, path, 0, *path - 1);
                } else {
                    walker_set_path(m, path, *path - 1, 0);
                }
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            pv->walker.flags |= 0x400;
            walker_set_params(m, 0.00166666671f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (walker_follow_path_by_index(m, pv->path_index) != 0) {
            if ((m->cur_seq) != 1) moby_anim_blend_us(m, 1, 0, 15);
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 1, -1);
        }
        break;
    case 2:
        k = moby_state_entered(m);
        dst = &pv->point4;
        if (k != 0) {
            a = rand_angle_us();
            rr = rand_range_us(9.0f, 11.0f);
            qzero(&pv->point4);
            pv->point4.x = fast_cos_us(a) * rr;
            pv->point4.y = fast_sin_us(a) * rr;
            vec_add_ab(&pv->point4, &pv->point4, &pv->point2);
            if (pv->zone_304 != -1 && point_in_shape_group(dst, pv->zone_304) == 0) {
                pv->point4 = pv->point2;
            }
            pv->timer_30C = rand_int_us(0x2BC, 0x33E);
            walker_set_params(m, 0.000833333354f, 0.0666666701f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step(m, dst, (m->rotation.z));
        angle_approach(&m->rotation.z, fast_atan2_us(pv->point4.x - (m->position.x), pv->point4.y - (m->position.y)),
            &pv->goal, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, 0);
        if (pv->unk_398 >= 0.0f) {
            approach_eased_us(&m->position.z, &pv->goal, raycast_down_height_us(&m->position, 0, 0, 0.5f) + pv->unk_398,
                DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (vec_distance_xy_us(&m->position, dst) < 0.75f) {
            a = rand_angle_us();
            rr = rand_range_us(9.0f, 11.0f);
            qzero(&pv->point4);
            pv->point4.x = fast_cos_us(a) * rr;
            pv->point4.y = fast_sin_us(a) * rr;
            vec_add_ab(&pv->point4, &pv->point4, &pv->point2);
            if (pv->zone_304 != -1 && point_in_shape_group(dst, pv->zone_304) == 0) {
                pv->point4 = pv->point2;
            }
        }
        if (timer_tick_us(&pv->timer_30C) != 0) {
            if ((m->cur_seq) != 1) moby_anim_blend_us(m, 1, 0, 15);
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(m, &pv->point2);
        if (vec_distance_xy_us(&m->position, &pv->point2) < 0.75f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 1, -1);
            if ((m->cur_seq) != 1) moby_anim_blend_us(m, 1, 0, 10);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00499999989f, pv->unk_390 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            path = (s32 *)map_path_table_veldin_us[pv->map_path_index];
            d = vec_distance_xy_us(&m->position, ((SplinePath *) path)->points);
            if (vec_distance_xy_us(&m->position, (u8 *)path + *path * 0x10) < d) {
                walker_set_path(m, path, 0, 0);
            } else {
                walker_set_path(m, path, *path - 1, 0);
            }
            pv->walker.flags |= 0x400;
        }
        if (walker_follow_path_by_index(m, pv->map_path_index) != 0 || vec_distance_xy_us(&m->position, &pv->target_info.position) < 5.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, -1);
            if (pv->path_index != -1) moby_set_state((TyhrranoidSaucerUpdateView *)m, 3, 1);
            if (pv->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xA, -1);
            } else if (pv->rec_index != -1 && shape_group_table_veldin_us->recs[pv->rec_index].unk_12 != 0) {
                if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xB, -1);
            }
            pv->walker.flags &= ~0x400;
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, (DEG_TO_RAD(1600.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
            *(vu0_q *)&pv->point3 = *(vu0_q *)&((Cuboid *)(level_cuboids_l01_us + (shape_group_table_veldin_us->recs[pv->rec_index].list[0] << 7)))->position;
            for (i = 0; i < shape_group_table_veldin_us->recs[pv->rec_index].unk_12; i++) {
                e = level_cuboids_l01_us + shape_group_table_veldin_us->recs[pv->rec_index].list[i] * 0x80;
                d = vec_distance_xy_us(e + 0x30, &pv->target_info.position);
                if ((vec_distance_xy_us(&pv->point3, &pv->target_info.position) < d || vec_distance_xy_us(&m->position, &pv->point3) < 2.0f)
                    && 2.0f < vec_distance_xy_us(&m->position, e + 0x30)) {
                    *(vu0_q *)&pv->point3 = *(vu0_q *)&((Cuboid *)e)->position;
                }
            }
        }
        if (pv->unk_398 >= 0.0f) {
            approach_eased_us(&m->position.z, &pv->goal, raycast_down_height_us(&m->position, 0, 0, 0.5f) + pv->unk_398,
                DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (vec_distance_xy_us(&m->position, &pv->point3) < 1.0f) {
            walker_turn_towards(m, fast_atan2_us(pv->target_info.position.x - (m->position.x), pv->target_info.position.y - (m->position.y)));
            if (angle_between_us((m->rotation.z), fast_atan2_us(pv->target_info.position.x - (m->position.x), pv->target_info.position.y - (m->position.y))) < DEG_TO_RAD(16.0f)) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xC, -1);
                if ((m->cur_seq) != 3) moby_anim_blend_us(m, 3, 0, 10);
            }
        } else {
            walker_step_facing_point(m, &pv->point3);
        }
        break;
    case 9:
        id = pv->drop_path_index_348;
        if (id == -1) id = pv->drop_path_index_34C;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00499999989f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            path = (s32 *)map_path_table_veldin_us[id];
            d = vec_distance_xy_us(&m->position, ((SplinePath *) path)->points);
            if (vec_distance_xy_us(&m->position, (u8 *)path + *path * 0x10) < d) {
                walker_set_path(m, path, 0, 0);
            } else {
                walker_set_path(m, path, *path - 1, 0);
            }
            pv->walker.flags |= 0x400;
        }
        if (walker_follow_path_by_index(m, id) != 0) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, -1);
            if (pv->path_index != -1) moby_set_state((TyhrranoidSaucerUpdateView *)m, 3, 1);
            if (pv->unk_314 != -1) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xA, -1);
            } else if (pv->rec_index != -1 && shape_group_table_veldin_us->recs[pv->rec_index].unk_12 != 0) {
                if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 10);
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xB, -1);
            }
            pv->walker.flags &= ~0x400;
        }
        if (pv->timer_358 != -1 && timer_tick_us(&pv->timer_358) != 0) {
            j = pv->drop_path_index_348;
            if (j == -1) {
                k = pv->counter;
                if (k < 10) {
                    ids = (s32 *)pv->unk_360;
                    if (*(s32 *)((u8 *)ids + (k << 2)) != j) {
                        GatlingVec4 at;
                        GatlingVec4 tmp;
                        t = (SaucerDropVtable *)class_vtable_get_kind0(0x16BD, 4);
                        o = moby_array_base_veldin_us + *(s32 *)((u8 *)ids + (pv->counter << 2)) * 0x100;
                        tmp.q = 0;
                        tmp.f[0] = (m->position.x);
                        tmp.f[1] = (m->position.y);
                        tmp.f[2] = (m->position.z);
                        tmp.f[3] = (m->position.w);
                        at = tmp;
                        t->unk_00(o, &at);
                        *(s32 *)((u8 *)ids + (pv->counter << 2)) = j;
                    }
                    pv->counter++;
                }
            }
            pv->timer_358 = pv->unk_35C;
        } else if (pv->cuboid_index != -1 && point_in_cuboid_us(&m->position, pv->cuboid_index, 0) != 0) {
            pv->timer_358 = pv->unk_35C;
        } else if (pv->cuboid_index2 != -1 && point_in_cuboid_us(&m->position, pv->cuboid_index2, 0) != 0) {
            pv->timer_358 = -1;
        }
        break;
    case 10: {
        SaucerCuboid rec;
        f32 z;
        rec = ((SaucerCuboid *)level_cuboids_l01_us)[pv->unk_314];
        if (vec_distance_xy_us(&m->position, &rec.pos) < 0.5f) {
            walker_turn_towards(m, fast_atan2_us(pv->target_info.position.x - (m->position.x), pv->target_info.position.y - (m->position.y)));
            if (angle_between_us((m->rotation.z), fast_atan2_us(pv->target_info.position.x - (m->position.x), pv->target_info.position.y - (m->position.y))) < DEG_TO_RAD(18.0f)) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xC, -1);
                if ((m->cur_seq) != 3) moby_anim_blend_us(m, 3, 0, 10);
            }
        } else {
            walker_step_facing_point(m, &rec.pos);
            if (pv->unk_398 >= 0.0f) {
                approach_eased_us(&m->position.z, &pv->goal, raycast_down_height_us(&m->position, 0, 0, 0.5f) + pv->unk_398, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            } else {
                approach_eased_us(&m->position.z, &pv->goal, rec.pos.z, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            }
        }
        break;
    }
    case 6:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(m, &pv->target_info.position);
        if (pv->unk_398 >= 0.0f) {
            approach_eased_us(&m->position.z, &pv->goal, raycast_down_height_us(&m->position, 0, 0, 0.5f) + pv->unk_398,
                DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (vec_distance_xy_us(&m->position, &pv->target_info.position) < 12.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xC, -1);
            if ((m->cur_seq) != 3) moby_anim_blend_us(m, 3, 0, 10);
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(m, &pv->target_info.position);
        if (vec_distance_xy_us(&m->position, &pv->target_info.position) < 8.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xC, -1);
            if ((m->cur_seq) != 3) moby_anim_blend_us(m, 3, 0, 10);
        }
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            pv->timer = 4;
        }
        if (pv->unk_314 != -1) {
            SaucerCuboid rec2;
            rec2 = ((SaucerCuboid *)level_cuboids_l01_us)[pv->unk_314];
            approach_eased_us(&m->position.z, &pv->goal, rec2.pos.z, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_turn_towards(m, fast_atan2_us(pv->target_info.position.x - (m->position.x), pv->target_info.position.y - (m->position.y)));
        if (anim_frame_reached_us(m, 0.0f) != 0 && (m->prev_seq) == 3) {
            vu0_v4 at2;
            vu0_v4 dir;
            if (!(pv->timer & 1)) {
                moby_point_position_us(m, 1, &at2);
                vec_sub_ba(&dir, &pv->target_info.position, &at2);
                vec_set_length_us((u8 *)&dir, (GatlingVec4 *)&dir, 0.25f);
                muzzle_flash_spawn(m, (GatlingVec4 *)&at2, (GatlingVec4 *)zero_vector_us_l01, 1.0f);
                tyhrranoid_saucer_shot_spawn(m, (vu0_q *)&dir, (vu0_q *)&at2, color, pv->damage.damage);
            } else {
                moby_point_position_us(m, 0, &at2);
                vec_sub_ba(&dir, &pv->target_info.position, &at2);
                vec_set_length_us((u8 *)&dir, (GatlingVec4 *)&dir, 0.25f);
                muzzle_flash_spawn(m, (GatlingVec4 *)&at2, (GatlingVec4 *)zero_vector_us_l01, 1.0f);
                tyhrranoid_saucer_shot_spawn(m, (vu0_q *)&dir, (vu0_q *)&at2, color, pv->damage.damage);
            }
            pv->timer--;
        }
        if (((m->anim_flags) & 2) && pv->timer == 0 && pv->unk_314 == -1) {
            pv->timer_2E6 = rand_int_us(0x2D, 0x4B);
            if ((m->cur_seq) != 2) moby_anim_blend_us(m, 2, 0, 3);
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            pv->timer_2E6 = rand_int_us(0x2D, 0x4B);
        }
        if (timer_tick_short_us((s32 *)&pv->timer_2E6) != 0) {
            if ((m->cur_seq) != 0) moby_anim_blend_us(m, 0, 0, 5);
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, -1);
            if (pv->rec_index != -1 && shape_group_table_veldin_us->recs[pv->rec_index].unk_12 != 0) {
                moby_set_state((TyhrranoidSaucerUpdateView *)m, 0xB, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            u16 n = tyhrranoid_saucer_height_ease_frames_us;
            o = ((u8 *)m->pclass);
            (m->mode_flags) &= 0xFFBE;
            (m->mode_flags) |= (o->mode_flags) & 0x1000;
            (m->collision) = (o->collision);
            pv->timer_2E4 = n;
        }
        if (pv->timer_2E4 == 0) {
            pv->unk_344 = 0;
            moby_set_state((TyhrranoidSaucerUpdateView *)m, 6, -1);
            if (pv->drop_path_index_34C != -1) moby_set_state((TyhrranoidSaucerUpdateView *)m, 9, -1);
        } else {
            (m->position.z) = cosine_ease_us(pv->point2.z + 10.0f, pv->point2.z, (f32)pv->timer_2E4 / (f32)tyhrranoid_saucer_height_ease_frames_us);
        }
        break;
    }
    tyhrranoid_saucer_post_update_us(m);
}
/* localdecomp:end func_L01_003A3228 */
