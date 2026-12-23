#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00301B10 */
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_001A4EC0;
extern f32 D_L01_001DC4F8;
__asm__(".extern D_L01_001DC4F8, 4");
extern f32 D_L01_001DC4FC;
__asm__(".extern D_L01_001DC4FC, 4");
extern s32 D_L01_001DC500;
__asm__(".extern D_L01_001DC500, 4");
extern s32 D_L01_001DC504;
__asm__(".extern D_L01_001DC504, 4");
extern s32 D_L01_001DC508;
__asm__(".extern D_L01_001DC508, 4");
extern s32 D_L01_001DC50C;
__asm__(".extern D_L01_001DC50C, 4");
extern f32 D_L01_001DC510;
__asm__(".extern D_L01_001DC510, 4");
extern f32 D_L01_001DC514;
__asm__(".extern D_L01_001DC514, 4");
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_00382468(s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);

/* Throws two drifting particles from the moby, in a random direction around the line to the
   camera, colored by the holder's variant. */
void func_L01_00301B10(u8 *moby) {
    vu0_v4 to_camera;
    vu0_v4 drift;
    vu0_v4 velocity;
    u8 *pvars;
    s32 color;

    vec_sub_ab(&to_camera, &D_L01_001E29C0, moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    func_0038CE20(&drift, &D_001A4EC0, func_003824E0(D_L01_001DC4F8 * 0.020000001f, D_L01_001DC4FC * 0.020000001f));
    func_0038D890(&velocity, &drift, &to_camera, func_00382538());
    if (pvars[0x57] != 0) {
        color = D_L01_001DC50C;
    } else {
        color = D_L01_001DC504;
    }
    func_L01_0046C470(moby + 0x10, &velocity, color, D_L01_001DC510, D_L01_001DC500, func_00382468(0xFF) & 0xFF, 1, 0x40, 0);
    func_L01_0046C470(moby + 0x10, &velocity, D_L01_001DC508, D_L01_001DC514, D_L01_001DC500, func_00382468(0xFF) & 0xFF, 1, 0x40, 0);
}
/* localdecomp:end func_L01_00301B10 */

/* localdecomp:start func_L01_00301C38 */
#include "vu0.h"
extern u8 *D_L01_00221098[];
extern f32 D_L01_001DC530[2];
__asm__(".extern D_L01_001DC530, 4");
extern f32 D_L01_001DC540[2];
__asm__(".extern D_L01_001DC540, 4");
extern f32 D_L01_001DC550[2];
__asm__(".extern D_L01_001DC550, 4");
extern s32 D_L01_001DC518;
__asm__(".extern D_L01_001DC518, 4");
extern s32 D_L01_001DC51C;
__asm__(".extern D_L01_001DC51C, 4");
extern s32 D_L01_001DC520;
__asm__(".extern D_L01_001DC520, 4");
extern s32 D_L01_001DC524;
__asm__(".extern D_L01_001DC524, 4");
extern s32 D_L01_001DC528;
__asm__(".extern D_L01_001DC528, 4");
extern s32 D_L01_001DC52C;
__asm__(".extern D_L01_001DC52C, 4");
extern s32 D_L01_001DC4CC;
__asm__(".extern D_L01_001DC4CC, 4");

extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CB00(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 *func_L01_0046C2E8(void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct {
    u8 pad[0x57];
    u8 variant;
    s16 h[4];
    f32 spins[4];
} St;

/* Draws up to four glows stacked from just behind the moby, each growing and fading as its timer
   in the pvars runs down. Returns 1 while any of them still has 41 or more frames left. */
s32 func_L01_00301C38(u8 *moby) {
    vu0_v4 glow_position;
    vu0_v4 step;
    s32 still_young;
    St *pvars;
    s32 i;
    s32 x;
    s32 color;
    s32 alpha;
    s32 alpha_bits;
    f32 spin;
    f32 base_z;
    f32 age;
    f32 remaining;
    f32 blend;
    u8 *particle;

    pvars = *(St **)(moby + 0x68);
    vec_sub_ab(&glow_position, &D_L01_001E29C0, moby + 0x10);
    func_0038CF68(&glow_position, &glow_position, -0.3f);
    still_young = 0;
    func_0038CF68(&step, &glow_position, 0.1f);
    vec_add_ba(&glow_position, &glow_position, moby + 0x10);
    base_z = glow_position.z;
    for (i = 0; i < 4; i++) {
        if (func_0038CB00(&pvars->h[i]) != 0) {
            continue;
        }
        spin = pvars->spins[i] + D_L01_001DC530[i];
        if (pvars->h[i] >= 0x29) {
            still_young = 1;
        }
        pvars->spins[i] = spin;
        if (255.0f <= spin) {
            pvars->spins[i] = spin - 255.0f;
        } else if (spin <= 0.0f) {
            pvars->spins[i] = spin + 255.0f;
        }
        blend = fabs_asm(0.5f - (f32)(0xD4 - pvars->h[i]) / 212.0f);
        if (pvars->variant != 0) {
            color = func_0038DBD8(D_L01_001DC520, D_L01_001DC524, blend);
        } else {
            color = func_0038DBD8(D_L01_001DC518, D_L01_001DC51C, blend);
        }
        x = D_L01_001DC52C;
        age = 1.0f - (f32)pvars->h[i] / (f32)((D_L01_001DC4CC * 5 + 2) / 6);
        alpha = color >> 24;
        glow_position.z = base_z + D_L01_001DC550[i];
        remaining = 1.0f - age;
        alpha = (s32)((f32)alpha * remaining);
        alpha_bits = alpha << 24;
        particle = func_L01_0046C2E8(&glow_position, alpha_bits | (color & 0xFFFFFF),
                              (u8)(s32)pvars->spins[i], x, 0, 2, 1, 0,
                              D_L01_001DC540[i] * age);
        if (particle != 0) {
            particle[2] = *D_L01_00221098[0xF8 / 4];
        }
        particle = func_L01_0046C2E8(&glow_position, alpha_bits | 0xFFFFFF,
                              (u8)(s32)pvars->spins[i], D_L01_001DC52C, D_L01_001DC528, 2, 1, 0,
                              D_L01_001DC540[i] * (age * 0.7f));
        if (particle != 0) {
            particle[2] = *D_L01_00221098[0xF8 / 4];
        }
        vec_add_ab(&glow_position, &glow_position, &step);
    }
    return still_young;
}
/* localdecomp:end func_L01_00301C38 */
