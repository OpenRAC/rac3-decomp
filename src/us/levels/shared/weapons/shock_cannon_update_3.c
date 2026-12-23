#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00388EE0 (src/levels/shared/L01_00386B38.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
#include "vu0.h"
extern u8 *particle_type_textures_us[];


/* localdecomp:start func_L01_00387BF0 */
typedef struct {
    vu0_v4 pos[4];
    u32 colour[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} FxQuad;
typedef struct { u8 pad[0x150]; s16 h150; s16 h152; } ScreenSize;
typedef struct {
    u8 pad_0[0x8];
    s16 h8;
    s16 hA;
    u8 pad_C[4];
    vu0_v4 pos;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    vu0_v4 v30;
    s32 w40;
    f32 f44;
    u8 pad_48[0x68 - 0x48];
    f32 f68;
} Vars_00388EE0;
typedef struct {
    u8 pad_0[0x10];
    f32 x, y, z;
    u8 pad_1C[0x68 - 0x1C];
    Vars_00388EE0 *vars;
} Moby_00388EE0;
typedef struct {
    u8 pad_0[0x80];
    f32 x, y;
    u8 pad_88[0x25C4 - 0x88];
    s32 state;
} Hero_00388EE0;
typedef struct { u8 pad[0x140]; f32 x, y; } Cam_00388EE0;
extern ScreenSize screen_state_us;
extern Hero_00388EE0 hero_us;
extern Cam_00388EE0 game_camera_us;
extern vu0_v4 camera_transform_us;
extern f32 D_L01_001DDE04_00387BF0, D_L01_001DDE08_00387BF0, D_L01_001DDE0C_00387BF0, D_L01_001DDE10_00387BF0, D_L01_001DDE14_00387BF0;
extern f32 shock_cannon_ribbon_spin_degrees_us, shock_cannon_cross_ribbon_spin_degrees_us, shock_cannon_glow_half_size_us, shock_cannon_screen_flash_alpha_us;
__asm__(".extern D_L01_001DDE04_00387BF0, 4");
__asm__(".extern D_L01_001DDE08_00387BF0, 4");
__asm__(".extern D_L01_001DDE0C_00387BF0, 4");
__asm__(".extern D_L01_001DDE10_00387BF0, 4");
__asm__(".extern D_L01_001DDE14_00387BF0, 4");
__asm__(".extern D_L01_001DDE18, 4");
__asm__(".extern D_L01_001DDE1C, 4");
__asm__(".extern D_L01_001DDE20, 4");
__asm__(".extern D_L01_001DDE28, 4");

/* the four corners of a ribbon quad: centre +/- a (along) +/- b (across), through t */
static __inline__ void ribbon_00388EE0(FxQuad *q, vu0_v4 *c, vu0_v4 *a, vu0_v4 *b, vu0_v4 *t) {
    vec_add_ab(t, c, a);
    vec_add_ab(&q->pos[0], t, b);
    vec_sub_ab(&q->pos[1], t, b);
    vec_sub_ab(t, c, a);
    vec_add_ab(&q->pos[2], t, b);
    vec_sub_ab(&q->pos[3], t, b);
}

/* the beam moby's draw: an 8-way starburst core of quads, 40 sparks around the hero (unless in state 7),
   two rotating cross ribbons and, when vars->w40 is set, a glow ribbon and the screen flash */
void shock_cannon_shot_draw_us(Moby_00388EE0 *moby) {
    extern void func_003BFC18(void *, void *, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003D3E40(void *, s32, s32, s32);
    extern void func_003BF2F8(void *, void *, f32);
    extern void func_00389118(void *, void *, void *);
    extern void func_00388758(void *, void *, void *);
    extern void func_003CD830(void *, s32, s32);
    extern f32 func_00388A28(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003867F8(s32, s32, s32, s32, s32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003A3EF0(s32, s32);
    extern u8 *particle_type_textures_us[];
    FxQuad quad;
    vu0_v4 pos, hit, dir, c, d, e, f, h100, h110, h120, h130, h140, h150;
    Vars_00388EE0 *vars = moby->vars;
    s32 i, j, life, spin, colour;
    f32 k, k1, angle, lerp;
    u8 *p;

    *(vu0_q *)&pos = *(vu0_q *)&vars->pos;
    func_003BFC18(&pos, &hit, 1);
    vec_sub_ba(&dir, &camera_transform_us, &pos);
    func_00388830(&dir, &dir, 1.0f);
    if (vars->h8 != 0) {
        k1 = (f32)vars->h8 * vars->f20;
        func_003D3E40(&quad, 0x1A, 1, 0x80);
        colour = ((s32)(k1 * 255.0f) << 24) | 0xFF4020;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        quad.uv[0][0] = 0.5f; quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.5f; quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f; quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f; quad.uv[3][1] = 1.0f;

        func_003886E8(&c, &hit, D_L01_001DDE04_00387BF0);
        vec_add_ab(&d, &pos, &c);
        func_003BF2F8(&e, &dir, vars->f68);
        func_00389118(&c, &c, &e);
        for (i = 0; i < 8; i++) {
            func_00388758(&f, &dir, &c);
            func_00388830(&f, &f, D_L01_001DDE08_00387BF0);
            vec_add_ab(&quad.pos[0], &pos, &f);
            vec_sub_ab(&quad.pos[1], &pos, &f);
            func_003886E8(&f, &f, D_L01_001DDE0C_00387BF0 / D_L01_001DDE08_00387BF0);
            vec_add_ab(&h100, &pos, &c);
            vec_add_ab(&quad.pos[2], &h100, &f);
            vec_sub_ab(&quad.pos[3], &h100, &f);
            func_003CD830(&quad, 0, 0);
            if (i < 7) {
                func_003BF2F8(&e, &dir, 0.7853982f);
                func_00389118(&c, &c, &e);
            }
        }
        if (hero_us.state != 7) {
            for (j = 39; j >= 0; j--) {
                angle = func_00388A28(hero_us.x - game_camera_us.x, hero_us.y - game_camera_us.y);
                rand_range_signed(1.0f, 2.0f);
                f.x = moby->x + rand_range_signed(0.0f, 0.15f);
                f.y = moby->y + rand_range_signed(0.0f, 0.15f);
                f.z = moby->z - 0.3f;
                angle = func_00389380(angle, rand_range_signed(0.0f, -6.2831855f));
                h100.x = func_00388960(angle) * 0.166666672f;
                h100.y = func_00388978(angle) * 0.166666672f;
                h100.z = 0.0f;
                life = (func_0037E208(10, 30));
                spin = func_0037E208(-2, -4);
                p = particle_spawn_sprite(&f, &h100, life, 0x707070, spin, 0x40, 0, 63000.004f, 168000.0f, 0.0f, 0);
                if (p != 0) {
                    p[2] = particle_type_textures_us[23][0];
                }
            }
        }
    }
    k = (f32)vars->hA * vars->f24;
    vars->f28 = func_00389380(vars->f28, shock_cannon_ribbon_spin_degrees_us * 0.017453292f);
    vars->f2C = func_00389380(vars->f2C, shock_cannon_cross_ribbon_spin_degrees_us * 0.017453292f);
    func_003D3E40(&quad, 0x3D, 1, 0x80);
    colour = ((s32)(k * 20.0f) << 24) | 0xFF8080;
    quad.uv[0][0] = 0.0f; quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f; quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f; quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f; quad.uv[3][1] = 1.0f;
    quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
    func_003886E8(&c, &vars->v30, k * -16.0f + 16.0f);
    vec_add_ba(&d, &pos, &c);
    vec_sub_ab(&e, &camera_transform_us, &d);
    func_00388830(&e, &e, 1.0f);
    func_003BF2F8(&f, &e, vars->f28);
    func_00388758(&h100, &e, &hit);
    func_00388758(&h110, &h100, &e);
    func_00389118(&h120, &h110, &f);
    lerp = D_L01_001DDE14_00387BF0 + (D_L01_001DDE10_00387BF0 - D_L01_001DDE14_00387BF0) * k;
    func_00388830(&h120, &h120, lerp);
    func_00388758(&h130, &e, &h120);
    func_00388830(&h130, &h130, lerp);
    ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
    func_003CD830(&quad, 0, 0);
    func_003BF2F8(&f, &e, vars->f2C);
    func_00389118(&h120, &h110, &f);
    func_003886E8(&h120, &h120, lerp);
    func_00388758(&h130, &e, &h120);
    func_00388830(&h130, &h130, lerp);
    ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
    func_003CD830(&quad, 0, 0);
    if (vars->w40 != 0) {
        k = (f32)vars->w40 * vars->f44;
        func_003D3E40(&quad, 0xB, 4, 0x80);
        colour = ((s32)(k * 255.0f) << 24) | 0x808080;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        func_003886E8(&h150, &dir, -0.1f);
        vec_add_ba(&d, &camera_transform_us, &h150);
        func_00388758(&h130, &dir, &hit);
        func_00388830(&h130, &h130, shock_cannon_glow_half_size_us);
        func_00388758(&h120, &h130, &dir);
        func_00388830(&h120, &h120, shock_cannon_glow_half_size_us);
        ribbon_00388EE0(&quad, &d, &h120, &h130, &h140);
        func_003CD830(&quad, 0, 0);
        colour = ((s32)(shock_cannon_screen_flash_alpha_us * k) << 24) | 0x808080;
        quad.colour[0] = quad.colour[1] = quad.colour[2] = quad.colour[3] = colour;
        func_003A3EF0(0x42, 0x48);
        func_003867F8(0, screen_state_us.h152, 0, screen_state_us.h150, quad.colour[0]);
    }
}
/* localdecomp:end func_L01_00387BF0 */
