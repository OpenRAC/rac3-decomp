#include "common.h"

/* localdecomp:start func_L39_00602D90 */
extern u8 func_L01_00437540(void);
extern void func_L01_00430110(u8);
extern s32 func_L01_003C55F8(void);
extern void func_L39_005872D8(void);
extern void func_003AA320(void *, f32, f32, s32, f32, f32, f32);
typedef struct { u8 pad[0xB0]; f32 fB0; } S_00602D90;
extern S_00602D90 D_L39_0025D6C0;
extern s32 D_L39_00242A50;
extern s32 D_L39_00242914;
extern s32 D_L39_00241118;

/* Draws the decorative frame of a box from screen row p0 to p1 and column p2 to p3 using the
   models kept in obj, with the given alpha and color. */
void func_L39_00602D90(u8 *models, s32 alpha, u32 rgb, f32 top, f32 bottom, f32 left, f32 right) {
    u8 saved_state;
    f32 saved_fov, k, sc, ny, t, y1, x1, sz;
    u32 color;
    u8 *A;
    u8 *B;

    saved_state = func_L01_00437540();
    func_L01_00430110(0);
    if (D_L39_00242A50 != 0) {
        saved_fov = D_L39_0025D6C0.fB0;
        D_L39_0025D6C0.fB0 = 0.62f;
        func_L39_005872D8();
        k = 1.0f;
        t = (bottom - top - 26.0f) / 112.0f;
        t = t * 0.3110000193f + 0.0375000015f;
        if (D_L39_00242914 == 1) {
            k = 1.5f;
        } else if (D_L39_00242914 >= 2) {
            if (D_L39_00242914 < 4) k = 2.0f;
        }
        sc = func_L01_003C55F8() == 1 ? 0.9f : 1.0f;
        ny = -k;
        A = models + 0x50D0;
        color = (alpha << 24) | rgb;
        sz = 16.0f;
        func_003AA320(*(void **)(A + (D_L39_00241118 << 2)), left, top, color, ny, sc * k, t);
        B = models + 0x50E0;
        func_003AA320(*(void **)(A + (D_L39_00241118 << 2)), right, top, color, k, sc * k, t);
        x1 = left + sz;
        y1 = right - sz;
        t = (right - left - 150.0f) / 306.0f;
        t = t * 0.4330000281f + 0.1019999981f;
        func_003AA320(*(void **)(B + (D_L39_00241118 << 2)), x1, top, color, ny, k, t);
        func_003AA320(*(void **)(B + (D_L39_00241118 << 2)), y1, top, color, k, k, t);
        func_003AA320(*(void **)(B + (D_L39_00241118 << 2)), x1, bottom, color, ny, ny, t);
        func_003AA320(*(void **)(B + (D_L39_00241118 << 2)), y1, bottom, color, k, ny, t);
        D_L39_0025D6C0.fB0 = saved_fov;
        func_L39_005872D8();
        func_L01_00430110(saved_state);
    }
}
/* localdecomp:end func_L39_00602D90 */

/* localdecomp:start func_L39_006030C8 */
extern s32 *D_L39_00241120;
extern f32 D_L39_00241140;
extern f32 D_L39_00241150;
extern s32 func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_006025F0(void *, s32, f32, f32, s32);

/* Formats localized text id with val into message box a1 and lays it out, centered and scaled
   for split screen. a4 is the duration, with -1 meaning 100. */
void func_L39_006030C8(char *hud, s32 box, s32 text_id, s32 value, s32 duration) {
    f32 x;
    f32 y;
    s32 mode;
    s32 n;
    mode = 1;
    x = 255.0f;
    y = 135.0f;
    if (duration == -1) {
        duration = 100;
    }
    n = box * 0x230;
    func_00120048((u8 *)(hud + n + 0x4668), (u8 *)func_00381FF0(text_id), value);
    n = *D_L39_00241120;
    if (n >= 2) {
        s32 i = n - 1;
        x = (s32)(x / D_L39_00241140 * (&D_L39_00241140)[i]);
        y = (s32)(y / D_L39_00241150 * (&D_L39_00241150)[i]);
        mode = 0;
    }
    func_L39_006025F0(hud + (box * 0x230 + 0x45E0), mode, x, y, duration);
}
/* localdecomp:end func_L39_006030C8 */

LINKER_REMNANT("asm/levels", func_L39_00603228);
