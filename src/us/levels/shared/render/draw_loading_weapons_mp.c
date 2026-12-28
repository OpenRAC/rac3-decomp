#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00676068 */
typedef struct {
    u8 pad0[0x6A8 + MP_LOADING_SHIFT];
    u8 enabled[8];
} MenuOptions;

extern MenuOptions D_L39_00352DE0;
extern s32 D_L39_00240480;
extern s32 D_L39_00240484;
extern f32 D_L39_002467C8;
__asm__(".extern D_L39_002467C8, 4");
extern f32 D_L39_002467CC;
__asm__(".extern D_L39_002467CC, 4");
extern f32 D_L39_002467D0;
__asm__(".extern D_L39_002467D0, 4");
extern f32 D_L39_002467D4;
__asm__(".extern D_L39_002467D4, 4");
extern f32 D_L39_002467D8;
__asm__(".extern D_L39_002467D8, 4");
/* Carried PAL code uses the two unsuffixed names for different NTSC-U addresses. */
extern f32 D_L39_002467DC_00676068;
__asm__(".extern D_L39_002467DC_00676068, 4");
extern s32 D_L39_002467E0_00676068;
__asm__(".extern D_L39_002467E0_00676068, 4");
extern unsigned long texture_tex0_get_us(s32);
extern void draw_textured_rect_mp(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);

/* Draws the eight weapon icons of the match preview in two columns of four, tinted when the
   weapon is enabled and grey when it is not. */
void draw_loading_weapons_mp_us(void) {
    if (D_L39_00352DE0.enabled[0]) {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, D_L39_002467D0 * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x24));
    } else {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, D_L39_002467D0 * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x24));
    }
    if (D_L39_00352DE0.enabled[1]) {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x25));
    } else {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x25));
    }
    if (D_L39_00352DE0.enabled[2]) {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 2.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x26));
    } else {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 2.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x26));
    }
    if (D_L39_00352DE0.enabled[3]) {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 3.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x27));
    } else {
        draw_textured_rect_mp(D_L39_002467D8 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 3.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x27));
    }
    if (D_L39_00352DE0.enabled[4]) {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, D_L39_002467D0 * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x28));
    } else {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, D_L39_002467D0 * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x28));
    }
    if (D_L39_00352DE0.enabled[5]) {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x29));
    } else {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x29));
    }
    if (D_L39_00352DE0.enabled[6]) {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 2.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x2A));
    } else {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 2.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x2A));
    }
    if (D_L39_00352DE0.enabled[7]) {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 3.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x8066CCFF, texture_tex0_get_us(0x2B));
    } else {
        draw_textured_rect_mp(D_L39_002467DC_00676068 * (f32)D_L39_00240480, (D_L39_002467D0 + D_L39_002467D4 * 3.0f) * (f32)D_L39_00240484,
                          D_L39_002467C8 * (f32)D_L39_00240480, D_L39_002467CC * (f32)D_L39_00240484,
                          0, 0, D_L39_002467E0_00676068, D_L39_002467E0_00676068, 0x80808080, texture_tex0_get_us(0x2B));
    }
}
/* localdecomp:end func_L39_00676068 */
