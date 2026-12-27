#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0033CBC0 */
typedef struct CrateStackMoby CrateStackMoby;
typedef struct CrateStackVars CrateStackVars;
struct CrateStackVars {
    u8 pad0[0x70];
    f32 carry_pose[4];
    u8 pad80[0x40];
    f32 velocity[4];
    CrateStackMoby *above;
    CrateStackMoby *below;
    u8 padd8[4];
    s32 flags;
    f32 fe0;
    s32 last_frame;
    u8 pade8[0x18];
    f32 pin_pos[4];
    f32 pin_rot[4];
    s32 platform;
    f32 pin_height;
    u8 pad128[4];
    CrateStackMoby *follower;
};
struct CrateStackMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x15];
    s16 occlusion;
    u8 pad38[0x30];
    CrateStackVars *aux;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0x10];
    u8 bbc;
    u8 padBD[3];
    f32 mat[12];
    f32 vf0[4];
};

extern s32 frame_counter;
extern f32 hero_position[];
extern u8 coll_hit_point_l01[];
extern s32 moby_is_class_500_to_540(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void crate_break(void *, s32, s32);
extern void crate_drop(void *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
extern s32 moby_moving_collision(void *);
extern void moby_record_motion(void *, void *, void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 vec_length(void *);


/* Once a frame, updates a whole stack of crates from the bottom up: breaks a crate that lands on
   the hero, moves crates riding a platform, and lets the others fall until they rest on the
   floor or the crate below. A falling explosive crate (class 0x1F9) is set off when it lands
   hard. */
void crate_stack_update(struct Moby *crate) {
    f32 line_start[4];
    f32 line_end[4];
    f32 floor_pos[4];
    f32 to_hero[4];
    f32 pin_pos[4];
    f32 old_pos[4];
    f32 old_rot[4];
    f32 delta[4];
    struct Moby *next_crate;
    struct Moby *bottom;
    CrateStackVars *vars;
    u8 *hit_point;
    s32 hit;
    f32 remaining;
    u8 k1;
    u8 k2;

    if (crate->state == 0) {
        return;
    }
    vars = crate->pvar;
    if (vars->last_frame == frame_counter) {
        return;
    }
    next_crate = crate;
    do {
        bottom = next_crate;
        next_crate = ((CrateStackVars *)bottom->pvar)->below;
    } while (next_crate != 0);
    next_crate = bottom;
    do {
        crate = next_crate;
        vars = crate->pvar;
        hit_point = coll_hit_point_l01;
        next_crate = vars->above;
        if (!(vars->flags & 4)) {
            vars->flags &= ~0x10;
        }
        vars->flags &= ~4;
        if (moby_is_class_500_to_540(crate) == 0) {
            return;
        }
        if (vars->flags & 2) {
            return;
        }
        vars->last_frame = frame_counter;
        if (crate->state != 0) {
            vec_sub_ab(to_hero, hero_position, &crate->position.x);
            vec_rotate_by_matrix(to_hero, to_hero, &crate->matrix[0].x);
            if (fabs_asm(to_hero[0]) < 0.55f && fabs_asm(to_hero[1]) < 0.55f && to_hero[2] < 0.0f) {
                if (-(((struct Hero *)((u8 *)hero_position - 0x80))->capsule_top + ((struct Hero *)((u8 *)hero_position - 0x80))->radius) < to_hero[2]) {
                    if (crate->state == 1 || crate->state == 5) {
                        crate_break(crate, crate->oclass == 0x1F9, 0);
                        crate_drop(crate);
                    }
                }
            }
            vars->velocity[2] -= 0.00392f;
            vars->velocity[2] = vars->velocity[2] < -0.3f ? -0.3f : vars->velocity[2];
            vars->velocity[2] = vars->velocity[2] > 0.3f ? 0.3f : vars->velocity[2];
            if (vars->platform != 0) {
                if (vars->below == 0) {
                    vars->velocity[3] -= 0.004f;
                    remaining = approach_float(&vars->pin_height, 0.0f, fabs_asm(vars->velocity[3]));
                    if (remaining == 0.0f) {
                        vars->velocity[3] = 0.0f;
                    }
                } else {
                    vars->velocity[3] -= 0.004f;
                    remaining = approach_float(&vars->pin_height, vars->below->aux->pin_height + 1.0f, fabs_asm(vars->velocity[3]));
                    if (remaining == 0.0f) {
                        vars->velocity[3] = 0;
                    }
                }
                *(vu0_q *)pin_pos = *(vu0_q *)vars->pin_pos;
                pin_pos[2] += vars->pin_height;
                if (crate != 0) {
                    crate->occlusion = 0x7F80;
                }
                *(vu0_q *)old_pos = *(vu0_q *)&crate->position.x;
                *(vu0_q *)old_rot = *(vu0_q *)&crate->rotation.x;
                moby_pin_apply(crate, (void *)vars->platform, pin_pos, vars->pin_rot, &crate->position.x, &crate->rotation.x);
                if (((CrateStackUpdatePlatform *)moby_moving_collision((void *)vars->platform))->unk_3C & 4) {
                    *(vu0_q *)vars->pin_pos = *(vu0_q *)pin_pos;
                    vars->pin_pos[2] -= vars->pin_height;
                }
                vec_sub_ab(delta, &crate->position.x, old_pos);
                delta[3] = vars->velocity[3];
                *(vu0_q *)vars->velocity = *(vu0_q *)delta;
                moby_record_motion(vars->carry_pose, vars->velocity, old_rot, &crate->rotation.x);
                if (vars->follower != 0) {
                    *(vu0_q *)vars->follower->pos = *(vu0_q *)&crate->position.x;
                }
            } else {
                if (vars->below != 0) {
                    remaining = vec_distance_xy(&crate->position.x, vars->below->pos);
                    if (remaining > 0.707f) {
                        hit = 0;
                        vars->below = 0;
                    } else {
                        hit = 0;
                        *(vu0_q *)floor_pos = *(vu0_q *)vars->below->pos;
                        floor_pos[2] += 1.0f;
                        if (crate->position.z + vars->velocity[2] < floor_pos[2]) {
                            hit = 1;
                        }
                    }
                }
                if (vars->below == 0) {
                    *(vu0_q *)line_start = *(vu0_q *)&crate->position.x;
                    *(vu0_q *)line_end = *(vu0_q *)&crate->position.x;
                    line_start[2] += vars->fe0 * 0.75f;
                    line_end[2] += vars->velocity[2];
                    hit = coll_line(line_start, line_end, 2, 0, 0);
                    *(vu0_q *)floor_pos = *(vu0_q *)hit_point;
                }
                if (hit != 0) {
                    if (vars->flags & 0x20) {
                        if (vec_length(vars->velocity) > 0.010000001f) {
                            if (crate->oclass == 0x1F9 && crate->state == 1) {
                                k1 = 5;
                                crate->state = k1;
                                k1 = 0;
                                crate->class_byte = k1;
                            } else if (vars->below != 0) {
                                if (vars->below->oclass == 0x1F9) {
                                    if (vars->below->state == 1) {
                                        k2 = 5;
                                        vars->below->state = k2;
                                        k2 = 0;
                                        vars->below->bbc = k2;
                                    }
                                }
                            }
                        }
                    }
                    crate->position.z = floor_pos[2];
                    vars->velocity[2] = 0;
                } else {
                    vars->flags |= 4;
                    vec_add_ab(&crate->position.x, &crate->position.x, vars->velocity);
                }
            }
        }
    } while (next_crate != 0);
}
/* localdecomp:end func_L01_0033CBC0 */
