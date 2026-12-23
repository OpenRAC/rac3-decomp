#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_005133E8 (src/levels/shared/L01_00512DF8.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} D_001A4BE0_t;
typedef struct {
    f32 m[16];
} HeroFacingMatrix;
typedef struct {
    f32 v[4];
} HeroFacingVector;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} WeaponRowAmmo;
extern D_001A4BE0_t hero_us;
extern s32 hero_camera_allowed(void);

/* localdecomp:start func_L01_0050F410 */
typedef struct { Vec4 row[4]; } Mat4Rows;
extern D_001A4BE0_t hero_us;
extern WeaponRowAmmo weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 mirror_mode_active_us;
__asm__(".extern D_001D5477, 16");
extern f32 D_L01_001DC0C0_0050F410[2];
__asm__(".extern D_L01_001DC0C0_0050F410, 4");
extern f32 hero_fp_gun_bob_phase_us[];
extern u8 D_L01_001DFBC0_0050F410;
__asm__(".extern D_L01_001DFBC0_0050F410, 16");
extern u8 camera_transform_us[];
extern u8 coll_hit_point_us_l01[];
extern u128_t D_L01_001E2AD0[];
void func_L01_0050F410(void) {
    extern s32 func_L01_004E54A8(s32);
    extern void func_003C26C8(u8 *);
    extern void func_00388E38(void *, void *);
    extern s32 hero_camera_allowed(void);
    extern void func_003BEBF8(f32 *, f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388978(f32);
    extern void func_003888F0(HeroFacingVector *, HeroFacingVector *, HeroFacingMatrix *);
    extern void func_00388BF0(HeroFacingMatrix *, u8 *);
    extern void func_00388EB8(void *, void *, void *);
    extern void func_003BF360(void *, void *);
    extern void func_003BEA80(void *, void *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_00388830(f32 *, f32 *, f32);
    extern s32 func_003CE740(void *, void *, s32, u8 *, s32);
    extern f32 func_003887C8(void *, void *);
    extern void func_003BEC60(f32 *, f32 *, f32, f32, f32, f32);
    extern void func_00388E58(void *, void *);
    Mat4Rows matrix, rotation;
    Vec4 offset, point, delta;
    u8 *g = (u8 *)&hero_us;
    u8 *m = *(u8 **)(g + 0x1200);
    u8 *weapon;
    u8 *attachment;
    u8 *base;
    f32 speed, radius, height;
    if (m == 0) return;
    if (*(s16 *)(m + 0xAA) == 0x47) {
        if (g[0x121C] == 0 && m[0x20] == 0) {
            m[0x31] = 0;
            *(u16 *)(m + 0x34) |= 1;
        } else {
            m[0x31] = 1;
            *(u16 *)(m + 0x34) &= ~1;
        }
        return;
    }
    if (func_L01_004E54A8(0)) {
        m[0x31] = 0;
        *(u16 *)(m + 0x34) |= 1;
        if (*(void (**)(u8 *))(m + 0x64)) (*(void (**)(u8 *))(m + 0x64))(m);
        func_003C26C8(m);
        return;
    }
    weapon = (u8 *)&weapon_table_l01_us[item_weapon_rows_us[*(s32 *)(g + 0x1228)]];
    func_00388E38(&matrix, g + 0x1540);
    attachment = weapon + 0xA0;
    offset.q = *(u128_t *)attachment;
    offset.f[0] += *(f32 *)(g + 0x16B8);
    matrix.row[3].q = *(u128_t *)(g + 0x1570);
    matrix.row[3].f[3] = 1.0f;
    if (mirror_mode_active_us != 0 && !hero_camera_allowed()) offset.f[1] = -offset.f[1];
    {
        u8 *h = (u8 *)&hero_us;
        if (*(f32 *)(h + 0x174) > 0.02f) {
            speed = D_L01_001DC0C0_0050F410[1] * 0.017453292f * 0.0166666675f;
        } else {
            speed = D_L01_001DC0C0_0050F410[0] * 0.017453292f * 0.0166666675f;
        }
    }
    func_003BEBF8(hero_fp_gun_bob_phase_us, speed, 0.00698131742f);
    base = (u8 *)hero_fp_gun_bob_phase_us - 0x16C4;
    *(f32 *)(base + 0x16C0) = func_00389380(*(f32 *)(base + 0x16C0), *(f32 *)(base + 0x16C4));
    offset.f[2] += func_00388978(*(f32 *)(base + 0x16C0)) * 0.02f;
    func_003888F0((HeroFacingVector *)(m + 0x10), (HeroFacingVector *)&offset, (HeroFacingMatrix *)&matrix);
    if (!hero_camera_allowed()) {
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(m + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(base + 0x150)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(m + 0x10)) : "j"(qr));
        }
    }
    func_00388BF0((HeroFacingMatrix *)&rotation, attachment + 0x10);
    func_00388EB8(m + 0xC0, &matrix, &rotation);
    func_003BF360(m + 0xC0, m + 0xF0);
    func_003BEA80((u8 *)hero_fp_gun_bob_phase_us - 0x1C4, m + 0xF0);
    m[0x31] = 1;
    *(u16 *)(m + 0x34) &= ~1;
    func_003C26C8(m);
    if (((D_L01_001DFBC0_0050F410 ^ 1) & 1) != 0) {
        f32 scale = 0.0009765625f;
        radius = *(f32 *)(m + 0xC) * scale;
        func_003886E8(point.f, (f32 *)m, scale);
        func_00388830(delta.f, (f32 *)(m + 0xD0), radius * -1.2f);
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&delta));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&delta) : "j"(qr));
        }
        if (func_003CE740(camera_transform_us, &delta, 0, *(u8 **)(base + 0x25C0), 0)) {
            height = (*(f32 *)(base + 0x16B8) - radius) + func_003887C8(coll_hit_point_us_l01, &point);
            *(f32 *)(base + 0x16BC) = height;
            if (height > 0.0f) *(f32 *)(base + 0x16BC) = 0.0f;
            else if (height < -1.5f) *(f32 *)(base + 0x16BC) = -1.5f;
        } else *(s32 *)(base + 0x16BC) = 0;
    }
    {
    u8 *tail = (u8 *)&hero_us;
    if (tail[0x25F0]) *(f32 *)(tail + 0x16BC) = -1.5f;
    func_003BEC60((f32 *)(tail + 0x16B8), (f32 *)(tail + 0x16B4), *(f32 *)(tail + 0x16BC), 0.00416666688f, 0.00416666688f, 0.0833333358f);
    func_00388E58(tail + 0x6C0, &matrix);
    {
        u128_t a = *(u128_t *)&matrix;
        u128_t b = D_L01_001E2AD0[0];
        *(u128_t *)(tail + 0x6F0) = a;
        *(u128_t *)(tail + 0x700) = b;
    }
    if (*(void (**)(u8 *))(m + 0x64)) (*(void (**)(u8 *))(m + 0x64))(m);
    }
}
/* localdecomp:end func_L01_0050F410 */
