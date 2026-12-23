#include "common.h"

/* declared by functions of L40_00426B60.c, which this file was cut from */
extern f32 func_L01_0040E548(void *a, void *b);
extern u8 *func_L39_0061D7B0(void *);

/* localdecomp:start func_L40_004272D0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_004272D0;
typedef struct {
    u8 pad0[0x1F8];
    f32 a[1];
} D_004272D0;
typedef struct {
    u8 pad0[0x80];
    u8 j80[0x60];
    f32 fE0;
    f32 fE4;
    f32 fE8;
    u8 padEC[0x200 - 0xEC];
    V_004272D0 p200;
    V_004272D0 p210;
    u8 pad220[0x10];
    u8 *m230;
    u8 pad234[0x274 - 0x234];
    f32 f274;
    f32 f278;
    s32 f27C;
    u8 pad280[0x2A0 - 0x280];
    s32 f2A0;
} P_004272D0;

extern D_004272D0 D_L40_00357260;
extern u8 D_L40_003BFE20[];
extern f32 *func_00382348(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* gatling_aim_step: tracks the target with the turret's barrel: takes the target's position (a player aimed at slightly ahead, or at the player's lowered hit point when he is in the state 4 or +0x24FD set), smooths it from the last frame's
 * (faster with the team's node share D_L40_00357260 +0x00) and sets the aim angles pVar +0xE0 (pitch, clamped to +-0.61 rad) and +0xE8 (yaw), then drives the joint layer (+0x80). With no target it levels the barrel.
 * @param turret the turret moby */
void func_L40_004272D0(u8 *turret) {
    V_004272D0 aim_point;
    V_004272D0 unsmoothed_point;
    V_004272D0 delta;
    u32 buf[2];
    P_004272D0 *vars;
    f32 *damage_record;
    u8 *player;
    u8 *target_guber;
    f32 f;
    f32 blend;
    s32 state;

    vars = *(P_004272D0 **)(turret + 0x68);
    if (vars->m230 != 0 && vars->f2A0 == 0) {
        player = 0;
        damage_record = func_00382348(vars->m230);
        aim_point = *(V_004272D0 *)(vars->m230 + 0x10);
        target_guber = func_L39_0061D7B0(vars->m230);
        if (target_guber != 0 && (target_guber[3] & 0xF) == 0) {
            player = target_guber;
        }
        f = 0.0f;
        if (damage_record != 0 && player != 0) {
            func_0038CE20(&delta, vars->m230 + 0xE0, damage_record[4] * -0.4f);
            vec_add_ab(&aim_point, &aim_point, &delta);
            {
                u8 *state_byte = player + 0x19E4;
                u8 *decoded;
                s32 m;
                s32 k;
                s32 n;
                s32 i;
                long t;

                t = *state_byte;
                state = 0;
                if (t != 0) {
                    n = *state_byte;
                    m = n + 1;
                    k = ((s32)state_byte - n) & 7;
                    decoded = (u8 *)buf;
                    for (i = 0; i < 40; i += 5) {
                        *decoded++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
                    }
                    buf[0] ^= (u32)state_byte;
                    buf[1] ^= buf[0];
                    state = buf[1];
                }
            }
            if ((state ^ 4) == 0 || player[0x24FD] != 0) {
                f = -0.25f;
            }
        }
        unsmoothed_point = aim_point;
        if (func_L01_0040E548(&vars->p210, &aim_point) < 0.0001f) {
            if (damage_record != 0) {
                aim_point = *(V_004272D0 *)(vars->m230 + 0x10);
                func_0038CE20(&delta, vars->m230 + 0xE0, damage_record[4] + f);
            } else {
                vars->p200.x = ((f32 *)vars->m230)[0] * 0.0009765625f;
                vars->p200.y = ((f32 *)vars->m230)[1] * 0.0009765625f;
                vars->p200.z = ((f32 *)vars->m230)[2] * 0.0009765625f;
                vars->p200.w = 0.0f;
                goto store;
            }
        } else {
            vec_sub_ab(&delta, &aim_point, &vars->p210);
            f = 1.0f;
            blend = D_L40_00357260.a[vars->f27C] * 4.5f;
            if (blend < f) {
                blend = f;
            }
            func_0038CE20(&delta, &delta, blend);
            if (player != 0) {
                if (f < delta.z) {
                    delta.z = f;
                } else if (delta.z < -1.0f) {
                    delta.z = -1.0f;
                }
            }
        }
        vec_add_ab(&aim_point, &aim_point, &delta);
store:
        vars->p210 = unsmoothed_point;
        vars->p200 = aim_point;
        func_003C2F58(turret, 0, &delta);
        vars->fE0 = -func_0038D160(func_0038CF38(&vars->p200, &delta), delta.z - vars->p200.z);
        vars->fE8 = func_0038DAB8(func_0038D160(delta.x - vars->p200.x, delta.y - vars->p200.y),
                               -(*(f32 *)(turret + 0xF8) - 1.5707964f));
        if (0.61086524f < vars->fE0) {
            vars->fE0 = 0.61086524f;
        }
        if (vars->fE0 < -0.61086524f) {
            vars->fE0 = -0.61086524f;
        }
    } else {
        qzero(&vars->fE0);
    }
    func_L01_0044E850(turret, vars->j80, 0, (vars->f274 + D_L40_00357260.a[vars->f27C] * 0.009f) * 1.44f,
                      vars->f278 * 1.44f);
}
/* localdecomp:end func_L40_004272D0 */

