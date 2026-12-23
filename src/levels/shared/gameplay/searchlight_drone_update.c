#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003AAEA0 */
#include "vu0.h"

typedef struct SearchlightDroneMoby {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x21];
    u8 b42;
    u8 b43;
    u8 p44[0x1C];
    u8 b60;
    u8 p61[7];
    void *w68;
    u8 p6C[0x29];
    u8 b95;
    u8 p96[0x14];
    s16 hAA;
} SearchlightDroneMoby;

typedef struct {
    u8 p0[0xA4];
    f32 fA4;
    u8 pA8[0x188];
    SearchlightDroneMoby *target;
    s16 target_found;
    u8 p236[0xA];
    s32 lights_on;
    s32 path_index;
    f32 f248;
    s32 shot_pending;
    f32 f250;
    f32 f254;
    f32 hover_height;
    u8 p25C[8];
    s32 end_point;
    s32 path_point;
    f32 path_speed;
    s32 fire_timer;
    s32 glow_on;
    s32 sound_slot;
    s32 cooldown;
    u8 p280[8];
    f32 ground_z;
    u8 p28C[4];
    u8 x290[0x20];
    u8 x2B0[4];
} SearchlightDroneVars;

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 pt[1];
} SearchlightDronePath;

extern u8 sound_slots_base[];
extern SearchlightDronePath *map_path_table[];
extern s32 searchlight_drone_fire_interval;
extern s32 searchlight_drone_fire_anim_frame;
extern f32 searchlight_drone_shot_speed;
__asm__(".extern D_L19_001DE564, 4");
__asm__(".extern D_L19_001DE560, 4");
__asm__(".extern D_L19_001DE558, 4");

