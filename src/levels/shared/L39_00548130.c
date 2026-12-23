#include "common.h"

/* localdecomp:start func_L39_00548130 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00548130;

extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern f32 func_L39_005B44C8(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L01_00448D88(u32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void *func_L39_005C7B40(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Spawns the muzzle blast of a multiplayer weapon fired by the hero in pvars+0x50: a fan of 20
   smoke puffs and embers along the aim, then two particles thrown out at random angles. pos is
   the muzzle position. */
void func_L39_00548130(u8 *weapon, V4_00548130 *pos) {
    V4_00548130 spin_quat;
    V4_00548130 dir;
    V4_00548130 aim_dir = { 0.3f, -1.0f, 0.0f };
    V4_00548130 center;
    V4_00548130 velocity;
    V4_00548130 spawn_pos;
    V4_00548130 hero_drift;
    V4_00548130 muzzle_offset;
    V4_00548130 debris_velocity;
    u8 *hero;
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
    hero = *(u8 **)(*(u8 **)(weapon + 0x68) + 0x50);
    if (hero == 0) {
        return;
    }
    center = *pos;
    func_0038D890(&aim_dir, hero + 0x380, hero + 0x390, 0.34906584f);
    dir = aim_dir;
    qzero(&hero_drift);
    if (*(s32 *)(hero + 0x2D0) != 0) {
        func_0038CE20(&hero_drift, hero + 0x140, 1.7f);
    }
    func_0038CE20(&muzzle_offset, hero + 0x380, 0.4f);
    vec_add_ab(&center, &center, &muzzle_offset);
    for (i = 0; i < 20; i++) {
        spread_angle = func_0038DAB8(spread_angle, func_L39_005B4410(0.0f, 0.62831855f));
        func_0038CE20(&velocity, &dir, func_L39_005B4410(0.24000001f, 0.32000002f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        spawn_pos.x = center.x + func_L39_005B4468(0.0f, 0.3f);
        spawn_pos.y = center.y + func_L39_005B4468(0.0f, 0.3f);
        spawn_pos.z = center.z + func_L39_005B4468(0.0f, 0.3f);
        spin_dir = func_L39_005B4468(1.0f, 2.0f);
        smoke = func_L01_004669B0(&spawn_pos, 0.0f, 1.0f, 1.01f, func_L39_005B4410(0.2f, 0.75f) * 210000.0f,
                              spin_dir, hero + 0x140, 0x7F202020, 0);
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
        spawn_pos.x = center.x + func_L39_005B4468(0.0f, 0.6f);
        spawn_pos.y = center.y + func_L39_005B4468(0.0f, 0.6f);
        spawn_pos.z = center.z + func_L39_005B4468(0.0f, 0.6f);
        ember_size = func_L39_005B4410(0.2f, 1.75f);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        func_L01_0046A610(&spawn_pos, &velocity, 5, 0x7F, 0x404040, spin_dir, ember_size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(spread_angle) > 1e-5f) {
            func_003C4840(&spin_quat, hero + 0x380, spread_angle);
            func_0038D850(&dir, &aim_dir, &spin_quat);
        }
    }
    func_0038CE20(&aim_dir, hero + 0x380, func_L39_005B4410(8.0f, 12.0f) * 0.020000001f);
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = func_L39_005B4410(0.2617994f, 1.3962634f);
        f32 yaw = func_L39_005B44C8();
        func_00382760(&debris_velocity, scale * (func_L39_005B4410(7.0f, 10.5f) * 0.020000001f), yaw, pitch);
        vec_add_ab(&debris_velocity, &debris_velocity, &aim_dir);
        debris_velocity.z += 0.060000002f;
        {
            s32 c0 = func_L01_00448D88(0x4F007FFF, 0);
            s32 c1 = func_L01_00448D88(0x1F00007F, 0);
            func_L39_005C7B40(pos, &debris_velocity, c0, c1, func_L39_005B43C8(50, 100), 1, -1, -1, 0, scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L39_00548130 */

/* localdecomp:start func_L39_00548648 */
/* func_L39_00548648: a beam effect's draw callback (rac2's beam_draw_ring_and_core in
 * src/levels/shared/L00_003A6538-g8.c is the same routine). The flag D_L39_00241118 is in small data
 * (docs/build/globals.md, "Small data at an offset"): retail loads it with the assembler's lui+lw
 * macro after the lbu it is compared with. */
typedef struct {
    vu0_v4 position[4];
    u32 colour[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} Quad_00548648;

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
} Vars_00548648;

typedef struct { u8 pad[0x150]; s16 display_width, display_height; } FsAa_00548648;

extern FsAa_00548648 D_00228580;
extern s32 D_L39_00241118 __attribute__((section(".sdata")));
extern f32 D_L39_0024AFB4;
extern f32 D_L39_0024AFB8;
extern f32 D_L39_0024AFBC;
extern f32 D_L39_0024AFC0;
extern f32 D_L39_0024AFC4;
extern f32 D_L39_0024AFC8_00548648;
extern f32 D_L39_0024AFCC;
extern f32 D_L39_0024AFD0_00548648;
extern f32 D_L39_0024AFD8;
__asm__(".extern D_L39_0024AFB4, 4");
__asm__(".extern D_L39_0024AFB8, 4");
__asm__(".extern D_L39_0024AFBC, 4");
__asm__(".extern D_L39_0024AFC0, 4");
__asm__(".extern D_L39_0024AFC4, 4");
__asm__(".extern D_L39_0024AFC8_00548648, 4");
__asm__(".extern D_L39_0024AFCC, 4");
__asm__(".extern D_L39_0024AFD0_00548648, 4");
__asm__(".extern D_L39_0024AFD8, 4");

extern void func_003D93B0(Quad_00548648 *, s32, s32, s32);
extern void func_003D2DA0(Quad_00548648 *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_003C4840(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_003A9440(s32, s32);
extern void func_0038AF30(s32, s32, s32, s32, u32);

/* Whether the moby has pvars. */
static __inline__ s32 has_vars_00548648(u8 *moby) {
    return *(Vars_00548648 **)(moby + 0x68) != 0;
}

void func_L39_00548648(u8 *moby) {
    Quad_00548648 quad;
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
    Vars_00548648 *vars;
    u8 *hero;
    f32 alpha;
    f32 half_width;
    f32 beam_alpha;
    s32 i;
    u32 colour;

    if (moby == 0) return;
    if (moby[0x20] == 0xFE) return;
    if (moby[0x20] == 0xFD) return;
    if (!has_vars_00548648(moby)) return;
    vars = *(Vars_00548648 **)(moby + 0x68);
    if (*(u8 **)((u8 *)vars + 0x50) == 0) return;
    hero = *(u8 **)((u8 *)vars + 0x50);
    center = vars->pos;
    func_L39_005BC330(&center, &up, 1);
    vec_sub_ab(&eye, hero + 0x23A0, &center);
    func_0038CF68(&eye, &eye, 1.0f);
    if (vars->count != 0) {
        alpha = (f32)vars->count * vars->alpha;
        func_003D93B0(&quad, 0xB, 1, 0x80);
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
        func_0038CE20(&arm, &up, D_L39_0024AFB4);
        vec_add_ab(&mid, &center, &arm);
        func_003C4840(&rot, &eye, vars->angle);
        func_0038D850(&arm, &arm, &rot);
        for (i = 0; i < 8; i++) {
            func_0038CE90(&side, &eye, &arm);
            func_0038CF68(&side, &side, D_L39_0024AFB8);
            vec_add_ab(&quad.position[0], &center, &side);
            vec_sub_ab(&quad.position[1], &center, &side);
            func_0038CE20(&side, &side, D_L39_0024AFBC / D_L39_0024AFB8);
            vec_add_ab(&tip, &center, &arm);
            vec_add_ab(&quad.position[2], &tip, &side);
            vec_sub_ab(&quad.position[3], &tip, &side);
            func_003D2DA0(&quad, 0, 0);
            if (i < 7) {
                func_003C4840(&rot, &eye, 0.7853982f);
                func_0038D850(&arm, &arm, &rot);
            }
        }
    }
    beam_alpha = (f32)vars->fade * vars->fade_step;
    vars->spin0 = func_0038DAB8(vars->spin0, D_L39_0024AFC8_00548648 * 0.017453292f);
    vars->spin1 = func_0038DAB8(vars->spin1, D_L39_0024AFCC * 0.017453292f);
    func_003D93B0(&quad, 0x38, 1, 0x80);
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
    func_0038CE20(&arm, &vars->dir, beam_alpha * -16.0f + 16.0f);
    vec_add_ab(&mid, &center, &arm);
    vec_sub_ab(&rot, hero + 0x23A0, &mid);
    func_0038CF68(&rot, &rot, 1.0f);
    func_003C4840(&side, &rot, vars->spin0);
    func_0038CE90(&tip, &rot, &up);
    func_0038CE90(&across, &tip, &rot);
    func_0038D850(&blade, &across, &side);
    half_width = D_L39_0024AFC4 + (D_L39_0024AFC0 - D_L39_0024AFC4) * beam_alpha;
    func_0038CF68(&blade, &blade, half_width);
    func_0038CE90(&blade_side, &rot, &blade);
    func_0038CF68(&blade_side, &blade_side, half_width);
    vec_add_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[0], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[1], &blade_end, &blade_side);
    vec_sub_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[2], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[3], &blade_end, &blade_side);
    func_003D2DA0(&quad, 0, 0);
    func_003C4840(&side, &rot, vars->spin1);
    func_0038D850(&blade, &across, &side);
    func_0038CE20(&blade, &blade, half_width);
    func_0038CE90(&blade_side, &rot, &blade);
    func_0038CF68(&blade_side, &blade_side, half_width);
    vec_add_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[0], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[1], &blade_end, &blade_side);
    vec_sub_ab(&blade_end, &mid, &blade);
    vec_add_ab(&quad.position[2], &blade_end, &blade_side);
    vec_sub_ab(&quad.position[3], &blade_end, &blade_side);
    func_003D2DA0(&quad, 0, 0);
    if (vars->glow != 0) {
        beam_alpha = (f32)vars->glow * vars->glow_step;
        func_003D93B0(&quad, 0xB, 4, 0x80);
        colour = ((s32)(beam_alpha * 255.0f) << 24) | 0x808080;
        quad.colour[3] = colour;
        quad.colour[2] = colour;
        quad.colour[1] = colour;
        quad.colour[0] = colour;
        func_0038CE20(&glow_offset, &eye, -0.1f);
        vec_add_ab(&mid, hero + 0x23A0, &glow_offset);
        func_0038CE90(&blade_side, &eye, &up);
        func_0038CF68(&blade_side, &blade_side, D_L39_0024AFD0_00548648);
        func_0038CE90(&blade, &blade_side, &eye);
        func_0038CF68(&blade, &blade, D_L39_0024AFD0_00548648);
        vec_add_ab(&blade_end, &mid, &blade);
        vec_add_ab(&quad.position[0], &blade_end, &blade_side);
        vec_sub_ab(&quad.position[1], &blade_end, &blade_side);
        vec_sub_ab(&blade_end, &mid, &blade);
        vec_add_ab(&quad.position[2], &blade_end, &blade_side);
        vec_sub_ab(&quad.position[3], &blade_end, &blade_side);
        func_003D2DA0(&quad, 0, 0);
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = ((s32)(D_L39_0024AFD8 * beam_alpha) << 24) | 0x808080;
        if (hero[0x1A14] != 0 && hero[0x24C9] == D_L39_00241118) {
            func_003A9440(0x42, 0x48);
            func_0038AF30(0, D_00228580.display_height, 0, D_00228580.display_width, quad.colour[0]);
        }
    }
}
/* localdecomp:end func_L39_00548648 */
