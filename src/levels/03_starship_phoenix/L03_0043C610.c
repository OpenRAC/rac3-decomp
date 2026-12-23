#include "common.h"

/* localdecomp:start func_L03_0043C610 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; f32 x, y, z; u8 p1c[0x18]; u16 fl34; u8 p36[0x42]; s32 w78; u8 p7c[0x78]; f32 f4, f8; } A_0043C610;
typedef struct { u8 p0[0x14]; f32 f14, f18; u8 p1c[4]; s32 s20, s24, s28; s16 h2c, h2e; } B_0043C610;
typedef struct { u8 p0[0x30]; f32 x, y, z; u8 p3c[4]; } E_0043C610;
extern s32 func_L03_0043C438(void *, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004B3338(s32, s32);
extern void func_L01_004B7FE8(void *, s32, s32, s32);
extern E_0043C610 *D_L03_001E085C; __asm__(".extern D_L03_001E085C, 16");
extern s32 D_001DF4C0_sda; __asm__(".extern D_001DF4C0_sda, 4");
extern u8 *D_001E0854_sda; __asm__(".extern D_001E0854_sda, 4");

/* Keeps a light attached to a moby: on the first call finds a light slot (giving up for good if
   there is none), then moves the light when the moby moves or turns and recolors it when the
   moby's color (+0x78) changes. The light's last position, rotation and color are kept in b. */
void func_L03_0043C610(A_0043C610 *moby, B_0043C610 *light, s32 group) {
    s32 has_moved, color_changed, slot, visible;
    E_0043C610 *light_row;
    if (light->s20 == 0) {
        slot = func_L03_0043C438(moby, group);
        if (slot != -1) {
            light->s24 = slot;
            light->s20 = 1;
        }
        if (light->s20 != 0) {
            moby->fl34 |= 0x41;
            light->h2c = 8;
            light->h2e = func_00382498(0, 7);
        } else {
            light->s20 = -1;
            return;
        }
    } else {
        if (light->s20 == -1) return;
        has_moved = func_0038CF00((u8 *)moby + 0x10, light) > 0.0001f;
        has_moved |= (moby->f8 != light->f18 || moby->f4 != light->f14);
        color_changed = moby->w78 != light->s28;
        if (has_moved == 0) {
            if (color_changed == 0) return;
        } else {
            light_row = D_L03_001E085C + light->s24;
            light_row->x = moby->x;
            light_row->y = moby->y;
            light_row->z = moby->z;
            func_0038D308(light_row, (u8 *)moby + 0xF0);
            if (light->h2c == 0) visible = 1; else visible = (D_001DF4C0_sda % light->h2c) == light->h2e;
            func_L01_004B3338(light->s24, visible);
        }
        if (color_changed) {
            func_L01_004B7FE8(D_001E0854_sda + light->s24 * 32, ((u8 *)moby)[0x78], ((u8 *)moby)[0x79], ((u8 *)moby)[0x7A]);
        }
    }
    *(u128_t *)light = *(u128_t *)((u8 *)moby + 0x10);
    *(u128_t *)((u8 *)light + 0x10) = *(u128_t *)((u8 *)moby + 0xF0);
    light->s28 = moby->w78;
}
/* localdecomp:end func_L03_0043C610 */
