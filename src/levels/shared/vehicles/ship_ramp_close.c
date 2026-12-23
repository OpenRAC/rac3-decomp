#include "common.h"

/* localdecomp:start func_L01_003C7560 */
extern s32 D_L01_001DFB40_003C7560;
extern s32 D_L01_001DEC34;
extern f32 D_L01_001DEC28_003C7560;
extern f32 D_L01_001DEC2C_003C7560;
extern f32 D_L01_001DEC24_003C7560;
extern f32 D_L01_001DEC44_003C7560;
extern f32 D_L01_001DEC48_003C7560;
extern f32 D_L01_001DEC40_003C7560;
__asm__(".extern D_L01_001DFB40_003C7560, 16");
__asm__(".extern D_L01_001DEC34, 4");
__asm__(".extern D_L01_001DEC28_003C7560, 4");
__asm__(".extern D_L01_001DEC2C_003C7560, 4");
__asm__(".extern D_L01_001DEC24_003C7560, 4");
__asm__(".extern D_L01_001DEC44_003C7560, 4");
__asm__(".extern D_L01_001DEC48_003C7560, 4");
__asm__(".extern D_L01_001DEC40_003C7560, 4");
extern s32 func_L01_003C7000(void *, void *);
extern f32 func_L01_00448890(void *, f32, void *, s32, f32, f32, f32);
extern f32 func_003C41A0(f32 *, void *, f32, f32, f32, f32);

/* Raises the ship's ramp by one frame: keeps opening it for a short delay after the close was
   asked (vars +0xA4), then eases its angle and extension back to 0. Returns 1 when both are
   fully closed. */
