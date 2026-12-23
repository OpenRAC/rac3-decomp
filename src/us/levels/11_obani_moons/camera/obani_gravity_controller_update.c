#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_00316318 (src/levels/11_obani_moons/L11_003161B8.c) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3161B8;
typedef struct { u8 pad0[0x30]; V4_3161B8 pos; u8 pad40[0x30]; V4_3161B8 rot; } ObaniCameraCuboid;
extern s32 D_L11_001DE75C_00315F10;
extern ObaniCameraCuboid *D_L11_001DEF00_00315F10;
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);

/* localdecomp:start func_L11_00315F10 */
#include "vu0.h"
typedef struct { u8 pad0[0x80]; V4_3161B8 pos; V4_3161B8 f90; u8 padA0[0x10]; V4_3161B8 fB0; u8 padC0[0x19E0 - 0xC0]; u8 *hero; u8 pad19E4[0x25C4 - 0x19E4]; s32 mode; } ObaniGravityHeroView;
extern ObaniGravityHeroView hero_us;
extern f32 D_L11_001E0540_00315F10;
extern f32 D_L11_001E0544_00315F10;
extern f32 D_L11_001DEA50_00315F10[2];
extern u8 *D_L11_001DEE1C_00315F10;
extern u8 *D_L11_001DEE20_00315F10;
extern s32 D_L11_001DE940_00315F10;
extern s32 D_L11_001DE990_00315F10;
extern V4_3161B8 D_L11_001E84E0_00315F10;
extern u16 D_001A4DC0[];
extern u8 D_0014275F[];
extern u16 D_001A8C40[];
extern u8 story_flags_us[];
extern void obani_camera_flight_update(u8 *);
extern s32 moby_is_triggered(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void camera_reset_follow(s32, s32);
extern s32 func_00388398(void *);
extern s32 help_show(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 func_003BF5E0(void *);
extern void func_003BFC18(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void music_request_track(s32, s32);
extern void func_00399F90(void);
extern void func_L01_00413778(s32);

void obani_gravity_controller_update_us(u8 *a0)
{
    s32 *v = *(s32 **)(a0 + 0x68);
    u8 *p;
    s32 r;
    s32 n;
    s16 id;
    V4_3161B8 *pp;
    V4_3161B8 m;
    V4_3161B8 a;
    V4_3161B8 o[3];
    V4_3161B8 b;
    V4_3161B8 m2;
    V4_3161B8 o2;
    char buf[0x20];

    if (a0[0x20] == 0) {
        a0[0x20] = 1;
        a0[0x30] = 0xFF;
        *(V4_3161B8 *)&D_L11_001E0540_00315F10 = *(V4_3161B8 *)D_L11_001DEA50_00315F10;
    }
    if (v[0x34 / 4] != 0) {
        D_001A4DC0[0] = 2;
        obani_camera_flight_update(a0);
    }
    if (a0[0x20] != 1) {
        return;
    }
    if (moby_is_triggered(D_L11_001DEE1C_00315F10 + (v[0x30 / 4] << 8)) != 0 && v[0x38 / 4] == 0) {
        ObaniCameraCuboid *nd = &D_L11_001DEF00_00315F10[v[0x28 / 4]];

        m = nd->pos;
        a = nd->rot;
        camera_scripted_set(0, &m, &a, 1, 0, 0);
        camera_scripted_set_position(0, &m);
        camera_scripted_set_angles(0, &a);
        v[0x34 / 4] = 1;
        D_L11_001DE75C_00315F10 = 1;
        v[0x38 / 4] = 1;
        D_0014275F[0] = 1;
    }
    if (func_0037E0F0(pp = &hero_us.pos, v[8 / 4], 0) != 0 && hero_us.mode == 0x31) {
        vu0_q t;
        u8 *h;

        *(f32 *)(hero_us.hero + 0x10) = 151.56f;
        *(f32 *)(hero_us.hero + 0x14) = 395.59f;
        *(f32 *)(hero_us.hero + 0x18) = 226.23f;
        h = hero_us.hero;
        t = *(vu0_q *)(h + 0x10);
        D_L11_001DEA50_00315F10[1] = 400.0f;
        D_L11_001DEA50_00315F10[0] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero_us.fB0 = *(vu0_q *)D_L11_001DEA50_00315F10;
        *(V4_3161B8 *)(*(u8 **)(h + 0x68) + 0x420) = *(V4_3161B8 *)(h + 0x10);
        camera_reset_follow(0, 1);
    }
    if (func_0037E0F0(&hero_us.pos, v[0x18 / 4], 0) != 0) {
        v[0x1C / 4] = 3600;
    } else if (func_00388398(&v[0x1C / 4]) != 0 && D_001A8C40[0] < 4 && help_show(0x15F7, 0x12E) != 0) {
        v[0x1C / 4] = 3600;
    }
    if (func_0037E0F0(pp = &hero_us.pos, v[0], 0) != 0 && hero_us.mode == 0x31) {
        vu0_q t;
        u8 *h;

        *(f32 *)(hero_us.hero + 0x10) = 151.56f;
        *(f32 *)(hero_us.hero + 0x14) = 395.59f;
        *(f32 *)(hero_us.hero + 0x18) = 226.23f;
        h = hero_us.hero;
        t = *(vu0_q *)(h + 0x10);
        D_L11_001DEA50_00315F10[1] = 400.0f;
        D_L11_001DEA50_00315F10[0] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 200.0f;
        *(vu0_q *)pp = t;
        *(vu0_q *)&hero_us.fB0 = *(vu0_q *)D_L11_001DEA50_00315F10;
        *(V4_3161B8 *)(*(u8 **)(h + 0x68) + 0x420) = *(V4_3161B8 *)(h + 0x10);
        camera_reset_follow(0, 1);
    }
    if (func_0037E0F0(&hero_us.pos, v[0], 0) != 0) {
        if (D_L11_001DEA50_00315F10[0] != 526.922f) {
            camera_reset_follow(0, 1);
        }
        D_L11_001DEA50_00315F10[0] = 526.922f;
        D_L11_001DEA50_00315F10[1] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 819.262f;
        *(vu0_q *)&hero_us.fB0 = *(vu0_q *)D_L11_001DEA50_00315F10;
    } else if (func_0037E0F0(&hero_us.pos, v[1], 0) != 0) {
        r = 0;
        if (D_L11_001DEA50_00315F10[0] != 200.0f) {
            r = D_L11_001DE940_00315F10 < 5;
            camera_reset_follow(0, 1);
        }
        D_L11_001DEA50_00315F10[1] = 400.0f;
        D_L11_001DEA50_00315F10[0] = 200.0f;
        D_L11_001DEA50_00315F10[2] = 200.0f;
        *(vu0_q *)&hero_us.fB0 = *(vu0_q *)D_L11_001DEA50_00315F10;
        if (r != 0) {
            hero_teleport(&hero_us.pos, &hero_us.f90, 0, 1);
            camera_reset_follow(0, 1);
        }
    }
    if (D_L11_001E0544_00315F10 != D_L11_001DEA50_00315F10[1]) {
        p = D_L11_001DEE1C_00315F10;
        *(V4_3161B8 *)&D_L11_001E0540_00315F10 = *(V4_3161B8 *)D_L11_001DEA50_00315F10;
        for (; p < D_L11_001DEE20_00315F10; p += 0x100) {
            id = *(s16 *)(p + 0xAA);
            if (id == 0x9B9 || id == 0xF05 || id == 0x1B6C || id == 0x1BF6 || func_003BF5E0(p) != 0 || *(s16 *)(p + 0xAA) == 0x1C08) {
                *(u16 *)(p + 0x34) |= 0x100;
                func_003BFC18(p + 0x10, &m, 0);
                matrix_align_to_down(p + 0xC0, &m, o);
                func_00388830(&a, p + 0xE0, 0.5f);
                func_00388830(&b, p + 0xE0, -4.0f);
                vec_add_ab(&a, &a, p + 0x10);
                vec_add_ab(&b, &b, p + 0x10);
                if (func_003CE740(&a, &b, 2, p, 0) != 0) {
                    *(V4_3161B8 *)(p + 0x10) = D_L11_001E84E0_00315F10;
                    func_00388830(&b, p + 0xE0, -0.1f);
                    vec_add_ab(p + 0x10, &b, p + 0x10);
                    func_003BFC18(p + 0x10, &m2, 0);
                    matrix_align_to_down(p + 0xC0, &m2, &o2);
                }
            }
        }
    }
    if (func_0037E0F0(&hero_us.pos, v[0], 0) != 0) {
        music_request_track(v[0x20 / 4], -1);
        n = 4;
        if (D_L11_001DE990_00315F10 != n) {
            func_L01_00413778(n);
            D_L11_001DE990_00315F10 = n;
        }
    } else {
        if (story_flags_us[0x7F] == 0) {
            story_flags_us[0x21] = 1;
            func_00399F90();
            story_flags_us[0x7F] = 1;
            func_00399F90();
        }
        music_request_track(v[0x24 / 4], -1);
        n = 3;
        if (D_L11_001DE990_00315F10 != n) {
            func_L01_00413778(n);
            D_L11_001DE990_00315F10 = n;
        }
    }
}
/* localdecomp:end func_L11_00315F10 */
