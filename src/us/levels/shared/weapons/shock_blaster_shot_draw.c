#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0036D018 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern f32 func_00389380(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern s32 func_0037E208(s32, s32);


/* localdecomp:start func_L01_0036C078 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036D018;
typedef struct { Vec_0036D018 p[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } SpriteQuad;
typedef struct {
    u8 pad0[8];
    s16 count;
    s16 s0A;
    f32 angle0C;
    Vec_0036D018 pos10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    Vec_0036D018 v30;
    s32 i40;
    f32 f44;
    u8 pad48[0x54 - 0x48];
    s32 i54;
} ShockShotDrawVars;
typedef struct { u8 pad[0x80]; f32 x; f32 y; } ShockShotHero;
typedef struct { u8 pad[0x5C]; u8 *p5C; } ShockShotTextures;
typedef struct { u8 pad_0[0x150]; s16 width; s16 height; } ShockFlashExtent;
extern ShockShotHero hero_us;
extern ShockFlashExtent screen_state_us;
extern Vec_0036D018 camera_transform_us;
extern f32 game_camera_us[];
extern ShockShotTextures particle_type_textures_us;
extern f32 shock_shot_spoke_length_us;
__asm__(".extern D_L01_001DD864, 4");
extern f32 D_L01_001DD868_0036C078;
__asm__(".extern D_L01_001DD868_0036C078, 4");
extern f32 D_L01_001DD86C_0036C078;
__asm__(".extern D_L01_001DD86C_0036C078, 4");
extern f32 D_L01_001DD870_0036C078;
__asm__(".extern D_L01_001DD870_0036C078, 4");
extern f32 shock_shot_swirl_size_faded_us;
__asm__(".extern D_L01_001DD874, 4");
extern f32 D_L01_001DD878_0036C078;
__asm__(".extern D_L01_001DD878_0036C078, 4");
extern f32 D_L01_001DD87C_0036C078;
__asm__(".extern D_L01_001DD87C_0036C078, 4");
extern f32 D_L01_001DD880_0036C078;
__asm__(".extern D_L01_001DD880_0036C078, 4");
extern f32 D_L01_001DD888_0036C078;
__asm__(".extern D_L01_001DD888_0036C078, 4");
void shock_blaster_shot_draw_us(u8 *moby) {
    extern void func_003BFC18(void *, void *, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003D3E40(void *, s32, s32, long);
    extern void func_00388758(void *, void *, void *);
    extern void func_003CD830(void *, s32, s32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *particle_spawn_sprite(void *a, void *b, s32 life, s32 colour, s32 c, s32 d, s32 e, f32 g, f32 h, f32 i, s32 f);
    extern void func_003A3EF0(s32 code, long value);
    extern void func_003867F8(s32, s32, s32, s32, s32);
    SpriteQuad q;
    Vec_0036D018 V90, VA0, VB0, VC0, VD0, VE0, VF0, V100, V110, V120, V130, V140, V150;
    ShockShotDrawVars *vars = *(ShockShotDrawVars **)(moby + 0x68);
    f32 a, yaw, t, scale;
    s32 i, j, col, life;
    u8 *spark;

    V90 = vars->pos10;
    func_003BFC18(&V90, &VA0, 1);
    vec_sub_ba(&VB0, &camera_transform_us, &V90);
    func_00388830(&VB0, &VB0, 1.0f);
    if (vars->count) {
        a = (f32)vars->count * vars->f20;
        func_003D3E40(&q, 0x1A, 1, 0x80);
        a = a * 255.0f;
        col = ((s32)a << 24) | 0x2040FF;
        q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
        q.uv[0] = 0.5f; q.uv[1] = 0.0f; q.uv[2] = 0.5f; q.uv[3] = 1.0f;
        q.uv[4] = 1.0f; q.uv[5] = 0.0f; q.uv[6] = 1.0f; q.uv[7] = 1.0f;
        func_003886E8(&VC0, &VA0, shock_shot_spoke_length_us);
        vec_add_ab(&VD0, &V90, &VC0);
        func_003BF2F8(&VE0, &VB0, vars->angle0C);
        func_00389118(&VC0, &VC0, &VE0);
        for (i = 0; i < 8; i++) {
            func_00388758(&VF0, &VB0, &VC0);
            func_00388830(&VF0, &VF0, D_L01_001DD868_0036C078);
            t = D_L01_001DD86C_0036C078 / D_L01_001DD868_0036C078;
            vec_add_ab(&q.p[0], &V90, &VF0);
            vec_sub_ab(&q.p[1], &V90, &VF0);
            func_003886E8(&VF0, &VF0, t);
            vec_add_ab(&V100, &V90, &VC0);
            vec_add_ab(&q.p[2], &V100, &VF0);
            vec_sub_ab(&q.p[3], &V100, &VF0);
            func_003CD830(&q, 0, 0);
            if (i < 7) {
                func_003BF2F8(&VE0, &VB0, 0.7853981852531433f);
                func_00389118(&VC0, &VC0, &VE0);
            }
        }
        if (vars->i54) {
            for (j = 39; j >= 0; j--) {
                yaw = func_00388A28(hero_us.x - game_camera_us[0x50], hero_us.y - game_camera_us[0x51]);
                rand_range_signed(1.0f, 2.0f);
                VF0.x = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 0.15000000596046448f);
                VF0.y = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 0.15000000596046448f);
                VF0.z = *(f32 *)(moby + 0x18) - 0.30000001192092896f;
                yaw = func_00389380(yaw, rand_range_signed(0.0f, -6.2831854820251465f));
                V100.x = func_00388960(yaw) * 0.166666672f;
                V100.y = func_00388978(yaw) * 0.166666672f;
                V100.z = 0.0f;
                life = (func_0037E208(10, 30));
                spark = particle_spawn_sprite(&VF0, &V100, life, 0x707070, func_0037E208(-2, -4), 0x30, 0,
                                          63000.00390625f, 168000.0f, 0.0f, 0);
                if (spark)
                    spark[2] = *particle_type_textures_us.p5C;
            }
        }
    }
    scale = (f32)vars->s0A * vars->f24;
    vars->f28 = func_00389380(vars->f28, D_L01_001DD878_0036C078 * 0.01745329238474369f);
    vars->f2C = func_00389380(vars->f2C, D_L01_001DD87C_0036C078 * 0.01745329238474369f);
    func_003D3E40(&q, 0x3D, 1, 0x80);
    q.uv[0] = 0.0f; q.uv[1] = 0.0f; q.uv[2] = 0.0f; q.uv[3] = 1.0f;
    q.uv[4] = 1.0f; q.uv[5] = 0.0f; q.uv[6] = 1.0f; q.uv[7] = 1.0f;
    col = ((s32)(scale * 20.0f) << 24) | 0x8080FF;
    q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
    func_003886E8(&VC0, &vars->v30, scale * -16.0f + 16.0f);
    vec_add_ba(&VD0, &V90, &VC0);
    vec_sub_ab(&VE0, &camera_transform_us, &VD0);
    func_00388830(&VE0, &VE0, 1.0f);
    func_003BF2F8(&VF0, &VE0, vars->f28);
    func_00388758(&V100, &VE0, &VA0);
    func_00388758(&V110, &V100, &VE0);
    func_00389118(&V120, &V110, &VF0);
    t = shock_shot_swirl_size_faded_us + (D_L01_001DD870_0036C078 - shock_shot_swirl_size_faded_us) * scale;
    func_00388830(&V120, &V120, t);
    func_00388758(&V130, &VE0, &V120);
    func_00388830(&V130, &V130, t);
    vec_add_ba(&V140, &VD0, &V120);
    vec_add_ab(&q.p[0], &V140, &V130);
    vec_sub_ab(&q.p[1], &V140, &V130);
    vec_sub_ab(&V140, &VD0, &V120);
    vec_add_ba(&q.p[2], &V140, &V130);
    vec_sub_ab(&q.p[3], &V140, &V130);
    func_003CD830(&q, 0, 0);
    func_003BF2F8(&VF0, &VE0, vars->f2C);
    func_00389118(&V120, &V110, &VF0);
    func_003886E8(&V120, &V120, t);
    func_00388758(&V130, &VE0, &V120);
    func_00388830(&V130, &V130, t);
    vec_add_ba(&V140, &VD0, &V120);
    vec_add_ab(&q.p[0], &V140, &V130);
    vec_sub_ab(&q.p[1], &V140, &V130);
    vec_sub_ab(&V140, &VD0, &V120);
    vec_add_ba(&q.p[2], &V140, &V130);
    vec_sub_ab(&q.p[3], &V140, &V130);
    func_003CD830(&q, 0, 0);
    if (vars->i40) {
        scale = (f32)vars->i40 * vars->f44;
        func_003D3E40(&q, 0xB, 4, 0x80);
        col = ((s32)(scale * 255.0f) << 24) | 0x808080;
        q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
        func_003886E8(&V150, &VB0, -0.10000000149011612f);
        vec_add_ba(&VD0, &camera_transform_us, &V150);
        func_00388758(&V130, &VB0, &VA0);
        func_00388830(&V130, &V130, D_L01_001DD880_0036C078);
        func_00388758(&V120, &V130, &VB0);
        func_00388830(&V120, &V120, D_L01_001DD880_0036C078);
        vec_add_ba(&V140, &VD0, &V120);
        vec_add_ab(&q.p[0], &V140, &V130);
        vec_sub_ab(&q.p[1], &V140, &V130);
        vec_sub_ab(&V140, &VD0, &V120);
        vec_add_ba(&q.p[2], &V140, &V130);
        vec_sub_ab(&q.p[3], &V140, &V130);
        func_003CD830(&q, 0, 0);
        col = ((s32)(D_L01_001DD888_0036C078 * scale) << 24) | 0x808080;
        q.c[3] = col; q.c[2] = col; q.c[1] = col; q.c[0] = col;
        func_003A3EF0(0x42, 0x48);
        func_003867F8(0, screen_state_us.height, 0, screen_state_us.width, q.c[0]);
    }
}
/* localdecomp:end func_L01_0036C078 */