s32 func_L01_003C7560(void *ship, u8 *vars) {
    if (D_L01_001DFB40_003C7560 - D_L01_001DEC34 < *(s32 *)(vars + 0xA4)) {
        func_L01_003C7000(ship, vars);
    } else {
        func_L01_00448890(vars + 0x674, 0.0f, vars + 0x98, 0,
                          D_L01_001DEC28_003C7560 * 0.017453292f * 0.000400000019f,
                          D_L01_001DEC2C_003C7560 * 0.017453292f * 0.000400000019f,
                          D_L01_001DEC24_003C7560 * 0.017453292f * 0.0200000014f);
        *(f32 *)(vars + 0x694) = *(f32 *)(vars + 0x674);
    }
    func_003C41A0((f32 *)(vars + 0x6A8), vars + 0x9C, 0.0f,
                  D_L01_001DEC44_003C7560 * 0.017453292f * 0.000400000019f,
                  D_L01_001DEC48_003C7560 * 0.017453292f * 0.000400000019f,
                  D_L01_001DEC40_003C7560 * 0.017453292f * 0.0200000014f);
    if (*(f32 *)(vars + 0x674) == 0.0f && *(f32 *)(vars + 0x6A8) == 0.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003C7560 */

/* localdecomp:start func_L01_003C76A0 */
typedef struct { char p0[0xC8]; f32 speed; char p1[0x5F0]; s32 destination; char p2[0x10]; s32 landing_cuboid[8]; s32 b[8]; s32 trigger_cuboid[4]; s32 arrival_path[8]; } State_003C76A0;
extern void func_L01_003C6EF0_003C76A0(void *, State_003C76A0 *);
extern s32 func_L01_003C6860_003C76A0(void *);
extern void func_L01_003C7810_003C76A0(void *, State_003C76A0 *, s32, s32, s32);
extern void func_L01_004450F0_003C76A0(void *, s32, s32);
extern void func_L01_003C54E8_003C76A0(void *, State_003C76A0 *);
extern void func_L01_003C57B0_003C76A0(void *, State_003C76A0 *, s32);
extern void func_L01_003C6E78_003C76A0(void *, State_003C76A0 *);
extern void func_L01_003C5290_003C76A0(void *, State_003C76A0 *);
extern f32 D_L01_001DEC80_003C76A0;
__asm__(".extern D_L01_001DEC80_003C76A0, 4");

/* Sets the ship up for the destination in vars +0x6BC. With fly_in set, an arrival path, and the
   hero not aboard, it starts the flight along that path at the lowest speed; otherwise it puts
   the ship straight on the destination cuboid and opens the ramp. */
void func_L01_003C76A0(void *ship, State_003C76A0 *vars, s32 fly_in) {
    func_L01_003C6EF0_003C76A0(ship, vars);
    if (fly_in && vars->arrival_path[vars->destination] != -1 && !func_L01_003C6860_003C76A0(ship)) {
        func_L01_003C7810_003C76A0(ship, vars, vars->arrival_path[vars->destination], vars->landing_cuboid[vars->destination], 1);
        vars->speed = D_L01_001DEC80_003C76A0 * 0.0200000014f;
        if (vars->trigger_cuboid[vars->destination] != -1) {
            func_L01_004450F0_003C76A0(ship, 1, -1);
        } else {
            func_L01_004450F0_003C76A0(ship, 2, -1);
        }
        func_L01_003C54E8_003C76A0(ship, vars);
    } else {
        vars->speed = 0;
        func_L01_003C57B0_003C76A0(ship, vars, vars->landing_cuboid[vars->destination]);
        if (vars->b[vars->destination]) {
            func_L01_004450F0_003C76A0(ship, 5, -1);
        } else {
            func_L01_004450F0_003C76A0(ship, 4, -1);
        }
        func_L01_003C6E78_003C76A0(ship, vars);
        func_L01_003C5290_003C76A0(ship, vars);
    }
}
/* localdecomp:end func_L01_003C76A0 */

/* localdecomp:start func_L01_003C7810 */
#include "vu0.h"

typedef struct { s32 count; s32 pad[3]; vu0_v4 pts[1]; } Path_003C7810;
extern Path_003C7810 *D_L01_0021F6C0_003C7810[];
extern u8 *D_L01_001E0100_003C7810;
extern f32 D_L01_001DEC70_003C7810;
__asm__(".extern D_L01_001DEC70_003C7810, 4");
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_003C5728_003C7810(void *, void *, void *, void *);

/* Starts a flight along a path. With from_start set the ship is put on the first point facing
   the second; otherwise a lead-in runs from where it is to the first point. A lead-out ends on
   the given cuboid, or, with -1, just continues the last segment. A path point's w holds the
   length of the segment that starts there. */
void func_L01_003C7810(void *ship, void *vars_ptr, s32 path_index, s32 cuboid_index, s32 from_start) {
    u8 *ship_bytes = ship;
    u8 *vars = vars_ptr;
    Path_003C7810 *path;
    vu0_v4 first_leg;
    vu0_v4 last_leg;
    vu0_q qa, qb;
    u8 *cuboid;

    *(s32 *)(vars + 0xC0) = path_index;
    path = D_L01_0021F6C0_003C7810[path_index];
    if (from_start) {
        vu0_v4 *pos = (vu0_v4 *)(ship_bytes + 0x10);
        vu0_v4 *rot = (vu0_v4 *)(ship_bytes + 0xF0);
        *pos = path->pts[0];
        vec_sub_ba(&first_leg, &path->pts[1], &path->pts[0]);
        qzero(rot);
        *(f32 *)(ship_bytes + 0xF8) = func_0038D160(first_leg.x, first_leg.y);
        func_L01_003C5728_003C7810(ship_bytes, vars, pos, rot);
        *(f32 *)(vars + 0xC4) = 0.0f;
        *(vu0_v4 *)(vars + 0x140) = path->pts[0];
        *(f32 *)(vars + 0x14C) = -1.0f;
    } else {
        vu0_v4 *pos = (vu0_v4 *)(ship_bytes + 0x10);
        vu0_v4 *first = &path->pts[0];
        if (func_0038CF00(pos, first) < D_L01_001DEC70_003C7810) {
            *(f32 *)(vars + 0xC4) = 0.0f;
            *(vu0_v4 *)(vars + 0x140) = path->pts[0];
            *(f32 *)(vars + 0x14C) = -1.0f;
        } else {
            *(f32 *)(vars + 0xC4) = -1.0f;
            *(vu0_v4 *)(vars + 0x140) = *pos;
            *(f32 *)(vars + 0x14C) = func_0038CF00(pos, first);
        }
    }
    if (cuboid_index != -1) {
        cuboid = D_L01_001E0100_003C7810 + cuboid_index * 128;
        *(vu0_v4 *)(vars + 0x150) = *(vu0_v4 *)(cuboid + 0x30);
        path->pts[path->count - 1].w = func_0038CF00(cuboid + 0x30, &path->pts[path->count - 1]);
        func_0038CF68(vars + 0x160, cuboid, 10.0f);
        vec_add_ba(vars + 0x160, vars + 0x160, cuboid + 0x30);
        *(f32 *)(vars + 0x15C) = func_0038CF00(vars + 0x160, cuboid + 0x30);
        *(f32 *)(vars + 0x16C) = 5.0f;
    } else {
        vec_sub_ba(&last_leg, &path->pts[path->count - 1], &path->pts[path->count - 2]);
        func_0038CF68(&last_leg, &last_leg, 0.1f);
        path->pts[path->count - 1].w = 0.1f;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(last_leg));
        vec_add_ba(vars + 0x150, &path->pts[path->count - 1], &last_leg);
        *(f32 *)(vars + 0x15C) = 0.1f;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vars + 0x150)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(vars + 0x160)) : "j"(qa));
        *(f32 *)(vars + 0x16C) = 0.1f;
    }
    qzero(vars + 0x130);
}
/* localdecomp:end func_L01_003C7810 */

/* localdecomp:start func_L01_003C7A68 */
extern void func_L01_00477ED0(int, int, float, float, float);
/* Passes the vars' path index, lead-in length and path position to func_L01_00477ED0, which
   returns the distance left to the end of the path, capped at max_distance (-1 without a path). */
void func_L01_003C7A68(void *ship, char *vars, float max_distance) {
    func_L01_00477ED0(*(int *)(vars + 192), 1, *(float *)(vars + 332), *(float *)(vars + 196), max_distance);
}
/* localdecomp:end func_L01_003C7A68 */

