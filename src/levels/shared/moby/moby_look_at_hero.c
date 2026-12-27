#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "pvars/levels.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L03_003B1E38 */
extern s32 game_mode_current_splitters;
__asm__(".extern D_001D6694, 16");
extern u8 story_flags[];
extern u8 item_owned[];
extern u8 *cuboids;
__asm__(".extern D_L03_001DFA80, 16");
extern s32 game_mode_in_cutscene(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick(void *);
extern void moby_look_at_hero(void *);
extern void phoenix_attached_moby_update_124(void *);

/* Update of an animated character: depending on save flags it stands at a cuboid, idles with an
   occasional fidget, or removes itself; it turns its head to the hero and hides during
   cutscenes. */
void phoenix_actor_flag_update(struct Moby *moby) {
    struct ClassL03_003b1e38Vars *vars;
    Cuboid *cuboid;

    vars = moby->pvar;
    if (game_mode_current_splitters == 2) {
        moby->in_view = 0;
        moby->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->in_view = 1;
        moby->mode_flags &= ~1;
    }
    switch (moby->state) {
    case 0:
        if (story_flags[0x3D] != 0 && story_flags[0x85] == 0) {
            cuboid = cuboids + (vars->cuboid_index << 7);
            moby->position = cuboid->position;
            moby->rotation = cuboid->angles;
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        } else if (item_owned[0x1E] != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        } else {
            moby_remove(moby);
            return;
        }
        break;
    case 1:
        break;
    case 2:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            vars->timer = (rand_int(600, 800) * 5 + 2) / 6;
        }
        if (vars->unk_114 == 0 && timer_tick(&vars->timer)) {
            vars->timer = (rand_int(600, 800) * 5 + 2) / 6;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0x11);
            }
        }
        if ((moby->anim_flags & 2) && moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 0x11);
        }
        break;
    case 3:
        if (moby_state_entered(moby) && moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby) && moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        break;
    case 5:
        if (moby_state_entered(moby) && moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, 8);
        }
        break;
    }
    moby_look_at_hero(moby);
    if (item_owned[0x1E] != 0 && moby->state != 1) {
        phoenix_attached_moby_update_124(moby);
    }
}
/* localdecomp:end func_L03_003B1E38 */

/* localdecomp:start func_L03_003B2158 */
#include "vu0.h"

extern u8 hero_position[];
extern u8 hero_pickup_point[];
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* PROVISIONAL, VU0 j-constraint form. Both paths share the vector subtraction. */
static __inline__ void aim_load_target_003B2158(vu0_q *x, vu0_q *y, const void *a, const void *b) {
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2"
            : "=j"(*x), "=j"(*y) : "m"(*(const vu0_v4 *)a), "m"(*(const vu0_v4 *)b));
}

static __inline__ void aim_load_adjusted_003B2158(vu0_q *x, vu0_q *y, const void *a, const void *b) {
    __asm__("lqc2 %0, %2\n\tlqc2 %1, %3"
            : "=j"(*x), "=j"(*y) : "m"(*(const vu0_v4 *)a), "m"(*(const vu0_v4 *)b));
}

/* Turns the character's head and neck toward a look target: the point in pvars if forced, else
   the hero while he has recently moved close in front, else straight ahead. Yaw is limited to 70
   degrees and pitch to 30. */
void moby_look_at_hero(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct MobyLookAtHeroVars *vars;
    f32 gain;
    f32 damping;
    f32 dir[4];
    f32 target[4];
    f32 pos[4];
    struct Moby *ratchet;
    f32 hero_bearing;
    f32 yaw;
    f32 pitch;

    vars = moby->pvar;
    gain = 0.02f;
    damping = 0.3f;
    if (moby->prev_seq == 2) {
        yaw = 0.0f;
        pitch = yaw;
    } else {
        vu0_q x, y, result;
        if (vars->unk_128 != 0) {
            aim_load_target_003B2158(&x, &y, &vars->unk_100, &moby->position);
        } else {
            if (vec_distance_xy(&moby->position, hero_position) < 8.0f) {
                ratchet = hero_position - 0x80;
                hero_bearing = fast_atan2(ratchet->matrix[2].x - moby->position.x, ratchet->matrix[2].y - moby->position.y);
                if (angle_between(moby->rotation.z, hero_bearing) < 1.5707964f) {
                    if (vec_length(hero_position + 0x90) > 0.01f) {
                        vars->timer = 100;
                    } else {
                        timer_tick(&vars->timer);
                    }
                    goto timer;
                }
            }
            if (vars->timer != 0) {
                vars->timer = 0;
                *(vu0_q *)&vars->unk_100 = *(vu0_q *)hero_pickup_point;
            }
        timer:
            if (timer_tick(vars->unk_118)) {
                vec_add_ab(&vars->unk_100, &moby->position, moby->matrix);
            }
            if (vars->timer != 0) {
                gain = 0.04f;
                damping = 0.3f;
                *(vu0_q *)target = *(vu0_q *)hero_pickup_point;
            } else {
                *(vu0_q *)target = *(vu0_q *)&vars->unk_100;
            }
            *(vu0_q *)pos = *(vu0_q *)&moby->position;
            pos[2] += 2.0f;
            aim_load_adjusted_003B2158(&x, &y, target, pos);
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(result) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dir) : "j"(result));
        yaw = angle_sub(fast_atan2(dir[0], dir[1]), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(dir), dir[2]);
    }
    if (yaw > 1.2217305f) {
        yaw = 1.2217305f;
    } else if (yaw < -1.2217305f) {
        yaw = -1.2217305f;
    }
    if (pitch > 0.5235988f) {
        pitch = 0.5235988f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    vars->layer_0.target.z = yaw * 0.8f;
    vars->layer_80.target.z = yaw * 0.2f;
    vars->layer_0.target.y = pitch;
    joint_layer_drive(moby, vars, 0, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, &vars->layer_80, 1, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L03_003B2158 */
