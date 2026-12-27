#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

/* localdecomp:start func_L19_003AAEA0 */
#include "vu0.h"


typedef struct {
    /* 0x000 */ u8  unk_00[0x70];
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ s32  lights_on;
    /* 0x244 */ s32  path_index;
    /* 0x248 */ f32  z_speed;
    /* 0x24C */ s32  shot_pending;
    /* 0x250 */ f32  goal_x;
    /* 0x254 */ f32  angle_x;
    /* 0x258 */ f32  hover_height;
    /* 0x25C */ u8  unk_25C[8];
    /* 0x264 */ s32  end_point;
    /* 0x268 */ s32  path_point;
    /* 0x26C */ f32  path_speed;
    /* 0x270 */ s32  fire_timer;
    /* 0x274 */ s32  glow_on;
    /* 0x278 */ s32  sound_slot;
    /* 0x27C */ s32  cooldown;
    /* 0x280 */ u8  unk_280[8];
    /* 0x288 */ f32  ground_z;
    /* 0x28C */ u8  unk_28C[4];
    /* 0x290 */ u8  point[0x20];
    /* 0x2B0 */ u8  unk_2B0[4];
} SearchlightDroneVars;


extern u8 sound_slots_base[];
extern struct MapPathTable *map_path_table[];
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
extern struct DamageRecord *moby_damage_record(void *);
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
void searchlight_drone_update(struct Moby *moby) {
    SearchlightDroneVars *pvars;
    vu0_v4 goal;
    vu0_v4 move;
    vu0_v4 mtx[4];
    vu0_v4 shot_velocity;
    f32 speed;
    struct SoundSlot *sound;
    s32 sound_slot;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    if (searchlight_drone_common_step(moby) != 0) {
        moby_remove(moby);
        return;
    }
    /* The sub-state is the alert level (1 watching, 2 engaged); the state further down is what
       it is doing. */
    switch (moby->behavior) {
    case 1:
        if (moby_substate_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 5);
            }
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        {
            s32 h2 = pvars->sound_slot;
            struct SoundSlot *e2;
            if (h2 == -1 || (e2 = (struct SoundSlot *)(sound_slots_base + (h2 << 7)), e2->owner != moby) || e2->state == 0) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            }
        }
        if (pvars->cooldown > 0) {
            pvars->target_info.valid = 0;
            pvars->target_info.target = 0;
        }
        if (pvars->target_info.valid == 1) {
            pvars->cooldown = 500;
            moby_set_state(moby, 3, 2);
        }
        angle_approach(&pvars->angle_x, 1.5707964f, &pvars->goal_x, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
        quat_from_axis_rotation(pvars->unk_2B0, 1, pvars->angle_x);
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        {
            s32 h2 = pvars->sound_slot;
            struct SoundSlot *e2;
            if (h2 == -1 || (e2 = (struct SoundSlot *)(sound_slots_base + (h2 << 7)), e2->owner != moby) || e2->state == 0) {
                pvars->sound_slot = moby_play_sound(2, 4, moby);
            }
        }
        if (pvars->target_info.target != 0) {
            struct DamageRecord *p = moby_damage_record(pvars->target_info.target);
            if (p != 0) {
                p->unk_31[0] = 0xFF;
            }
        }
        if (pvars->target_info.valid == 0 || pvars->cooldown == 0) {
            pvars->cooldown = 500;
            moby_set_state(moby, 4, 1);
        }
        break;
    case 3:
        break;
    }

    switch (moby->state) {
    case 1:
        moby_state_entered(moby);
        if (pvars->path_index >= 0) {
            moby_set_state(moby, 2, -1);
        } else {
            walker_step_facing_point(moby, pvars->point);
        }
        break;
    case 2: {
        struct MapPathTable *spline = map_path_table[pvars->path_index];
        s32 direction = (pvars->end_point < pvars->path_point) ? -1 : 1;
        s32 next_point = pvars->path_point + direction;
        f32 distance_left;
        goal = *(spline->pts + next_point);
        vec_sub_ba(&move, &goal, &moby->position);
        distance_left = vec_length_xy(&move);
        speed = 0.0f;
        approach_eased(&speed, distance_left, &pvars->path_speed, 0.0024f, 0.0024f, 0.060000002f);
        vec_set_length(&move, &move, speed);
        walker_move_by(moby, &move);
        walker_turn_towards(moby, fast_atan2(move.x, move.y));
        vec_sub_ba(&move, &moby->position, &goal);
        if (distance_left < speed || vec_length_xy(&move) < pvars->walker.stop_distance) {
            pvars->path_point = next_point;
            if ((direction > 0 && next_point >= spline->count - 1) || (direction < 0 && next_point <= 0)) {
                speed = 0.0f;
                pvars->end_point = (direction > 0) ? 0 : spline->count - 1;
            }
        }
        break;
    }
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->glow_on = 1;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 5);
            }
        } else if (moby->anim_flags & 2) {
            pvars->lights_on = 1;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->glow_on = 0;
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 5);
            }
        } else if (moby->anim_flags & 2) {
            pvars->lights_on = 0;
            moby_set_state(moby, 1, 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 5);
            }
            pvars->fire_timer = searchlight_drone_fire_interval;
        }
        if (vec_distance_xy(&moby->position, &pvars->target_info.target->position) > 8.0f) {
            moby_set_state(moby, 6, -1);
        }
        walker_step(moby, &moby->position, fast_atan2(pvars->target_info.target->position.x - moby->position.x, pvars->target_info.target->position.y - moby->position.y));
        moby_point_position(moby, 0, &goal);
        {
            f32 d = vec_distance_xy(&goal, &pvars->target_info.target->position);
            f32 ang = -fast_atan2(d, pvars->target_info.target->position.z - goal.z);
            angle_approach(&pvars->angle_x, ang, &pvars->goal_x, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
        }
        quat_from_axis_rotation(pvars->unk_2B0, 1, pvars->angle_x);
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
                vec_sub_ba(&goal, &pvars->target_info.target->position, &moby->position);
                vec_scale(&goal, &goal, 1.1f);
                vec_add_ba(&move, &moby->position, &goal);
                move.z += 0.3f;
                vec_sub_ab(&shot_velocity, &move, &mtx[3]);
                vec_set_length(&shot_velocity, &shot_velocity, searchlight_drone_shot_speed);
                t = pvars->target_info.target->oclass;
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
                drone_shot_spawn((s32)moby, &mtx[3], &shot_velocity, (s32)pvars->target_info.target, 100, k);
            }
        }
        if (moby->prev_seq == 3 && (moby->anim_flags & 2) && moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 5);
        }
        break;
    case 6:
        walker_step_facing_point(moby, &pvars->target_info.target->position);
        if (vec_distance_xy(&moby->position, &pvars->target_info.target->position) < 8.0f) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 7:
        break;
    }

    goal = moby->position;
    approach_eased(&goal.z, pvars->ground_z + pvars->hover_height + rand_range(-0.1f, 0.1f), &pvars->z_speed, 0.0016000001f, 0.0016000001f, 0.040000003f);
    vec_sub_ab(&move, &goal, &moby->position);
    walker_move_by(moby, &move);
    draw_callback2_add(searchlight_drone_draw, moby);
    searchlight_drone_colour_update(moby);
}
/* localdecomp:end func_L19_003AAEA0 */
