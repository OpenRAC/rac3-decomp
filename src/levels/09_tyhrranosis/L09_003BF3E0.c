#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern u8 *D_L09_001E009C;

/* localdecomp:start func_L09_003BF3E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BF3E0;

typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 x84;
} Hero_003BF3E0;
extern Hero_003BF3E0 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern u8 D_001D66B0;
__asm__(".extern D_001D66B0, 16");
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_003C3FC0(void *, void *);

/* Sweeps the boss's aim back and forth, between the direction of the hero and the opposite one
   relative to its side, and counts each completed swing in the pvars. */
void func_L09_003BF3E0(u8 *boss) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    V4_003BF3E0 angles;
    u8 *weapon;
    f32 target_angle;

    weapon = D_L09_001E009C + (*(s32 *)(pvars + 0xCD0) << 8);
    angles = *(V4_003BF3E0 *)&D_001D66B0;
    angles.y = -0.017453292f;
    angles.x = *(f32 *)(pvars + 0xCDC);
    target_angle = func_0038DB00(*(f32 *)(boss + 0xF8), 1.5707964f);
    if (*(s8 *)(pvars + 0xD2F) == -1) {
        target_angle = func_0038DB00(func_0038DAB8(func_0038D160(D_001A4BE0.x80 - *(f32 *)(weapon + 0x10),
                                                      D_001A4BE0.x84 - *(f32 *)(weapon + 0x14)),
                                        3.1415927f),
                          target_angle);
        func_L01_00448890(&angles, target_angle, pvars + 0xCD8, 0.0050265486f, 0.0050265486f, 0.029670598f, *(s8 *)(pvars + 0xD2F));
        if (func_0038DBA0(angles.x, target_angle) < 0.017453292f) {
            s8 old_direction = *(s8 *)(pvars + 0xD2F);
            *(s8 *)(pvars + 0xD2F) = 1;
            if (old_direction != 1) {
                pvars[0xD2E]++;
            }
        }
    } else {
        target_angle = func_0038DB00(func_0038D160(D_001A4BE0.x80 - *(f32 *)(weapon + 0x10),
                                        D_001A4BE0.x84 - *(f32 *)(weapon + 0x14)),
                          target_angle);
        func_L01_00448890(&angles, target_angle, pvars + 0xCD8, 0.0050265486f, 0.0050265486f, 0.029670598f, *(s8 *)(pvars + 0xD2F));
        if (func_0038DBA0(angles.x, target_angle) < 0.017453292f) {
            s8 old_direction = *(s8 *)(pvars + 0xD2F);
            *(s8 *)(pvars + 0xD2F) = -1;
            if (old_direction != -1) {
                pvars[0xD2E]++;
            }
        }
    }
    *(f32 *)(pvars + 0xCDC) = angles.x;
    func_003C3FC0(pvars + 0xC50, &angles);
}
/* localdecomp:end func_L09_003BF3E0 */

/* localdecomp:start func_L09_003BF5F0 */
extern u128_t D_L09_001DE730 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE730, 4");
extern vu0_v4 D_L09_001D9B60 __attribute__((section(".sdata")));
extern void func_L01_003EB350(s32, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_L01_003EB3C0(s32, void *);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_0038D890(void *, void *, void *, f32);

/* Keeps the scripted camera at the boss, turning smoothly to look at the hero, and puts the
   weapon moby beside it, shifted sideways by up to 1.3 units depending on how far the hero is. */
void func_L09_003BF5F0(u8 *boss) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = D_L09_001E009C + (*(s32 *)(pvars + 0xCD0) << 8);
    vu0_v4 position, a, b;
    u8 *hero;
    f32 height_drop, side, flat_distance, gap;

    *(u16 *)(weapon + 0x34) &= 0xFFF9;
    *(u128_t *)&position = *(u128_t *)(boss + 0x10);
    func_L01_003EB350(0, &position);
    *(f32 *)(pvars + 0xD60) = 0.0f;
    flat_distance = func_0038CF38(boss + 0x10, (u8 *)&D_001A4BE0 + 0xD0);
    hero = (u8 *)&D_001A4BE0;
    func_L01_00448728(pvars + 0xD64, -func_0038D160(flat_distance, *(f32 *)(hero + 0xD8) - *(f32 *)(boss + 0x18)),
        pvars + 0xD74, 0.0432f, 0.43200004f, 0.041887905f, 0);
    func_L01_00448728(pvars + 0xD68,
        func_0038D160(*(f32 *)(hero + 0xD0) - *(f32 *)(boss + 0x10),
                      *(f32 *)(hero + 0xD4) - *(f32 *)(boss + 0x14)),
        pvars + 0xD78, 0.0432f, 0.43200004f, 0.041887905f, 0);
    *(f32 *)(pvars + 0xD6C) = 0.0f;
    func_L01_003EB3C0(0, pvars + 0xD60);
    *(u128_t *)&a = *(u128_t *)(boss + 0x10);
    *(u128_t *)&b = D_L09_001DE730;
    height_drop = 0.0f;
    if (*(f32 *)(hero + 0x88) < 332.0f)
        height_drop = 332.0f - *(f32 *)(hero + 0x88);
    side = 0.0f;
    gap = func_0038CF38(boss + 0x10, hero + 0x80) - height_drop;
    if (gap <= -5.0f)
        side = -1.3f;
    else if (gap >= 15.0f)
        side = 1.3f;
    else
        side = func_003C3BE8(0.0f, 1.3f, (gap - -5.0f) / 20.0f) * 2.0f - 1.3f;
    b.x *= side;
    b.y *= side;
    func_0038D890(&b, &b, &D_L09_001D9B60, *(f32 *)(pvars + 0xD68));
    vec_add_ab(&a, &a, &b);
    *(u128_t *)(weapon + 0x10) = *(u128_t *)&a;
    *(f32 *)(weapon + 0xF8) = *(f32 *)(pvars + 0xD68);
}
/* localdecomp:end func_L09_003BF5F0 */