/* localdecomp:start func_L01_003C7A98 */
/* Moves a path position on by a distance and returns the new one. The whole part of t is the
   segment and the fraction the way along it; below 0 it is on the lead-in, whose length is at
   vars +0x14C. segment is set to the segment reached (-1 on the lead-in). */
f32 func_L01_003C7A98(u8 *vars, Path_003C7810 *path, s32 *segment, f32 t, f32 dist) {
    f32 move_left = 1.0f;
    f32 step;
    f32 k;
    while (move_left > 0.0f) {
        if (t < 0.0f) {
            *segment = -1;
            step = dist / *(f32 *)(vars + 0x14C) * move_left;
            if (t + step >= 0.0f) {
                *segment = 0;
                k = (0.0f - t) / step;
                move_left -= k * move_left;
                t = 0.0f;
            } else {
                t += step;
                move_left = 0.0f;
            }
        } else {
            s32 i = (s32)t;
            f32 frac;
            *segment = i;
            step = dist / path->pts[i].w * move_left;
            frac = t + step - (f32)i;
            if (frac >= 1.0f && i < path->count - 1) {
                k = (step - (frac - 1.0f)) / step;
                t += step * k;
                move_left -= k * move_left;
                *segment = (s32)t;
            } else {
                t += step;
                move_left = 0.0f;
            }
        }
    }
    return t;
}
/* localdecomp:end func_L01_003C7A98 */

/* localdecomp:start func_L01_003C7BC0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 count;
    u128_t e[1];
} L_003C7BC0;
extern void func_0038CDF8(u8 *, u128_t *, u128_t *);

/* Returns the quadword p points at. */
static inline u128_t quad_003C7BC0(u128_t *point) {
    return *point;
}

/* Picks the two points around a segment, using the lead-in point (vars +0x140) before the path
   and the lead-out points (+0x150, +0x160) past its end, and passes them to func_0038CDF8 to
   write the position between them into out. The fraction is not a declared argument here; it is
   left in its float register. */
void func_L01_003C7BC0(u8 *vars, L_003C7BC0 *path, s32 segment, u8 *out) {
    u128_t from;
    u128_t to;
    s32 n = path->count;
    if (segment >= n) {
        from = quad_003C7BC0((u128_t *)(vars + 0x150));
        to = quad_003C7BC0((u128_t *)(vars + 0x160));
    } else if (segment == n - 2) {
        from = quad_003C7BC0(&path->e[segment]);
        to = quad_003C7BC0(&path->e[segment + 1]);
    } else if (segment == n - 1) {
        from = quad_003C7BC0(&path->e[segment]);
        to = quad_003C7BC0((u128_t *)(vars + 0x150));
    } else {
        if (segment < 0) {
            from = quad_003C7BC0((u128_t *)(vars + 0x140));
        } else {
            from = quad_003C7BC0(&path->e[segment]);
        }
        to = quad_003C7BC0(&path->e[segment + 1]);
    }
    func_0038CDF8(out, &from, &to);
}
/* localdecomp:end func_L01_003C7BC0 */

/* localdecomp:start func_L01_003C7C80 */
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 D_L01_001DECC8;
extern f32 D_L01_001DECCC;
extern f32 D_L01_001DECD0;
__asm__(".extern D_L01_001DECC8, 4");
__asm__(".extern D_L01_001DECCC, 4");
__asm__(".extern D_L01_001DECD0, 4");

/* Works out the lean of the ship from its movement this frame (position minus prev_pos, its
   length capped): the part along the matrix's second row gives roll and the part along its
   forward row gives pitch. */
void func_L01_003C7C80(u8 *ship, void *unused, vu0_v4 prev_pos, f32 *roll, f32 *pitch) {
    vu0_v4 motion;
    vec_sub_ab(&motion, ship + 0x10, &prev_pos);
    if (func_0038CEA8(&motion) > D_L01_001DECC8) {
        func_0038CF68(&motion, &motion, D_L01_001DECC8);
    }
    *roll = func_0038CE68(&motion, ship + 0xD0) * D_L01_001DECCC;
    *pitch = func_0038CE68(&motion, ship + 0xC0) * D_L01_001DECD0;
}
/* localdecomp:end func_L01_003C7C80 */

