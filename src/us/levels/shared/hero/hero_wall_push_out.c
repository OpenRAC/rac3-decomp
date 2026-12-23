#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_004C4938 (src/levels/shared/L02_004C4938.c) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004C4938;
typedef struct {
    V4_004C4938 v0;
    u8 pad10[0xF0 - 0x10];
    V4_004C4938 pos;
    u8 pad100[0x290 - 0x100];
    s32 w290;
    u8 pad294[0x25C0 - 0x294];
    void *p25C0;
    u8 pad25C4[8];
    s32 w25CC;
} HeroWallPush;
typedef struct { u8 pad0[0x18]; s32 w18; s32 w1C; u8 pad20[0x20]; V4_004C4938 v40; } WallPushCollHit;

/* localdecomp:start func_L02_004C06E0 */
#include "vu0.h"

extern HeroWallPush hero_us;
extern WallPushCollHit collision_output_us;
__asm__(".extern D_L02_001E80C0, 16");
extern f32 hero_frame_length_xy(void *);
extern void hero_point_local(f32 *, f32, f32, f32, s32);
extern f32 func_003887A0(void *);
extern void func_00388830(void *, void *, f32);
extern void hero_set_up_component(void *dst, void *src, f32 k);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 func_003D00C0(void);
extern f32 hero_frame_angle_from_up(void *);
extern f32 func_00388730(void *, void *);

void hero_wall_push_out(s32 force)
{
    V4_004C4938 a;
    V4_004C4938 b;
    V4_004C4938 c;
    V4_004C4938 d;
    f32 h;
    f32 k;
    f32 f;
    f32 g;
    s32 r;

    if (hero_frame_length_xy(&hero_us.pos) < 0.0016666668234393f) {
        return;
    }
    h = 0.395f;
    k = 0.5f;
    if ((u32)(hero_us.w25CC - 0x11) < 2) {
        h = 0.0f;
        k = 0.7f;
    }
    hero_point_local(&a.x, 0.0f, 0.0f, h, 1);
    hero_point_local(&c.x, 0.0f, 0.0f, h * 0.3f, 1);
    if (force != 0 || func_003887A0(&hero_us.pos) < 0.01f) {
        func_00388830(&b, &hero_us.v0, k);
        func_00388830(&d, &hero_us.v0, k * 1.4f);
    } else {
        hero_set_up_component(&b, &hero_us.pos, 0.0f);
        func_00388830(&b, &b, k);
        func_003886E8(&d, &b, 1.4f);
    }
    vec_add_ba(&b, &b, &a);
    vec_add_ab(&d, &d, &c);
    r = -1;
    if (func_003CE740(&c, &d, 2, hero_us.p25C0, 0) != 0 && collision_output_us.w1C > 0) {
        r = func_003D00C0();
    }
    f = 0.0f;
    if (func_003CE740(&a, &b, 2, hero_us.p25C0, 0) != 0 && collision_output_us.w1C > 0) {
        f = hero_frame_angle_from_up(&collision_output_us.v40);
    }
    if (f >= 0.87266463f || r == 8 || r == 12) {
        hero_us.w290 = collision_output_us.w18;
        hero_set_up_component(&collision_output_us.v40, &collision_output_us.v40, 0.0f);
        func_00388830(&collision_output_us.v40, &collision_output_us.v40, 1.0f);
        g = func_00388730(&collision_output_us.v40, &hero_us.pos);
        if (g < 0.0f) {
            func_003886E8(&collision_output_us.v40, &collision_output_us.v40, -g);
            vec_add_ba(&hero_us.pos, &hero_us.pos, &collision_output_us.v40);
        }
    }
}
/* localdecomp:end func_L02_004C06E0 */
