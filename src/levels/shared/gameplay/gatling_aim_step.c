#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* declared by functions of L40_00426B60.c, which this file was cut from */
extern f32 vec_distance_squared(void *a, void *b);
extern u8 *moby_get_guber(void *);

/* localdecomp:start func_L40_004272D0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_004272D0;
typedef struct {
    u8 pad0[0x1F8];
    f32 a[1];
} SiegeMatchState;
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
} GatlingTurretVars;

extern SiegeMatchState siege_match_state;
extern u8 scramble_table[];
extern f32 *moby_damage_record(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* gatling_aim_step: tracks the target with the turret's barrel: takes the target's position (a player aimed at slightly ahead, or at the player's lowered hit point when he is in the state 4 or +0x24FD set), smooths it from the last frame's
 * (faster with the team's node share `siege_match_state` +0x00) and sets the aim angles pVar +0xE0 (pitch, clamped to +-0.61 rad) and +0xE8 (yaw), then drives the joint layer (+0x80). With no target it levels the barrel.
 * @param turret the turret moby */
void gatling_aim_step(u8 *turret) {
    V_004272D0 aim_point;
    V_004272D0 unsmoothed_point;
    V_004272D0 delta;
    u32 buf[2];
    GatlingTurretVars *vars;
    f32 *damage_record;
    u8 *player;
    u8 *target_guber;
    f32 f;
    f32 blend;
    s32 state;

    vars = *(GatlingTurretVars **)(turret + 0x68);
    if (vars->m230 != 0 && vars->f2A0 == 0) {
        player = 0;
        damage_record = moby_damage_record(vars->m230);
        aim_point = *(V_004272D0 *)(vars->m230 + 0x10);
        target_guber = moby_get_guber(vars->m230);
        if (target_guber != 0 && (target_guber[3] & 0xF) == 0) {
            player = target_guber;
        }
        f = 0.0f;
        if (damage_record != 0 && player != 0) {
            vec_scale(&delta, vars->m230 + 0xE0, damage_record[4] * -0.4f);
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
                        *decoded++ = scramble_table[m + ((k + i) & 7) * 255];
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
        if (vec_distance_squared(&vars->p210, &aim_point) < 0.0001f) {
            if (damage_record != 0) {
                aim_point = *(V_004272D0 *)(vars->m230 + 0x10);
                vec_scale(&delta, vars->m230 + 0xE0, damage_record[4] + f);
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
            blend = siege_match_state.a[vars->f27C] * 4.5f;
            if (blend < f) {
                blend = f;
            }
            vec_scale(&delta, &delta, blend);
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
        moby_point_position(turret, 0, &delta);
        vars->fE0 = -fast_atan2(vec_distance_xy(&vars->p200, &delta), delta.z - vars->p200.z);
        vars->fE8 = angle_add(fast_atan2(delta.x - vars->p200.x, delta.y - vars->p200.y),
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
    joint_layer_drive(turret, vars->j80, 0, (vars->f274 + siege_match_state.a[vars->f27C] * 0.009f) * 1.44f,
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
} GatlingFlashQuad;

extern f32 rand_range_mp(f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);
__asm__(".extern D_L40_002477CC, 4");
extern f32 gatling_muzzle_flash_offset;
extern V_004276F0 camera_position;

/* gatling_draw_beam: draws the gatling turret's muzzle flash as six stacked quads (fx_quad_draw) built from the muzzle joint matrix (moby_joint_matrix, joint 3), stretched by random lengths (0.75..0.95 wide, 2..2.5 long) towards the camera.
 * @param turret the turret moby */
void gatling_draw_beam(void *turret) {
    V_004276F0 quad_matrix[4];
    V_004276F0 joint_matrix[4];
    V_004276F0 offset;
    GatlingFlashQuad quad;
    f32 width;
    f32 length;
    s32 i;

    width = rand_range_mp(0.75f, 0.95f);
    length = rand_range_mp(2.0f, 2.5f);
    moby_joint_matrix(turret, 3, joint_matrix);
    vec_set_length(&offset, &joint_matrix[1], gatling_muzzle_flash_offset);
    vec_add_ba(&joint_matrix[3], &joint_matrix[3], &offset);
    vec_set_length(&quad_matrix[0], &joint_matrix[1], -1.0f);
    vec_sub_ba(&quad_matrix[1], &camera_position, &joint_matrix[3]);
    vec3_cross(&quad_matrix[2], &quad_matrix[1], &quad_matrix[0]);
    vec_set_length(&quad_matrix[2], &quad_matrix[2], width);
    vec_set_length(&quad_matrix[0], &quad_matrix[0], length);
    quad_matrix[0].w = 0.0f;
    quad_matrix[1].w = 0.0f;
    quad_matrix[2].w = 0.0f;
    fx_quad_setup(&quad, 0x3F, 1, 0x80);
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
    fx_quad_draw(&quad, quad_matrix, 0);
    fx_quad_draw(&quad, quad_matrix, 0);
    fx_quad_draw(&quad, quad_matrix, 0);
    fx_quad_draw(&quad, quad_matrix, 0);
    fx_quad_draw(&quad, quad_matrix, 0);
    fx_quad_draw(&quad, quad_matrix, 0);
}
/* localdecomp:end func_L40_004276F0 */
