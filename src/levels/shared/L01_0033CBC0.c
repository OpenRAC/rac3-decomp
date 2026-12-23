#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0033CBC0 */
typedef struct Obj_33CBC0 Obj_33CBC0;
typedef struct Aux_33CBC0 Aux_33CBC0;
struct Aux_33CBC0 {
    u8 pad0[0x70];
    f32 carry_pose[4];
    u8 pad80[0x40];
    f32 velocity[4];
    Obj_33CBC0 *above;
    Obj_33CBC0 *below;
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
    Obj_33CBC0 *follower;
};
struct Obj_33CBC0 {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x15];
    s16 h36;
    u8 pad38[0x30];
    Aux_33CBC0 *aux;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0x10];
    u8 bbc;
    u8 padBD[3];
    f32 mat[12];
    f32 vf0[4];
};
typedef struct {
    u8 pad0[0x270];
    f32 f270;
    u8 pad274[0x10];
    f32 f284;
} Hero_33CBC0;

extern s32 D_L01_001DFB40;
extern Hero_33CBC0 D_001A4BE0;
extern f32 D_001A4C60[];
extern u8 D_L01_001EAA20[];
extern s32 func_003C4B50(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_0033C520(void *, s32, s32);
extern void func_L01_0033C030(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_0044C998(void *, void *, void *, void *, void *, void *);
extern s32 func_003C4D58(void *);
extern void func_003C4DA8(void *, void *, void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern f32 func_0038CEA8(void *);

/* Once a frame, updates a whole stack of crates from the bottom up: breaks a crate that lands on
   the hero, moves crates riding a platform, and lets the others fall until they rest on the
   floor or the crate below. A falling explosive crate (class 0x1F9) is set off when it lands
   hard. */
void func_L01_0033CBC0(Obj_33CBC0 *crate) {
    f32 line_start[4];
    f32 line_end[4];
    f32 floor_pos[4];
    f32 to_hero[4];
    f32 pin_pos[4];
    f32 old_pos[4];
    f32 old_rot[4];
    f32 delta[4];
    Obj_33CBC0 *next_crate;
    Obj_33CBC0 *bottom;
    Aux_33CBC0 *vars;
    u8 *hit_point;
    s32 hit;
    f32 remaining;
    u8 k1;
    u8 k2;

    if (crate->state == 0) {
        return;
    }
    vars = crate->aux;
    if (vars->last_frame == D_L01_001DFB40) {
        return;
    }
    next_crate = crate;
    do {
        bottom = next_crate;
        next_crate = bottom->aux->below;
    } while (next_crate != 0);
    next_crate = bottom;
    do {
        crate = next_crate;
        vars = crate->aux;
        hit_point = D_L01_001EAA20;
        next_crate = vars->above;
        if (!(vars->flags & 4)) {
            vars->flags &= ~0x10;
        }
        vars->flags &= ~4;
        if (func_003C4B50(crate) == 0) {
            return;
        }
        if (vars->flags & 2) {
            return;
        }
        vars->last_frame = D_L01_001DFB40;
        if (crate->state != 0) {
            vec_sub_ab(to_hero, D_001A4C60, crate->pos);
            func_0038D000(to_hero, to_hero, crate->mat);
            if (fabs_asm(to_hero[0]) < 0.55f && fabs_asm(to_hero[1]) < 0.55f && to_hero[2] < 0.0f) {
                if (-(((Hero_33CBC0 *)((u8 *)D_001A4C60 - 0x80))->f270 + ((Hero_33CBC0 *)((u8 *)D_001A4C60 - 0x80))->f284) < to_hero[2]) {
                    if (crate->state == 1 || crate->state == 5) {
                        func_L01_0033C520(crate, crate->oclass == 0x1F9, 0);
                        func_L01_0033C030(crate);
                    }
                }
            }
            vars->velocity[2] -= 0.00392f;
            vars->velocity[2] = vars->velocity[2] < -0.3f ? -0.3f : vars->velocity[2];
            vars->velocity[2] = vars->velocity[2] > 0.3f ? 0.3f : vars->velocity[2];
            if (vars->platform != 0) {
                if (vars->below == 0) {
                    vars->velocity[3] -= 0.004f;
                    remaining = func_003C4138(&vars->pin_height, 0.0f, fabs_asm(vars->velocity[3]));
                    if (remaining == 0.0f) {
                        vars->velocity[3] = 0.0f;
                    }
                } else {
                    vars->velocity[3] -= 0.004f;
                    remaining = func_003C4138(&vars->pin_height, vars->below->aux->pin_height + 1.0f, fabs_asm(vars->velocity[3]));
                    if (remaining == 0.0f) {
                        vars->velocity[3] = 0;
                    }
                }
                *(vu0_q *)pin_pos = *(vu0_q *)vars->pin_pos;
                pin_pos[2] += vars->pin_height;
                if (crate != 0) {
                    crate->h36 = 0x7F80;
                }
                *(vu0_q *)old_pos = *(vu0_q *)crate->pos;
                *(vu0_q *)old_rot = *(vu0_q *)crate->vf0;
                func_L01_0044C998(crate, (void *)vars->platform, pin_pos, vars->pin_rot, crate->pos, crate->vf0);
                if (*(s32 *)(func_003C4D58((void *)vars->platform) + 0x3C) & 4) {
                    *(vu0_q *)vars->pin_pos = *(vu0_q *)pin_pos;
                    vars->pin_pos[2] -= vars->pin_height;
                }
                vec_sub_ab(delta, crate->pos, old_pos);
                delta[3] = vars->velocity[3];
                *(vu0_q *)vars->velocity = *(vu0_q *)delta;
                func_003C4DA8(vars->carry_pose, vars->velocity, old_rot, crate->vf0);
                if (vars->follower != 0) {
                    *(vu0_q *)vars->follower->pos = *(vu0_q *)crate->pos;
                }
            } else {
                if (vars->below != 0) {
                    remaining = func_0038CF38(crate->pos, vars->below->pos);
                    if (remaining > 0.707f) {
                        hit = 0;
                        vars->below = 0;
                    } else {
                        hit = 0;
                        *(vu0_q *)floor_pos = *(vu0_q *)vars->below->pos;
                        floor_pos[2] += 1.0f;
                        if (crate->pos[2] + vars->velocity[2] < floor_pos[2]) {
                            hit = 1;
                        }
                    }
                }
                if (vars->below == 0) {
                    *(vu0_q *)line_start = *(vu0_q *)crate->pos;
                    *(vu0_q *)line_end = *(vu0_q *)crate->pos;
                    line_start[2] += vars->fe0 * 0.75f;
                    line_end[2] += vars->velocity[2];
                    hit = func_003D3CB0(line_start, line_end, 2, 0, 0);
                    *(vu0_q *)floor_pos = *(vu0_q *)hit_point;
                }
                if (hit != 0) {
                    if (vars->flags & 0x20) {
                        if (func_0038CEA8(vars->velocity) > 0.010000001f) {
                            if (crate->oclass == 0x1F9 && crate->state == 1) {
                                k1 = 5;
                                crate->state = k1;
                                k1 = 0;
                                crate->bbc = k1;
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
                    crate->pos[2] = floor_pos[2];
                    vars->velocity[2] = 0;
                } else {
                    vars->flags |= 4;
                    vec_add_ab(crate->pos, crate->pos, vars->velocity);
                }
            }
        }
    } while (next_crate != 0);
}
/* localdecomp:end func_L01_0033CBC0 */
