#include "common.h"

/* localdecomp:start func_L40_00489BC0 */
/* from func_L03_0043C610 (the story levels' copy), with the multiplayer loops */
typedef int u128_t_00489BC0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; f32 x, y, z; u8 p1c[0x18]; u16 fl34; u8 p36[0x42]; s32 w78; u8 p7c[0x78]; f32 f4, f8; } A_00489BC0;
typedef struct { u8 p0[0x14]; f32 f14, f18; u8 p1c[4]; s32 s20, s24, s28; s16 h2c, h2e; } B_00489BC0;
typedef struct { u8 p0[0x30]; f32 x, y, z; u8 p3c[4]; } E_00489BC0;
extern s32 func_L03_0043C438(void *, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_L39_005F62A0(s32, s32);
extern void func_L01_004B7FE8(void *, s32, s32, s32);
extern E_00489BC0 *D_L40_00248EFC;
extern s32 D_L40_0024112C;
__asm__(".extern D_L40_0024112C, 4");
extern u8 *D_L40_00248EF4;
__asm__(".extern D_L40_00248EF4, 4");
extern u8 *D_L40_00248EF4_00489BC0;
extern s32 *D_00241120;
extern u8 *D_L40_00248F48[];
extern s32 D_L40_00248F68[];
extern s32 D_L40_00248F04;

/* moby_light_sync: keeps a light attached to a moby (the story levels' copy, with the multiplayer split screens' loops): on the first call it finds a light slot (func_L03_0043C438), then each frame, when the moby moved or its colour
 * (+0x78..+0x7A) changed, it moves the light row (D_L40_00248EFC), updates the light of every split-screen view and sets its colour in the colour tables (func_L01_004B7FE8). The light is stored as a 32-byte row with its last position and colour.
 * @param moby the moby
 * @param light_state the light's state block
 * @param point the model point to attach to */
void func_L40_00489BC0(A_00489BC0 *moby, B_00489BC0 *light_state, s32 point) {
    s32 moved, colour_changed, light_slot, visible, i, j;
    s32 *view_count;
    u8 r, g, b;
    E_00489BC0 *light_row;

    if (light_state->s20 == 0) {
        light_slot = func_L03_0043C438(moby, point);
        if (light_slot != -1) {
            light_state->s24 = light_slot;
            light_state->s20 = 1;
        }
        if (light_state->s20 != 0) {
            moby->fl34 |= 0x41;
            light_state->h2c = 8;
            light_state->h2e = func_L39_005B43C8(0, 7);
            *(u128_t_00489BC0 *)light_state = *(u128_t_00489BC0 *)((u8 *)moby + 0x10);
            *(u128_t_00489BC0 *)((u8 *)light_state + 0x10) = *(u128_t_00489BC0 *)((u8 *)moby + 0xF0);
            light_state->s28 = moby->w78;
        } else {
            light_state->s20 = -1;
        }
    } else if (light_state->s20 != -1) {
        moved = func_0038CF00((u8 *)moby + 0x10, light_state) > 0.0001f;
        moved |= (moby->f8 != light_state->f18 || moby->f4 != light_state->f14);
        colour_changed = moby->w78 != light_state->s28;
        if (moved || colour_changed) {
            if (moved) {
                light_row = D_L40_00248EFC + light_state->s24;
                light_row->x = moby->x;
                light_row->y = moby->y;
                light_row->z = moby->z;
                func_0038D308(light_row, (u8 *)moby + 0xF0);
                if (light_state->h2c == 0) visible = 1; else visible = (D_L40_0024112C % light_state->h2c) == light_state->h2e;
                func_L39_005F62A0(light_state->s24, visible);
            }
            if (colour_changed) {
                b = ((u8 *)moby)[0x7A];
                g = ((u8 *)moby)[0x79];
                r = ((u8 *)moby)[0x78];
                func_L01_004B7FE8(D_L40_00248EF4 + light_state->s24 * 32, r, g, b);
                if (*D_00241120 >= 2) {
                    for (i = 1; i < *D_00241120; i++) {
                        D_L40_00248F04 = D_L40_00248F68[i];
                        func_L01_004B7FE8(D_L40_00248F48[i] + light_state->s24 * 32, r, g, b);
                    }
                    D_L40_00248F04 = D_L40_00248F68[0];
                }
            }
            *(u128_t_00489BC0 *)light_state = *(u128_t_00489BC0 *)((u8 *)moby + 0x10);
            *(u128_t_00489BC0 *)((u8 *)light_state + 0x10) = *(u128_t_00489BC0 *)((u8 *)moby + 0xF0);
            light_state->s28 = moby->w78;
        }
    }
    view_count = D_00241120;
    *(s16 *)(D_L40_00248EF4_00489BC0 + light_state->s24 * 32 + 0x10) = 0x7F80;
    if (*view_count >= 2) {
        for (j = 1; j < *view_count; j++) {
            *(s16 *)(D_L40_00248F48[j] + light_state->s24 * 32 + 0x10) = 0x7F80;
        }
    }
}
/* localdecomp:end func_L40_00489BC0 */

LINKER_REMNANT("asm/levels", func_L40_00489ED8);