extern s32 level_chunk_is_current_at(void *);
extern s32 searchlight_drone_common_step();
extern void moby_remove(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern u8 *moby_damage_record(void *);
extern void walker_step_facing_point(void *, void *);
extern f32 vec_length_xy(void *);
extern void approach_eased(f32 *, f32, f32 *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void walker_step(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 timer_tick(void *);
extern f32 moby_anim_frame_number(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern char *drone_shot_spawn(s32, void *, void *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void searchlight_drone_draw(void *);
extern void searchlight_drone_colour_update(void *);

/* Update of a hovering searchlight enemy. It patrols a path or returns to its starting point,
   deploys when it has a target, keeps its distance to it and fires pairs of shots from joints 6
   and 7, then retracts. It also holds its hover height above the ground and queues its effects. */
void searchlight_drone_update(SearchlightDroneMoby *moby) {
    SearchlightDroneVars *pvars;
    vu0_v4 goal;
    vu0_v4 move;
    vu0_v4 mtx[4];
    vu0_v4 shot_velocity;
    f32 speed;
    u8 *sound;
    s32 sound_slot;

    if (level_chunk_is_current_at(&moby->pos) == 0) {
        return;
    }
    pvars = moby->w68;
    if (searchlight_drone_common_step(moby) != 0) {
        moby_remove(moby);
        return;
    }
    /* The sub-state is the alert level (1 watching, 2 engaged); the state further down is what
       it is doing. */
    switch (moby->b95) {
    case 1:
        if (moby_substate_entered(moby) != 0) {
            if (moby->b43 != 0) {
                moby_anim_blend(moby, 0, 0, 5);
            }
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        {
            s32 h2 = pvars->sound_slot;
            u8 *e2;
            if (h2 == -1 || (e2 = sound_slots_base + (h2 << 7), *(void **)(e2 + 0xDC) != moby) || e2[0xD0] == 0) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            }
        }
        if (pvars->cooldown > 0) {
            pvars->target_found = 0;
            pvars->target = 0;
        }
        if (pvars->target_found == 1) {
            pvars->cooldown = 500;
            moby_set_state(moby, 3, 2);
        }
        angle_approach(&pvars->f254, 1.5707964f, &pvars->f250, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
        quat_from_axis_rotation(pvars->x2B0, 1, pvars->f254);
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        {
            s32 h2 = pvars->sound_slot;
            u8 *e2;
            if (h2 == -1 || (e2 = sound_slots_base + (h2 << 7), *(void **)(e2 + 0xDC) != moby) || e2[0xD0] == 0) {
                pvars->sound_slot = moby_play_sound(2, 4, moby);
            }
        }
        if (pvars->target != 0) {
            u8 *p = moby_damage_record(pvars->target);
            if (p != 0) {
                p[0x31] = 0xFF;
            }
        }
        if (pvars->target_found == 0 || pvars->cooldown == 0) {
            pvars->cooldown = 500;
            moby_set_state(moby, 4, 1);
        }
        break;
    case 3:
        break;
    }

    switch (moby->b20) {
    case 1:
        moby_state_entered(moby);
        if (pvars->path_index >= 0) {
            moby_set_state(moby, 2, -1);
        } else {
            walker_step_facing_point(moby, pvars->x290);
        }
        break;
    case 2: {
        SearchlightDronePath *spline = map_path_table[pvars->path_index];
        s32 direction = (pvars->end_point < pvars->path_point) ? -1 : 1;
        s32 next_point = pvars->path_point + direction;
        f32 distance_left;
        goal = *(spline->pt + next_point);
        vec_sub_ba(&move, &goal, &moby->pos);
        distance_left = vec_length_xy(&move);
        speed = 0.0f;
        approach_eased(&speed, distance_left, &pvars->path_speed, 0.0024f, 0.0024f, 0.060000002f);
        vec_set_length(&move, &move, speed);
        walker_move_by(moby, &move);
        walker_turn_towards(moby, fast_atan2(move.x, move.y));
        vec_sub_ba(&move, &moby->pos, &goal);
        if (distance_left < speed || vec_length_xy(&move) < pvars->fA4) {
            pvars->path_point = next_point;
            if ((direction > 0 && next_point >= spline->n - 1) || (direction < 0 && next_point <= 0)) {
                speed = 0.0f;
                pvars->end_point = (direction > 0) ? 0 : spline->n - 1;
            }
        }
        break;
    }
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->glow_on = 1;
            if (moby->b43 != 1) {
                moby_anim_blend(moby, 1, 0, 5);
            }
        } else if (moby->b60 & 2) {
            pvars->lights_on = 1;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->glow_on = 0;
            if (moby->b43 != 5) {
                moby_anim_blend(moby, 5, 0, 5);
            }
        } else if (moby->b60 & 2) {
            pvars->lights_on = 0;
            moby_set_state(moby, 1, 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->b43 != 2) {
                moby_anim_blend(moby, 2, 0, 5);
            }
            pvars->fire_timer = searchlight_drone_fire_interval;
        }
        if (vec_distance_xy(&moby->pos, &pvars->target->pos) > 8.0f) {
            moby_set_state(moby, 6, -1);
        }
        walker_step(moby, &moby->pos, fast_atan2(pvars->target->pos.x - moby->pos.x, pvars->target->pos.y - moby->pos.y));
        moby_point_position(moby, 0, &goal);
        {
            f32 d = vec_distance_xy(&goal, &pvars->target->pos);
            f32 ang = -fast_atan2(d, pvars->target->pos.z - goal.z);
            angle_approach(&pvars->f254, ang, &pvars->f250, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
        }
        quat_from_axis_rotation(pvars->x2B0, 1, pvars->f254);
        if (timer_tick(&pvars->fire_timer) != 0) {
            moby_anim_blend(moby, 3, 0, 5);
            pvars->shot_pending = 1;
            pvars->fire_timer = searchlight_drone_fire_interval;
        }
        if (pvars->shot_pending != 0 && moby_anim_frame_number(moby) > (f32)searchlight_drone_fire_anim_frame) {
            s32 i;
            pvars->shot_pending = 0;
            /* One shot from each of two joints; the kind of shot depends on the target's class. */
            for (i = 6; i < 8; i++) {
                s32 t;
                s32 k;
                moby_joint_matrix(moby, i, mtx);
                vec_sub_ba(&goal, &pvars->target->pos, &moby->pos);
                vec_scale(&goal, &goal, 1.1f);
                vec_add_ba(&move, &moby->pos, &goal);
                move.z += 0.3f;
                vec_sub_ab(&shot_velocity, &move, &mtx[3]);
                vec_set_length(&shot_velocity, &shot_velocity, searchlight_drone_shot_speed);
                t = pvars->target->hAA;
                k = 0;
                if (t == 0x57) {
                    k = 1;
                }
                if (t == 0x1AA0) {
                    k = 2;
                }
                if (t == 0x1BD3) {
                    k = 2;
                }
                drone_shot_spawn((s32)moby, &mtx[3], &shot_velocity, (s32)pvars->target, 100, k);
            }
        }
        if (moby->b42 == 3 && (moby->b60 & 2) && moby->b43 != 2) {
            moby_anim_blend(moby, 2, 0, 5);
        }
        break;
    case 6:
        walker_step_facing_point(moby, &pvars->target->pos);
        if (vec_distance_xy(&moby->pos, &pvars->target->pos) < 8.0f) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 7:
        break;
    }

    goal = moby->pos;
    approach_eased(&goal.z, pvars->ground_z + pvars->hover_height + rand_range(-0.1f, 0.1f), &pvars->f248, 0.0016000001f, 0.0016000001f, 0.040000003f);
    vec_sub_ab(&move, &goal, &moby->pos);
    walker_move_by(moby, &move);
    draw_callback2_add(searchlight_drone_draw, moby);
    searchlight_drone_colour_update(moby);
}
/* localdecomp:end func_L19_003AAEA0 */