/* localdecomp:start func_L01_003C7D38 */
extern f32 D_L01_001DEC74_003C7D38;
extern f32 D_L01_001DEC7C_003C7D38;
extern f32 D_L01_001DEC80_003C7D38;
extern f32 D_L01_001DEC84_003C7D38;
extern f32 D_L01_001DEC88_003C7D38;
extern f32 D_L01_001DEC90_003C7D38;
extern f32 D_L01_001DEC94_003C7D38;
extern f32 D_L01_001DEC98_003C7D38;
extern f32 D_L01_001DEC9C_003C7D38;
extern f32 D_L01_001DECA0_003C7D38;
extern f32 D_L01_001DECA4_003C7D38;
extern f32 D_L01_001DECA8_003C7D38;
extern f32 D_L01_001DECAC_003C7D38;
extern f32 D_L01_001DECB0_003C7D38;
extern f32 D_L01_001DECB4_003C7D38;
extern f32 D_L01_001DECB8_003C7D38;
extern f32 D_L01_001DECBC_003C7D38;
extern f32 D_L01_001DECC0_003C7D38;
extern s32 D_L01_001DECD4_003C7D38;
__asm__(".extern D_L01_001DEC74_003C7D38, 4");
__asm__(".extern D_L01_001DEC7C_003C7D38, 4");
__asm__(".extern D_L01_001DEC80_003C7D38, 4");
__asm__(".extern D_L01_001DEC84_003C7D38, 4");
__asm__(".extern D_L01_001DEC88_003C7D38, 4");
__asm__(".extern D_L01_001DEC90_003C7D38, 4");
__asm__(".extern D_L01_001DEC94_003C7D38, 4");
__asm__(".extern D_L01_001DEC98_003C7D38, 4");
__asm__(".extern D_L01_001DEC9C_003C7D38, 4");
__asm__(".extern D_L01_001DECA0_003C7D38, 4");
__asm__(".extern D_L01_001DECA4_003C7D38, 4");
__asm__(".extern D_L01_001DECA8_003C7D38, 4");
__asm__(".extern D_L01_001DECAC_003C7D38, 4");
__asm__(".extern D_L01_001DECB0_003C7D38, 4");
__asm__(".extern D_L01_001DECB4_003C7D38, 4");
__asm__(".extern D_L01_001DECB8_003C7D38, 4");
__asm__(".extern D_L01_001DECBC_003C7D38, 4");
__asm__(".extern D_L01_001DECC0_003C7D38, 4");
__asm__(".extern D_L01_001DECD4_003C7D38, 4");
extern f32 func_L01_003C7A68_003C7D38(void *, char *, float);
extern f32 func_L01_003C7A98_003C7D38(u8 *, Path_003C7810 *, s32 *, f32, f32);
extern void func_L01_003C7BC0_003C7D38(u8 *, Path_003C7810 *, s32, u8 *, f32);
extern void func_L01_003C7C80_003C7D38(u8 *, void *, vu0_v4, f32 *, f32 *);
extern Path_003C7810 *D_L01_0021F6C0_003C7D38[];
extern u8 *D_L01_001E0100_003C7D38;
extern f32 func_0038CED8(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);

/* Flies the ship one frame along its path. It is faster when the path runs the way the ship
   faces, slows to stop at the end, and eases roll, pitch and yaw, taking them from the
   destination cuboid near the end (state 3) and on the lead-in. Returns 0 while flying, 2 at the
   end once the rotation matches the cuboid's, and 1 at the end while still turning. */
