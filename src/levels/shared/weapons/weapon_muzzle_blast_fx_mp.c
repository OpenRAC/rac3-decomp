#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00548130 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00548130;

extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern f32 rand_angle_mp(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 colour_swap_channels(u32, s32);
extern s32 rand_int_mp(s32, s32);
extern void *particle_spawn_with_velocity_mp(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Spawns the muzzle blast of a multiplayer weapon fired by the hero in pvars+0x50: a fan of 20
   smoke puffs and embers along the aim, then two particles thrown out at random angles. pos is
   the muzzle position. */
void weapon_muzzle_blast_fx_mp(u8 *weapon, V4_00548130 *pos) {
    V4_00548130 spin_quat;
    V4_00548130 dir;
    V4_00548130 aim_dir = { 0.3f, -1.0f, 0.0f };
    V4_00548130 center;
    V4_00548130 velocity;
    V4_00548130 spawn_pos;
    V4_00548130 hero_drift;
    V4_00548130 muzzle_offset;
    V4_00548130 debris_velocity;
    u8 *ratchet;
    f32 spread_angle;
    f32 ember_size;
    f32 scale;
    s32 i;
    s32 j;
    s32 spin_dir;
    u8 *smoke;
    u8 *sub;

    aim_dir.w = 1.0f;
    spread_angle = 0.0f;
    ratchet = *(u8 **)(*(u8 **)(weapon + 0x68) + 0x50);
    if (ratchet == 0) {
        return;
    }
    center = *pos;
    vec_rotate_axis(&aim_dir, ratchet + 0x380, ratchet + 0x390, 0.34906584f);
    dir = aim_dir;
    qzero(&hero_drift);
    if (*(s32 *)(ratchet + 0x2D0) != 0) {
        vec_scale(&hero_drift, ratchet + 0x140, 1.7f);
    }
    vec_scale(&muzzle_offset, ratchet + 0x380, 0.4f);
    vec_add_ab(&center, &center, &muzzle_offset);
    for (i = 0; i < 20; i++) {
        spread_angle = angle_add(spread_angle, rand_range_mp(0.0f, 0.62831855f));
        vec_scale(&velocity, &dir, rand_range_mp(0.24000001f, 0.32000002f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        spawn_pos.x = center.x + rand_range_signed_mp(0.0f, 0.3f);
        spawn_pos.y = center.y + rand_range_signed_mp(0.0f, 0.3f);
        spawn_pos.z = center.z + rand_range_signed_mp(0.0f, 0.3f);
        spin_dir = rand_range_signed_mp(1.0f, 2.0f);
        smoke = particle_spawn_smoke(&spawn_pos, 0.0f, 1.0f, 1.01f, rand_range_mp(0.2f, 0.75f) * 210000.0f,
                              spin_dir, ratchet + 0x140, 0x7F202020, 0);
        if (smoke != 0) {
            smoke[3] = 0x44;
            *(s16 *)(smoke + 0xA) = 50;
            smoke[9] = 0x44;
            sub = smoke + 0x20;
            *(f32 *)(sub + 0x1C) = 4.0f;
            *(s32 *)(sub + 0x4) = 3;
            sub[0xA] = 0x30;
            sub[0xB] = smoke[0xA];
        }
        spawn_pos.x = center.x + rand_range_signed_mp(0.0f, 0.6f);
        spawn_pos.y = center.y + rand_range_signed_mp(0.0f, 0.6f);
        spawn_pos.z = center.z + rand_range_signed_mp(0.0f, 0.6f);
        ember_size = rand_range_mp(0.2f, 1.75f);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        particle_spawn_ember(&spawn_pos, &velocity, 5, 0x7F, 0x404040, spin_dir, ember_size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(spread_angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, ratchet + 0x380, spread_angle);
            quat_rotate_vec(&dir, &aim_dir, &spin_quat);
        }
    }
    vec_scale(&aim_dir, ratchet + 0x380, rand_range_mp(8.0f, 12.0f) * 0.020000001f);
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = rand_range_mp(0.2617994f, 1.3962634f);
        f32 yaw = rand_angle_mp();
        dir_from_angles(&debris_velocity, scale * (rand_range_mp(7.0f, 10.5f) * 0.020000001f), yaw, pitch);
        vec_add_ab(&debris_velocity, &debris_velocity, &aim_dir);
        debris_velocity.z += 0.060000002f;
        {
            s32 c0 = colour_swap_channels(0x4F007FFF, 0);
            s32 c1 = colour_swap_channels(0x1F00007F, 0);
            particle_spawn_with_velocity_mp(pos, &debris_velocity, c0, c1, rand_int_mp(50, 100), 1, -1, -1, 0, scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L39_00548130 */

/* localdecomp:start func_L39_00548648 */
/* `weapon_muzzle_beam_draw_mp`: a beam effect's draw callback (rac2's beam_draw_ring_and_core in
 * src/levels/shared/L00_003A6538-g8.c is the same routine). The flag `split_screen_view_index` is in small data
 * (docs/build/globals.md, "Small data at an offset"): retail loads it with the assembler's lui+lw
 * macro after the lbu it is compared with. */
typedef struct {
    vu0_v4 position[4];
    u32 colour[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} MuzzleBeamQuad;

typedef struct {
    u8 pad0[8];
    s16 count;      /* 0x08 */
    s16 fade;       /* 0x0A */
    f32 angle;      /* 0x0C */
    vu0_v4 pos;     /* 0x10 */
    f32 alpha;      /* 0x20 */
    f32 fade_step;  /* 0x24 */
    f32 spin0;      /* 0x28 */
    f32 spin1;      /* 0x2C */
    vu0_v4 dir;     /* 0x30 */
    s32 glow;       /* 0x40 */
    f32 glow_step;  /* 0x44 */
} MuzzleBeamVars;

typedef struct { u8 pad[0x150]; s16 display_width, display_height; } MuzzleBeamVideoState;

extern MuzzleBeamVideoState mp_video_state;
extern s32 split_screen_view_index __attribute__((section(".sdata")));
extern f32 muzzle_flash_arm_length;
extern f32 muzzle_flash_base_half_width;
extern f32 muzzle_flash_tip_half_width;
extern f32 muzzle_beam_half_width_start;
extern f32 muzzle_beam_half_width_end;
extern f32 D_L39_0024AFC8_00548648;
extern f32 muzzle_beam_second_spin_degrees;
extern f32 D_L39_0024AFD0_00548648;
extern f32 muzzle_screen_flash_alpha_scale;
__asm__(".extern D_L39_0024AFB4, 4");
__asm__(".extern D_L39_0024AFB8, 4");
__asm__(".extern D_L39_0024AFBC, 4");
__asm__(".extern D_L39_0024AFC0, 4");
__asm__(".extern D_L39_0024AFC4, 4");
__asm__(".extern D_L39_0024AFC8_00548648, 4");
__asm__(".extern D_L39_0024AFCC, 4");
__asm__(".extern D_L39_0024AFD0_00548648, 4");
__asm__(".extern D_L39_0024AFD8, 4");

extern void fx_quad_setup(MuzzleBeamQuad *, s32, s32, s32);
extern void fx_quad_draw(MuzzleBeamQuad *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void packet_set_gs_register(s32, s32);
extern void fx_screen_rect(s32, s32, s32, s32, u32);

/* Whether the moby has pvars. */
static __inline__ s32 has_vars_00548648(u8 *moby) {
    return *(MuzzleBeamVars **)(moby + 0x68) != 0;
}

void weapon_muzzle_beam_draw_mp(u8 *moby) {
    MuzzleBeamQuad quad;
    vu0_v4 center;
    vu0_v4 up;
    vu0_v4 eye;
    vu0_v4 arm;
    vu0_v4 mid;
    vu0_v4 rot;
    vu0_v4 side;
    vu0_v4 tip;
    vu0_v4 across;
    vu0_v4 blade;
    vu0_v4 blade_side;
    vu0_v4 blade_end;
    vu0_v4 glow_offset;
    MuzzleBeamVars *vars;
    u8 *ratchet;
    f32 alpha;
    f32 half_width;
    f32 beam_alpha;
    s32 i;
    u32 colour;

    if (moby == 0) return;
    if (moby[0x20] == 0xFE) return;
    if (moby[0x20] == 0xFD) return;
    if (!has_vars_00548648(moby)) return;
    vars = *(MuzzleBeamVars **)(moby + 0x68);
    if (*(u8 **)((u8 *)vars + 0x50) == 0) return;
    ratchet = *(u8 **)((u8 *)vars + 0x50);
    center = vars->pos;
    gravity_up_at_mp(&center, &up, 1);
    vec_sub_ab(&eye, ratchet + 0x23A0, &center);
    vec_set_length(&eye, &eye, 1.0f);
    if (vars->count != 0) {
        alpha = (f32)vars->count * vars->alpha;
        fx_quad_setup(&quad, 0xB, 1, 0x80);
        colour = ((s32)(alpha * 255.0f) << 24) | 0x2040FF;
        quad.colour[3] = colour;
        quad.colour[2] = colour;
        quad.colour[1] = colour;
        quad.colour[0] = colour;
        quad.uv[0][0] = 0.5f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.5f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        vec_scale(&arm, &up, muzzle_flash_arm_length);
        vec_add_ab(&mid, &center, &arm);
        quaternion_from_axis_angle(&rot, &eye, vars->angle);
        quat_rotate_vec(&arm, &arm, &rot);
        for (i = 0; i < 8; i++) {
            vec3_cross(&side, &eye, &arm);
            vec_set_length(&side, &side, muzzle_flash_base_half_width);
            vec_add_ab(&quad.position[0], &center, &side);
            vec_sub_ab(&quad.position[1], &center, &side);
            vec_scale(&side, &side, muzzle_flash_tip_half_width / muzzle_flash_base_half_width);
            vec_add_ab(&tip, &center, &arm);
            vec_add_ab(&quad.position[2], &tip, &side);
            vec_sub_ab(&quad.position[3], &tip, &side);
            fx_quad_draw(&quad, 0, 0);
            if (i < 7) {
                quaternion_from_axis_angle(&rot, &eye, 0.7853982f);
                quat_rotate_vec(&arm, &arm, &rot);
            }
        }
    }
    beam_alpha = (f32)vars->fade * vars->fade_step;
    vars->spin0 = angle_add(vars->spin0, D_L39_0024AFC8_00548648 * 0.017453292f);
    vars->spin1 = angle_add(vars->spin1, muzzle_beam_second_spin_degrees * 0.017453292f);
    fx_quad_setup(&quad, 0x38, 1, 0x80);
    colour = ((s32)(beam_alpha * 20.0f) << 24) | 0x8080FF;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.colour[3] = colour;
    quad.colour[2] = colour;
    quad.colour[1] = colour;
    quad.colour[0] = colour;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_scale(&arm, &vars->dir, beam_alpha * -16.0f + 16.0f);
    vec_add_ab(&mid, &center, &arm);
    vec_sub_ab(&rot, ratchet + 0x23A0, &mid);
    vec_set_length(&rot, &rot, 1.0f);
    quaternion_from_axis_angle(&side, &rot, vars->spin0);
    vec3_cross(&tip, &rot, &up);
    vec3_cross(&across, &tip, &rot);
    quat_rotate_vec(&blade, &across, &side);
    half_width = muzzle_beam_half_width_end + (muzzle_beam_half_width_start - muzzle_beam_half_width_end) * beam_alpha;
    vec_set_length(&blade, &blade, half_width);
    vec3_cross(&blade_side, &rot, &blade);
    vec_set_length(&blade_side, &blade_side, half_width);
    vec_add_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[0], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[1], &blade_end, &blade_side);
    vec_sub_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[2], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[3], &blade_end, &blade_side);
    fx_quad_draw(&quad, 0, 0);
    quaternion_from_axis_angle(&side, &rot, vars->spin1);
    quat_rotate_vec(&blade, &across, &side);
    vec_scale(&blade, &blade, half_width);
    vec3_cross(&blade_side, &rot, &blade);
    vec_set_length(&blade_side, &blade_side, half_width);
    vec_add_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[0], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[1], &blade_end, &blade_side);
    vec_sub_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[2], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[3], &blade_end, &blade_side);
    fx_quad_draw(&quad, 0, 0);
    if (vars->glow != 0) {
        beam_alpha = (f32)vars->glow * vars->glow_step;
        fx_quad_setup(&quad, 0xB, 4, 0x80);
        colour = ((s32)(beam_alpha * 255.0f) << 24) | 0x808080;
        quad.colour[3] = colour;
        quad.colour[2] = colour;
        quad.colour[1] = colour;
        quad.colour[0] = colour;
        vec_scale(&glow_offset, &eye, -0.1f);
        vec_add_ab(&mid, ratchet + 0x23A0, &glow_offset);
        vec3_cross(&blade_side, &eye, &up);
        vec_set_length(&blade_side, &blade_side, D_L39_0024AFD0_00548648);
        vec3_cross(&blade, &blade_side, &eye);
        vec_set_length(&blade, &blade, D_L39_0024AFD0_00548648);
        vec_add_ab(&blade_end, &mid, &blade);
        vec_add_ab(&quad.position[0], &blade_end, &blade_side);
        vec_sub_ab(&quad.position[1], &blade_end, &blade_side);
        vec_sub_ab(&blade_end, &mid, &blade);
        vec_add_ab(&quad.position[2], &blade_end, &blade_side);
        vec_sub_ab(&quad.position[3], &blade_end, &blade_side);
        fx_quad_draw(&quad, 0, 0);
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = ((s32)(muzzle_screen_flash_alpha_scale * beam_alpha) << 24) | 0x808080;
        if (ratchet[0x1A14] != 0 && ratchet[0x24C9] == split_screen_view_index) {
            packet_set_gs_register(0x42, 0x48);
            fx_screen_rect(0, mp_video_state.display_height, 0, mp_video_state.display_width, quad.colour[0]);
        }
    }
}
/* localdecomp:end func_L39_00548648 */
