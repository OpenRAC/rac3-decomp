#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* NTSC-U version of `megabot_walk_update`: the four `walker_set_params` rates for 60 Hz. */
/* localdecomp:start func_L06_00355F80 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0xA4];
    f32 arrive_radius;                   /* 0xA4 */
    u8 pad_A8[0x104 - 0xA8];
    s32 collision_flags;                  /* 0x104 */
    s32 unk_108;                  /* 0x108 */
    u8 pad_10C[0x13C - 0x10C];
    f32 point_dist;                  /* 0x13C */
    u8 pad_140[0x220 - 0x140];
    vu0_v4 home;               /* 0x220 */
    u8 pad_230[0x260 - 0x230];
    u8 *part;                  /* 0x260 */
    u8 pad_264[0x340 - 0x264];
    s32 path_loops;                  /* 0x340 */
    s32 seg;                   /* 0x344 */
    f32 t;                     /* 0x348 */
    f32 speed;                 /* 0x34C */
    u8 pad_350[0x358 - 0x350];
    s32 *spline;               /* 0x358 */
    u8 pad_35C[0x364 - 0x35C];
    s32 dest_segment;                  /* 0x364 */
    f32 dest_dist;                  /* 0x368 */
    s32 queued_state;                  /* 0x36C */
    u8 pad_370[0x384 - 0x370];
    s32 armed;                  /* 0x384 */
    u8 pad_388[0x394 - 0x388];
    s32 stuck;                 /* 0x394 */
    u8 pad_398[0x4A0 - 0x398];
    vu0_v4 end;                /* 0x4A0 */
} MegabotWalkVars;