s32 func_L01_003C7D38(u8 *ship, u8 *vars) {
    vu0_v4 heading;
    vu0_v4 prev_pos;
    vu0_v4 wanted_rot;
    vu0_v4 look_point;
    vu0_v4 to_look_point;
    f32 unused;
    s32 segment;
    Path_003C7810 *path;
    u8 *cuboid;
    f32 k, t, t2, t3, v, frac, lim1, lim2, lim3, lim4, lim5, a, h;
    s32 result, clamped, off;
    u8 *e;

    e = vars + *(s32 *)(vars + 0x6BC) * 4;
    off = *(s32 *)(e + 0x6D0) * 128;
    prev_pos = *(vu0_v4 *)(ship + 0x10);
    path = D_L01_0021F6C0_003C7D38[*(s32 *)(vars + 0xC0)];
    cuboid = D_L01_001E0100_003C7D38 + off;
    h = func_L01_003C7A68_003C7D38(ship, vars, D_L01_001DEC74_003C7D38);
    t = *(f32 *)(vars + 0xC4);
    if (t < 0.0f) {
        vec_sub_ab(&heading, &path->pts[0], vars + 0x140);
    } else {
        segment = (s32)t;
        if (segment == path->count - 1) {
            vec_sub_ab(&heading, vars + 0x150, &path->pts[segment]);
        } else {
            vec_sub_ab(&heading, &path->pts[segment + 1], &path->pts[segment]);
        }
    }
    func_0038CF68(&heading, &heading, 1.0f);
    a = func_0038CE68(&heading, ship + 0xC0);
    if (a <= 0.0f) {
        t3 = D_L01_001DEC88_003C7D38;
        a = D_L01_001DEC80_003C7D38;
    } else {
        a = a * D_L01_001DEC7C_003C7D38;
        if (1.0f < a) {
            a = 1.0f;
        }
        k = D_L01_001DEC80_003C7D38 + (D_L01_001DEC74_003C7D38 - D_L01_001DEC80_003C7D38) * a;
        t3 = D_L01_001DEC88_003C7D38 + (D_L01_001DEC84_003C7D38 - D_L01_001DEC88_003C7D38) * a;
        a = k;
    }
    unused = 0.0f;
    result = 0;
    func_003C41A0(&unused, vars + 0xC8, h, t3 * 0.000400000019f, t3 * 0.000400000019f, a * 0.0200000014f);
    t2 = func_L01_003C7A98_003C7D38(vars, path, &segment, *(f32 *)(vars + 0xC4), *(f32 *)(vars + 0xC8));
    *(f32 *)(vars + 0xC4) = t2;
    clamped = 0;
    if (!(segment < path->count - 1)) {
        segment = path->count - 1;
        clamped = 1;
    }
    frac = t2 - (f32)segment;
    if (clamped) {
        if (1.0f <= frac) {
            frac = 1.0f;
            result = 2;
            *(f32 *)(vars + 0xC4) = t2 - *(f32 *)(vars + 0xC8) / path->pts[segment].w;
        }
    }
    func_L01_003C7BC0_003C7D38(vars, path, segment, ship + 0x10, frac);
    if (ship[0x20] == 3 && !(segment < path->count - D_L01_001DECD4_003C7D38)) {
        func_L01_003C7C80_003C7D38(ship, vars, prev_pos, &wanted_rot.x, &wanted_rot.y);
        wanted_rot.x = -wanted_rot.x;
        wanted_rot.y = -wanted_rot.y;
        wanted_rot.x = func_0038DAB8(wanted_rot.x, *(f32 *)(cuboid + 0x70));
        lim1 = D_L01_001DECA0_003C7D38 * 0.017453292f;
        if (lim1 < wanted_rot.y) {
            wanted_rot.y = lim1;
        } else if (wanted_rot.y < -lim1) {
            wanted_rot.y = -lim1;
        }
        wanted_rot.y = func_0038DAB8(wanted_rot.y, *(f32 *)(cuboid + 0x74));
        wanted_rot.z = *(f32 *)(cuboid + 0x78);
    } else if ((*(f32 *)(vars + 0x14C) > 0.0f && segment == -1) || (*(f32 *)(vars + 0x14C) < 0.0f && segment == 0)) {
        func_L01_003C7C80_003C7D38(ship, vars, prev_pos, &wanted_rot.x, &wanted_rot.y);
        wanted_rot.x = func_0038DAB8(wanted_rot.x, *(f32 *)(cuboid + 0x70));
        lim2 = D_L01_001DECA0_003C7D38 * 0.017453292f;
        if (lim2 < wanted_rot.y) {
            wanted_rot.y = lim2;
        } else if (wanted_rot.y < -lim2) {
            wanted_rot.y = -lim2;
        }
        wanted_rot.y = func_0038DAB8(wanted_rot.y, *(f32 *)(cuboid + 0x74));
        wanted_rot.z = *(f32 *)(ship + 0xF8);
    } else {
        /* In open flight the nose follows a point further along the path, further the faster the
           ship goes. */
        v = *(f32 *)(vars + 0xC8) * D_L01_001DEC90_003C7D38;
        if (D_L01_001DEC94_003C7D38 < v) {
            v = D_L01_001DEC94_003C7D38;
        } else if (v < D_L01_001DEC98_003C7D38) {
            v = D_L01_001DEC98_003C7D38;
        }
        t3 = func_L01_003C7A98_003C7D38(vars, path, &segment, *(f32 *)(vars + 0xC4), v);
        segment = (s32)t3;
        func_L01_003C7BC0_003C7D38(vars, path, segment, (u8 *)&look_point, t3 - (f32)segment);
        vec_sub_ab(&to_look_point, &look_point, ship + 0x10);
        wanted_rot.x = 0.0f;
        v = func_0038CED8(&to_look_point);
        wanted_rot.y = -func_0038D160(v, to_look_point.z);
        lim3 = D_L01_001DECA0_003C7D38 * 0.017453292f;
        if (lim3 < wanted_rot.y) {
            wanted_rot.y = lim3;
        } else if (wanted_rot.y < -lim3) {
            wanted_rot.y = -lim3;
        }
        wanted_rot.z = func_0038D160(to_look_point.x, to_look_point.y);
    }
    lim4 = 0.017453292f;
    func_L01_00448890(ship + 0xF4, wanted_rot.y, vars + 0x134, 0, D_L01_001DECA4_003C7D38 * lim4 * 0.000400000019f,
                      D_L01_001DECA4_003C7D38 * lim4 * 0.000400000019f, D_L01_001DECA8_003C7D38 * lim4 * 0.0200000014f);
    func_L01_00448890(ship + 0xF8, wanted_rot.z, vars + 0x138, 0, D_L01_001DECAC_003C7D38 * lim4 * 0.000400000019f,
                      D_L01_001DECAC_003C7D38 * lim4 * 0.000400000019f, D_L01_001DECB0_003C7D38 * lim4 * 0.0200000014f);
    wanted_rot.x = func_0038DAB8(wanted_rot.x, *(f32 *)(vars + 0x138) * *(f32 *)(vars + 0xC8) * D_L01_001DECC0_003C7D38);
    lim5 = D_L01_001DECB4_003C7D38 * lim4;
    if (lim5 < wanted_rot.x) {
        wanted_rot.x = lim5;
    } else if (wanted_rot.x < -lim5) {
        wanted_rot.x = -lim5;
    }
    func_L01_00448890(ship + 0xF0, wanted_rot.x, vars + 0x130, 0, D_L01_001DECBC_003C7D38 * 0.017453292f * 0.000400000019f,
                      D_L01_001DECBC_003C7D38 * 0.017453292f * 0.000400000019f, D_L01_001DECB8_003C7D38 * 0.017453292f * 0.0200000014f);
    *(vu0_q *)&wanted_rot = *(vu0_q *)(cuboid + 0x70);
    if (result == 2) {
        if (D_L01_001DEC9C_003C7D38 < fabs_asm(func_0038DBA0(*(f32 *)(ship + 0xF0), wanted_rot.x))) {
            result = 1;
        } else if (D_L01_001DEC9C_003C7D38 < fabs_asm(func_0038DBA0(*(f32 *)(ship + 0xF4), wanted_rot.y))) {
            result = 1;
        } else if (D_L01_001DEC9C_003C7D38 < fabs_asm(func_0038DBA0(*(f32 *)(ship + 0xF8), wanted_rot.z))) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L01_003C7D38 */

/* localdecomp:start func_L01_003C8400 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C8400;
typedef struct { f32 x, y; } V2_003C8400;
typedef struct { f32 v[3]; } V3_003C8400;
typedef struct { u8 pad[8]; u8 b8; } O_003C8400;
typedef struct { u8 pad[0x58]; O_003C8400 *tab[6]; } Own_003C8400;
__asm__(".extern D_L01_001DEE78, 4");
__asm__(".extern D_L01_001DEE7C, 4");
__asm__(".extern D_L01_001DEE90, 4");
__asm__(".extern D_L01_001DEE5C, 4");
__asm__(".extern D_L01_001DEE60, 4");
__asm__(".extern D_L01_001DEEB0, 4");
__asm__(".extern D_L01_001DEE80, 4");
__asm__(".extern D_L01_001DEEF0, 4");
__asm__(".extern D_L01_001DEE70, 4");
__asm__(".extern D_L01_001DEE74, 4");
__asm__(".extern D_L01_001DEE64, 4");
__asm__(".extern D_L01_001DEE68, 4");
__asm__(".extern D_L01_001DEF10, 4");
extern s32 D_L01_001DEE78;
extern s32 D_L01_001DEE7C;
extern s32 D_L01_001DEE90;
extern s32 D_L01_001DEE5C;
extern s32 D_L01_001DEE60;
extern s32 D_L01_001DEEB0;
extern f32 D_L01_001DEE80;
extern s32 D_L01_001DEEF0;
extern f32 D_L01_001DEE70;
extern f32 D_L01_001DEE74;
extern s32 D_L01_001DEE64;
extern s32 D_L01_001DEE68;
extern s32 D_L01_001DEF10;
extern s32 D_L01_001DEEA0_003C8400;
extern V4_003C8400 D_L01_002BB450[];
extern s32 D_L01_001E2240_003C8400;
extern V2_003C8400 D_L01_001E2280_003C8400;
extern s32 D_L01_001E2270_003C8400;
extern V4_003C8400 D_L01_001E29E0_003C8400[];
extern V4_003C8400 D_L01_001E29C0_003C8400[];
extern s32 D_L01_001DFB40_003C8400;
extern void func_003A9440(s32, unsigned long);
extern void func_0038C750(void);
extern s32 func_00382468();
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CC88();
extern long func_00389598(s32);
extern void func_003D3A24();
extern f32 func_0038CF00(void *, void *);
extern void func_00389478();
/* Draws the exhaust of the ship's six thrusters: for each, a series of fading quads drifting
   away from the nozzle, followed by the same quads textured with a shifted copy of the screen,
   probably a heat haze. Also gives the six glow particles a random byte at +8. */
void func_L01_003C8400(u8 *ship, u8 *vars) {
    V4_003C8400 m0, m10, m20, m30;
    V4_003C8400 m40[4];
    s32 anim_frame;
    V4_003C8400 *e;
    V2_003C8400 *dst;
    f32 lim;
    s32 n;
    f32 u;
    s32 i;
    s32 j;
    s32 k;
    O_003C8400 **tab;
    f32 s;
    s32 col;
    f32 t;
    func_003A9440(8, 5);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1);
    func_0038C750();
    n = D_L01_001DEE78 / D_L01_001DEE7C;
    anim_frame = (D_L01_001DFB40_003C8400 + n) % D_L01_001DEE78;
    anim_frame = D_L01_001DFB40_003C8400 + anim_frame / n * n;
    for (i = 0; i < 6; i++) {
        if (((Own_003C8400 *)vars)->tab[i] != 0) {
            ((Own_003C8400 *)vars)->tab[i]->b8 = func_00382468(0xFF);
        }
        func_0038D000(&m0, &D_L01_002BB450[i], ship + 0xC0);
        vec_add_ab(&m0, &m0, ship + 0x10);
        for (j = 0; j < D_L01_001DEE7C; j++) {
            e = &D_L01_002BB450[i];
            t = (f32)((anim_frame + D_L01_001DEE78 / D_L01_001DEE7C * j) % D_L01_001DEE78) / (f32)D_L01_001DEE78;
            if (0.0f < e->y) func_0038D000(&m10, &D_L01_001DEE90, ship + 0xC0);
            else func_0038D000(&m10, &D_L01_001DEEA0_003C8400, ship + 0xC0);
            func_0038CE20((f32 *)&m10, &m10, t);
            vec_add_ab(&m30, &m0, &m10);
            u = 1.0f;
            col = func_0038DBD8(D_L01_001DEE5C, D_L01_001DEE60, t);
            for (k = 0; k < 4; k++) {
                V4_003C8400 *pm = &((V4_003C8400 *)&D_L01_001DEEB0)[k];
                s32 *pf = &(&D_L01_001E2270_003C8400)[k];
                *pf = col;
                m20 = *pm;
                s = D_L01_001DEE80 * t + u;
                m20.y *= s;
                m20.z *= s;
                func_0038D000(&m40[k], &m20, D_L01_001E29E0_003C8400);
                vec_add_ab(&m40[k], &m40[k], &m30);
                func_0038CC88(&((V3_003C8400 *)&D_L01_001E2240_003C8400)[k], &m40[k], 0xC);
                dst = &(&D_L01_001E2280_003C8400)[k];
                {
                    f32 *a = (f32 *)&((V2_003C8400 *)&D_L01_001DEEF0)[k], *b = (f32 *)dst;
                    s32 c;
                    for (c = 1; c != -1; c--) *b++ = *a++;
                }
            }
            func_003A9440(6, func_00389598(0x3B));
            func_003A9440(0x42, 0x800000006AUL);
            func_003D3A24(4, &D_L01_001E2240_003C8400, &D_L01_001E2270_003C8400, &D_L01_001E2280_003C8400, 1);
            u = D_L01_001DEE70 * (1.0f / (func_0038CF00(&m30, D_L01_001E29C0_003C8400) + 1.0f));
            lim = D_L01_001DEE74;
            if (lim < u) u = lim;
            else if (u < -lim) u = -lim;
            col = func_0038DBD8(D_L01_001DEE64, D_L01_001DEE68, t);
            for (k = 0; k < 4; k++) {
                (&D_L01_001E2270_003C8400)[k] = col;
                func_00389478(&m40[k], &(&D_L01_001E2280_003C8400)[k], &((f32 *)&D_L01_001E2280_003C8400 + 1)[k * 2]);
                (&D_L01_001E2280_003C8400)[k].x += ((V2_003C8400 *)&D_L01_001DEF10)[k].x * u;
                ((f32 *)&D_L01_001E2280_003C8400 + 1)[k * 2] += ((V2_003C8400 *)((f32 *)&D_L01_001DEF10 + 1))[k].x * u;
            }
            func_003A9440(6, func_00389598(-1));
            func_003A9440(0x42, 0x8000000054UL);
            func_003D3A24(4, &D_L01_001E2240_003C8400, &D_L01_001E2270_003C8400, &D_L01_001E2280_003C8400, 1);
        }
    }
}
/* localdecomp:end func_L01_003C8400 */

/* localdecomp:start func_L01_003C88E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C88E0;
typedef struct { u8 pad[0x70]; u8 *a[4]; u8 *b[4]; } Own_003C88E0;
extern f32 D_L01_001DEC74;
__asm__(".extern D_L01_001DEC74, 4");
extern f32 D_L01_001DEDB0;
__asm__(".extern D_L01_001DEDB0, 4");
extern f32 D_L01_001DEDB4;
__asm__(".extern D_L01_001DEDB4, 4");
extern f32 D_L01_001DEF68;
__asm__(".extern D_L01_001DEF68, 4");
extern f32 D_L01_001DEF6C;
__asm__(".extern D_L01_001DEF6C, 4");
extern f32 D_L01_001DEF40;
__asm__(".extern D_L01_001DEF40, 4");
extern f32 D_L01_001DEF44;
__asm__(".extern D_L01_001DEF44, 4");
extern f32 D_L01_001DEF48;
__asm__(".extern D_L01_001DEF48, 4");
extern f32 D_L01_001DEF4C;
__asm__(".extern D_L01_001DEF4C, 4");
extern f32 D_L01_001DEF58;
__asm__(".extern D_L01_001DEF58, 4");
extern f32 D_L01_001DEF5C;
__asm__(".extern D_L01_001DEF5C, 4");
extern f32 D_L01_001DEF60;
__asm__(".extern D_L01_001DEF60, 4");
extern f32 D_L01_001DEF64;
__asm__(".extern D_L01_001DEF64, 4");
extern s32 D_L01_001DEF34;
__asm__(".extern D_L01_001DEF34, 4");
extern s32 D_L01_001DEF38;
__asm__(".extern D_L01_001DEF38, 4");
extern s32 D_L01_001DEF3C;
__asm__(".extern D_L01_001DEF3C, 4");
extern s32 D_L01_001DEF50;
__asm__(".extern D_L01_001DEF50, 4");
extern s32 D_L01_001DEF54;
__asm__(".extern D_L01_001DEF54, 4");
extern s32 D_L01_001DEF30;
__asm__(".extern D_L01_001DEF30, 4");
extern s32 D_L01_001DEDA0;
__asm__(".extern D_L01_001DEDA0, 4");
extern s32 D_L01_001DED60;
__asm__(".extern D_L01_001DED60, 4");
extern s32 D_L01_001DBCA0_003C88E0;
__asm__(".extern D_L01_001DBCA0_003C88E0, 4");
extern s32 D_L01_001DFB40_003C88E0;
extern s32 D_L01_001DBCA0_3C88E0;
__asm__(".extern D_L01_001DBCA0_3C88E0, 16");
extern s32 func_00382468_003C88E0(s32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_0038DC20(f32, void *);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);
/* Draws four engine flames as animated ring fans when their point is in view. Their length grows
   with the ship's speed against its top speed; the first pair and the second pair use their own
   sizes. */
void func_L01_003C88E0(u8 *ship, u8 *vars) {
    V4_003C88E0 q;
    V4_003C88E0 m0[3];
    V4_003C88E0 m30;
    V4_003C88E0 m40[3];
    V4_003C88E0 m70;
    f32 thrust, phase, t, s, w;
    s32 i, j, n, colour, alpha, lo;
    u8 ob;
    for (i = 0; i < 4; i++) {
        if (((Own_003C88E0 *)vars)->a[i] != 0) ((Own_003C88E0 *)vars)->a[i][8] = func_00382468_003C88E0(0xFF);
        if (((Own_003C88E0 *)vars)->b[i] != 0) ((Own_003C88E0 *)vars)->b[i][8] = func_00382468_003C88E0(0xFF);
    }
    thrust = *(f32 *)(vars + 0xC8) / (D_L01_001DEC74 * 0.020000001f);
    func_0038D000(&q, &D_L01_001DEDA0, ship + 0xC0);
    vec_add_ab(&q, &q, ship + 0x10);
    q.w = D_L01_001DEDB0;
    if (func_0038DC20(D_L01_001DEDB4, &q) != -1) {
        thrust = (thrust - D_L01_001DEF68) / (D_L01_001DEF6C - D_L01_001DEF68);
        D_L01_001DBCA0_003C88E0 = D_L01_001DBCA0_3C88E0 | 1;
        if (1.0f < thrust) thrust = 1.0f;
        else if (thrust < 0.1f) thrust = 0.1f;
        phase = (f32)(D_L01_001DFB40_003C88E0 % D_L01_001DEF34) / (f32)D_L01_001DEF34;
        func_003A9440(8, 0);
        func_003A9440(0x47, 0x513F1);
        for (i = 0; i < 4; i++) {
            if (((Own_003C88E0 *)vars)->a[i] != 0) ((Own_003C88E0 *)vars)->a[i][8] = func_00382468_003C88E0(0xFF);
            if (((Own_003C88E0 *)vars)->b[i] != 0) ((Own_003C88E0 *)vars)->b[i][8] = func_00382468_003C88E0(0xFF);
            m0[0] = *(V4_003C88E0 *)(ship + 0xD0);
            m0[1] = *(V4_003C88E0 *)(ship + 0xE0);
            m0[2] = *(V4_003C88E0 *)(ship + 0xC0);
            func_0038D000(&m30, &((V4_003C88E0 *)&D_L01_001DED60)[i], ship + 0xC0);
            vec_add_ab(&m30, &m30, ship + 0x10);
            for (j = 0; j < D_L01_001DEF3C; j++) {
                n = D_L01_001DEF38;
                t = (f32)((D_L01_001DFB40_003C88E0 + n / D_L01_001DEF3C * j) % n) / (f32)n;
                ob = i & 1;
                if (ob) {
                    t += 0.5f;
                    if (1.0f < t) t -= 1.0f;
                }
                t = t * t;
                if (i < 2) {
                    w = (D_L01_001DEF44 - D_L01_001DEF40) * t * thrust + D_L01_001DEF40;
                    s = (D_L01_001DEF4C - D_L01_001DEF48) * t + D_L01_001DEF48;
                } else {
                    w = (D_L01_001DEF5C - D_L01_001DEF58) * t * thrust + D_L01_001DEF58;
                    s = (D_L01_001DEF64 - D_L01_001DEF60) * t + D_L01_001DEF60;
                }
                colour = func_0038DBD8(D_L01_001DEF50, D_L01_001DEF54, t);
                lo = colour & 0xFFFFFF;
                alpha = (s32)((f32)((u32)(colour & 0xFF000000) >> 24) * thrust);
                colour = lo | (alpha << 24);
                func_0038CE20(&m40[0], &m0[0], s);
                func_0038CE20(&m40[1], &m0[1], s);
                func_0038CE20(&m40[2], &m0[2], w);
                vec_sub_ab(&m70, &m30, &m40[2]);
                func_003D9740(m40, D_L01_001DEF30, colour, 4, 1, phase + t + (f32)(i & 1) * 0.5f);
            }
        }
    }
}
/* localdecomp:end func_L01_003C88E0 */

/* localdecomp:start func_L01_003C8D60 */
extern void func_L01_003C8400(u8 *, u8 *);
extern void func_L01_003C88E0(u8 *, u8 *);
extern void func_003A9440(s32, unsigned long);

/* Draw callback of the ship: draws its exhaust and engine flames, then puts two GS registers
   back. */
void func_L01_003C8D60(u8 *ship) {
    u8 *vars = *(u8 **)(ship + 104);

    func_L01_003C8400(ship, vars);
    func_L01_003C88E0(ship, vars);
    func_003A9440(8, 0);
    func_003A9440(71, 0x5360B);
}
/* localdecomp:end func_L01_003C8D60 */