/* localdecomp:start func_L40_004276F0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004276F0;
typedef struct {
    V_004276F0 v[4];
    s32 c[4];
    s32 z0;
    s32 z1;
    s32 z2;
    f32 g0;
    f32 g1;
    s32 z3;
    f32 g2;
    f32 g3;
    u8 pad70[0x20];
} S_004276F0;

extern f32 func_L39_005B4410(f32, f32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);
__asm__(".extern D_L40_002477CC, 4");
extern f32 D_L40_002477CC;
extern V_004276F0 D_L40_00249F40;

/* gatling_draw_beam: draws the gatling turret's muzzle flash as six stacked quads (fx_quad_draw) built from the muzzle joint matrix (moby_joint_matrix, joint 3), stretched by random lengths (0.75..0.95 wide, 2..2.5 long) towards the camera.
 * @param turret the turret moby */
void func_L40_004276F0(void *turret) {
    V_004276F0 quad_matrix[4];
    V_004276F0 joint_matrix[4];
    V_004276F0 offset;
    S_004276F0 quad;
    f32 width;
    f32 length;
    s32 i;

    width = func_L39_005B4410(0.75f, 0.95f);
    length = func_L39_005B4410(2.0f, 2.5f);
    func_003C2EC0(turret, 3, joint_matrix);
    func_0038CF68(&offset, &joint_matrix[1], D_L40_002477CC);
    vec_add_ba(&joint_matrix[3], &joint_matrix[3], &offset);
    func_0038CF68(&quad_matrix[0], &joint_matrix[1], -1.0f);
    vec_sub_ba(&quad_matrix[1], &D_L40_00249F40, &joint_matrix[3]);
    func_0038CE90(&quad_matrix[2], &quad_matrix[1], &quad_matrix[0]);
    func_0038CF68(&quad_matrix[2], &quad_matrix[2], width);
    func_0038CF68(&quad_matrix[0], &quad_matrix[0], length);
    quad_matrix[0].w = 0.0f;
    quad_matrix[1].w = 0.0f;
    quad_matrix[2].w = 0.0f;
    func_003D93B0(&quad, 0x3F, 1, 0x80);
    quad.z0 = 0;
    quad.z1 = 0;
    quad.z2 = 0;
    quad.g0 = 1.0f;
    quad.g1 = 1.0f;
    quad.z3 = 0;
    quad.g2 = 1.0f;
    quad.g3 = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.v[i]);
        if (i < 2) {
            quad.v[i].x = 0.0f;
        } else {
            quad.v[i].x = 1.0f;
        }
        quad.v[i].y = 0.0f;
        if (i & 1) {
            quad.v[i].z = 1.0f;
        } else {
            quad.v[i].z = -1.0f;
        }
        quad.v[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    quad_matrix[3] = joint_matrix[3];
    quad_matrix[3].w = 1.0f;
    func_003D2DA0(&quad, quad_matrix, 0);
    func_003D2DA0(&quad, quad_matrix, 0);
    func_003D2DA0(&quad, quad_matrix, 0);
    func_003D2DA0(&quad, quad_matrix, 0);
    func_003D2DA0(&quad, quad_matrix, 0);
    func_003D2DA0(&quad, quad_matrix, 0);
}
/* localdecomp:end func_L40_004276F0 */