extern int func_L01_00452EC8_00355F80(u8 *);
extern void func_L01_00472C40_00355F80(s32 *, f32 *, s32 *, f32 *, s32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 func_L06_00352120_00355F80(MegabotWalkVars *, s32, s32, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void func_L06_00457BC0_00355F80(void *, void *, void *, void *);
extern f32 func_L06_00457C58_00355F80(void *, s32, f32, s32, f32);
extern void func_L06_00350AC8_00355F80(u8 *, u8 *, s32);
extern f32 vec3_dot_us(void *, void *);
extern void func_L01_00458A70_00355F80(void *, f32, f32, f32, f32);
extern void func_L06_00350D70_00355F80(u8 *, u8 *, s32);
extern f32 fast_atan2_us(f32 a, f32 b);
extern f32 angle_add_us(f32, f32);
extern void func_L01_00457590_00355F80(void *, void *, f32);
extern f32 func_L01_0040C040_00355F80(void *, void *);
extern void func_L01_00441FB8_00355F80(u8 *, int, int);
extern void func_L06_00352510_00355F80(void *, s32 *, s32, f32);
extern int func_L06_003502D8_00355F80(u8 *, u8 *, u8 *);
extern s32 func_L06_00350528_00355F80(u8 *, u8 *);
extern void func_L06_00350D10_00355F80(u8 *, u8 *, s32);
extern void func_L06_00350C38_00355F80(u8 *, u8 *, int, int, int);


/* Walking update: heads for a point up to 5 units ahead on the path (or the destination),
   choosing forward or backward gait by where the target is, and aims or relaxes the guns. Detects
   being stuck. Returns 1 on arrival or when it gives up. */
s32 megabot_walk_update_us(struct Moby *moby)
{
    MegabotWalkVars *vars = moby->pvar;
    vu0_v4 dir;
    vu0_v4 pt;
    vu0_v4 near;
    vu0_v4 ahead;
    vu0_v4 start;
    vu0_v4 to_pt;
    vu0_v4 to_home;
    s32 seg;
    f32 t;
    f32 lim;
    f32 f;
    f32 dot;
    f32 mix;
    f32 step;
    f32 here;
    f32 speed;

    start = moby->position;
    if (func_L01_00452EC8_00355F80((u8 *)moby))
        vars->stuck = 0;
    if (vars->speed < 0.0f) {
        lim = -5.0f;
        if (lim < vars->speed)
            lim = vars->speed;
    } else {
        lim = 5.0f;
        if (vars->speed < lim)
            lim = vars->speed;
    }
    seg = vars->seg;
    t = vars->t;
    func_L01_00472C40_00355F80(vars->spline, &pt.x, &seg, &t, vars->path_loops, lim);
    vec_sub_ab(&dir, &pt, &moby->position);
    dir.z = 0.0f;
    vec_set_length_us(&dir, &dir, 1.0f);
    if (func_L06_00352120_00355F80(vars, 0.0f <= vars->speed, seg, &near)) {
        pt = near;
    } else if (vars->queued_state != 0) {
        f = fabs_asm(vars->speed);
        if (f < 20.0f) {
            if (f < 10.0f) {
                pt = vars->end;
            } else {
                mix = (f - 10.0f) / 10.0f;
                if (1.0f < mix)
                    mix = 1.0f;
                else if (mix < 0.0f)
                    mix = 0.0f;
                vec3_lerp_us(&pt, &vars->end, &pt, mix);
                if (vec_distance_xy_us(&moby->position, &pt) < 0.75f) {
                    pt = vars->end;
                    func_L06_00457BC0_00355F80(vars->spline, &moby->position, &vars->seg, &vars->t);
                    vars->speed = func_L06_00457C58_00355F80(vars->spline, vars->seg, vars->t, vars->dest_segment, vars->dest_dist);
                }
            }
        }
    }
    if (moby->behavior == 4) {
        func_L06_00350AC8_00355F80((u8 *)moby, (u8 *)vars, 0x14);
    } else if (vars->armed != 0) {
        vec_sub_ab(&to_pt, &pt, &moby->position);
        vec_set_length_us(&to_pt, &to_pt, 1.0f);
        vec_sub_ab(&to_home, &vars->home, &moby->position);
        vec_set_length_us(&to_home, &to_home, 1.0f);
        dot = vec3_dot_us(&to_pt, &to_home);
        if (moby->cur_seq == 0x14) {
            if (dot < -0.20000000298023224f)
                func_L06_00350AC8_00355F80((u8 *)moby, (u8 *)vars, 0x15);
        } else if (moby->cur_seq == 0x15) {
            if (0.10000000149011612f < dot)
                func_L06_00350AC8_00355F80((u8 *)moby, (u8 *)vars, 0x14);
        } else if (dot < 0.20000000298023224f) {
            func_L06_00350AC8_00355F80((u8 *)moby, (u8 *)vars, 0x15);
        } else {
            func_L06_00350AC8_00355F80((u8 *)moby, (u8 *)vars, 0x14);
        }
    } else if (moby->cur_seq != 5) {
        func_L01_00458A70_00355F80(moby, 0.004166666883975267f, 0.1666666716337204f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,
                          DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        func_L06_00350D70_00355F80((u8 *)moby, (u8 *)vars, 5);
    }
    if (moby->cur_seq == 0x15)
        f = angle_add_us(fast_atan2_us(pt.x - moby->position.x, pt.y - moby->position.y), DEG_TO_RAD(180.0f));
    else
        f = fast_atan2_us(pt.x - moby->position.x, pt.y - moby->position.y);
    func_L01_00457590_00355F80(moby, &pt, f);
    ((MegabotWalkVarsPart *)vars->part)->anim_speed = moby->anim_speed;
    if (vars->collision_flags & 4)
        moby->position.z += 0.009999999776482582f;
    if (func_L01_0040C040_00355F80(&start, &moby->position) < 9.999999747378752e-05f)
        vars->stuck++;
    else
        vars->stuck = 0;
    if (((vars->collision_flags & 0xF) && (vars->unk_108 & 0xF)) || vars->stuck >= 0x2E) {
        if (vars->point_dist < 1.0f) {
            if (0.0f < vars->speed)
                vars->speed = 0.375f;
            else
                vars->speed = -0.375f;
            vars->point_dist = 0.0f;
        } else {
            func_L01_00441FB8_00355F80((u8 *)moby, 8, -1);
            return 1;
        }
    }
    func_L06_00352510_00355F80(&ahead, vars->spline, vars->seg, vars->t);
    here = vec3_dot_us(&moby->position, &dir);
    step = here - vec3_dot_us(&ahead, &dir);
    if (0.0f <= step) {
        speed = vars->speed;
        if (0.0f < speed) {
            speed = speed - step;
            vars->speed = speed;
            if (speed < 0.375f)
                vars->speed = 0.375f;
        } else {
            speed = speed + step;
            vars->speed = speed;
            if (-0.375f < speed)
                vars->speed = -0.375f;
            step = -step;
        }
        func_L01_00472C40_00355F80(vars->spline, &pt.x, &vars->seg, &vars->t, vars->path_loops, step);
    }
    if (vars->armed != 0)
        func_L06_003502D8_00355F80((u8 *)moby, (u8 *)vars, (u8 *)&vars->home);
    else
        func_L06_00350528_00355F80((u8 *)moby, (u8 *)vars);
    if (vars->point_dist < vars->arrive_radius) {
        if (0.0f < vars->speed) {
            if (0.0f < vars->t) {
                vars->seg++;
                if (*vars->spline - 1 < vars->seg)
                    vars->seg = *vars->spline - 1;
                vars->t = 0.0f;
            }
        } else if (0.0f < vars->t) {
            vars->seg--;
            if (vars->seg < 0)
                vars->seg = 0;
            vars->t = 0.0f;
        }
        func_L01_00441FB8_00355F80((u8 *)moby, 3, -1);
        if (vars->armed != 0)
            func_L06_00350D10_00355F80((u8 *)moby, (u8 *)vars, 10);
        else
            func_L06_00350C38_00355F80((u8 *)moby, (u8 *)vars, 2, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355F80 */
