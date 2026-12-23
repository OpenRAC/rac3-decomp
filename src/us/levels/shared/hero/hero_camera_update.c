#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00512E68 (src/levels/shared/L01_00512DF8.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 m[16];
} HeroFacingMatrix;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern s32 hero_camera_allowed(void);
extern s32 level_custom_gravity_us;

/* localdecomp:start func_L01_0050EE90 */
typedef struct {
    u8 pad0[0x20];
    f32 v20[4];
    u8 pad30[0x10];
    Vec4_50D4D8 v40;
    u8 pad50[0x30];
    Vec4 v80;
    u8 pad90[0x100];
    u128_t q190;
    f32 f1A0;
    u8 pad1A4[0x368 - 0x1A4];
    s16 h368;
    u8 pad36A[0x1200 - 0x36A];
    u8 *p1200;
    u8 pad1204[0x1228 - 0x1204];
    s32 w1228;
    u8 pad122C[0x1434 - 0x122C];
    u16 h1434;
    u8 pad1436[0x1480 - 0x1436];
    f32 m1480[0x18];
    Vec4_50D4D8 v14E0;
    f32 v14F0[4];
    u8 pad1500[0x20];
    u128_t q1520;
    u8 pad1530[0x10];
    f32 m1540[0xC];
    Vec4 v1570;
    f32 f1580;
    u8 pad1584[0x15A0 - 0x1584];
    f32 f15A0;
    u8 pad15A4[0x15F8 - 0x15A4];
    f32 f15F8;
    u8 pad15FC[4];
    f32 v1600[4];
    u8 pad1610[0x10];
    u16 h1620;
    u8 pad1622[0x1630 - 0x1622];
    u128_t q1630;
    u8 pad1640[0x1664 - 0x1640];
    f32 f1664;
    s32 w1668;
    u8 pad166C[0x16A8 - 0x166C];
    f32 f16A8;
    s32 w16AC;
    s32 w16B0;
    u8 pad16B4[0x16BC - 0x16B4];
    s32 w16BC;
    u8 pad16C0[0x16CC - 0x16C0];
    f32 f16CC;
    u8 pad16D0[0x25C4 - 0x16D0];
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
    u8 b25E5;
} HeroCameraTick;
extern HeroCameraTick hero_us;
extern u8 display_is_50hz_us[];
extern u8 *hero_pad_us;
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[0x380 - 0x1C];
    u128_t q380;
} HeroViewCamera;
extern HeroViewCamera camera_transform_us;
extern u128_t D_L01_001E2B40[];
void hero_camera_update_us(void) {
    extern s32 func_0039E928(s32, s32);
    extern void hero_camera_set(s32);
    extern f32 func_00388730(void *, void *);
    extern void func_00388550(void *, void *, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388B68(void *);
    extern void func_00388E78(HeroFacingMatrix *, HeroFacingMatrix *);
    extern void fps_cam_frame_matrix_off(void *);
    extern void fps_cam_frame_matrix_on(void *);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003BEBF8(void *, f32, f32);
    extern void fps_cam_update_us(void *, void *, void *, void *, void *, s32, f32);
    extern void hero_eye_update_us(void);
    extern void func_003888C8(Vec4_50D4D8 *, f32 *, Vec4_50D4D8 *);
    extern void func_003BEA80(void *, void *);
    extern void func_L01_0050F410(void);
    HeroFacingMatrix matrix;
    Vec4 target;
    u8 *m;
    u8 *actor;
    s32 input;
    s32 option;
    hero_us.h1620 &= 0xFFF7;
    if (hero_us.w16B0) {
        input = *(s32 *)(hero_pad_us + 0x1A0) & func_0039E928(4, 0);
        if (input && display_is_50hz_us[0xA4] == 1 && (hero_us.w25C4 == 1 || hero_us.w25C4 == 29)) {
            hero_us.h1620 |= 8;
            hero_camera_set(2);
        } else if (!input && display_is_50hz_us[0xA4] == 1 &&
                   (hero_us.w16B0 == 2 || (hero_us.w16B0 == 1 && func_00388730(hero_us.v1600, hero_us.v1600) == 0.0f))) {
            hero_us.w1668 = 0;
            hero_camera_set(1);
            if (hero_us.f1664 < 2.0f) hero_us.f1664 = 2.0f;
        }
        func_00388550(hero_us.m1480, &hero_us, 0x30);
        *(u128_t *)&hero_us.m1480[8] = D_L01_001E2B40[0];
        func_00388830(&hero_us.m1480[8], &hero_us.m1480[8], 1.0f);
        func_00388758(&hero_us.m1480[4], hero_us.m1480, &hero_us.m1480[8]);
        func_00388830(&hero_us.m1480[4], &hero_us.m1480[4], 1.0f);
        func_00388758(hero_us.m1480, &hero_us.m1480[8], &hero_us.m1480[4]);
        func_00388830(hero_us.m1480, hero_us.m1480, 1.0f);
        func_00388B68(&matrix);
        func_00388E78(&matrix, (HeroFacingMatrix *)hero_us.m1480);
        func_00388550(&hero_us.m1480[12], &matrix, 0x30);
        if ((hero_us.v20[2] > 0.99999f && hero_us.h368 == 0 && !level_custom_gravity_us) || hero_us.w25C4 == 43 || hero_us.w25C4 == 44)
            fps_cam_frame_matrix_off(hero_us.m1540);
        else
            fps_cam_frame_matrix_on(hero_us.m1540);
        if (hero_us.w25CC == 17) {
            target.q = hero_us.v80.q;
            target.f[2] += 0.1f;
        } else {
            func_003886E8(&target, &hero_us.m1480[8], 0.7f);
            vec_add_ba(&target, &target, &hero_us.v80);
        }
        option = display_is_50hz_us[0xA4];
        if (!option && (hero_us.w25C4 == 1 || hero_us.w25C4 == 29)) hero_us.h1620 |= 8;
        if (hero_us.w25CC == 3 || hero_us.w25CC == 20) {
            if (hero_us.f15F8 != -0.7853982f) func_003BEBF8(&hero_us.f15F8, -0.7853982f, 0.0349065885f);
        } else {
            if (hero_us.f15F8 != -1.0471976f) func_003BEBF8(&hero_us.f15F8, -1.0471976f, 0.0349065885f);
        }
        m = (u8 *)hero_us.m1540;
        fps_cam_update_us(m, hero_pad_us, m - 0x20, m - 0x30, &target, option, 1.0f);
        hero_eye_update_us();
        if (hero_us.w16B0 && hero_us.w1228 != 9) {
            hero_us.h1434 = 2;
            hero_us.f1A0 = hero_us.f1580;
            hero_us.q190 = hero_us.q1630;
        }
    } else if (!display_is_50hz_us[0xA4]) {
        hero_us.f15A0 = camera_transform_us.f14;
        hero_us.f1580 = camera_transform_us.f18;
        hero_us.q1630 = camera_transform_us.q380;
        func_00388550(hero_us.m1540, &camera_transform_us.q380, 0x30);
        func_00388830(&hero_us.v1570, hero_us.v20, hero_us.f16CC);
        vec_add_ab(&hero_us.v1570, &hero_us.v1570, &hero_us.v80);
        hero_us.q1520 = hero_us.v1570.q;
    }
    if (hero_camera_allowed() || ((hero_us.w25C4 == 1 || hero_us.w25C4 == 29) && hero_us.b25E5)) {
        if (!hero_us.w16B0) {
            actor = hero_us.p1200;
            if (actor && *(s16 *)(actor + 0xAA) != 71) {
                vec_sub_ab(&hero_us.v14E0, actor + 0x10, &hero_us.v80);
                func_003888C8(&hero_us.v14E0, (f32 *)&hero_us.v14E0, &hero_us.v40);
                func_003BEA80(hero_us.v14F0, actor + 0xF0);
            }
            hero_us.w16B0 = display_is_50hz_us[0xA4] ? display_is_50hz_us[0xA4] : 2;
            hero_us.f16A8 = 1.0f;
            hero_us.w16AC = 0;
            hero_us.w16BC = 0;
        }
    } else if (hero_us.w25C4 != 1 && hero_us.w25C4 != 29) hero_us.w16B0 = 0;
    if (!hero_us.b25E4 && hero_us.w16B0 == 2) func_L01_0050F410();
}
/* localdecomp:end func_L01_0050EE90 */
