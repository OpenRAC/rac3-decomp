#include "common.h"

/* localdecomp:start func_L39_00603230 */
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_00241140, 16");
__asm__(".extern D_L39_00241150, 16");
extern s32 *D_L39_00241120;
extern f32 D_L39_00241140[] __attribute__((section(".sdata")));
extern f32 D_L39_00241150[] __attribute__((section(".sdata")));
extern char *func_00120D28(char *, const char *, s32);
extern void func_L39_006025F0(void *, s32, f32, f32, s32);

/* Copies a string into message box a1 and lays it out, centered and scaled for split screen. a3
   is the duration, with -1 meaning 150. */
void func_L39_00603230(char *hud, s32 box, char *text, s32 duration) {
    f32 x = 255.0f;
    f32 y = 135.0f;
    s32 mode;
    s32 duration_used = 150;
    s32 n;
    n = box * 0x230;
    if (duration != -1) {
        duration_used = duration;
    }
    func_00120D28(hud + n + 0x4668, text, 0xFE);
    mode = 1;
    n = *D_L39_00241120;
    if (n >= 2) {
        n--;
        x = (s32)(x / D_L39_00241140[0] * D_L39_00241140[n]);
        y = (s32)(y / D_L39_00241150[0] * D_L39_00241150[n]);
        mode = 0;
    }
    func_L39_006025F0(hud + (box * 0x230 + 0x45E0), mode, x, y, duration_used);
}
/* localdecomp:end func_L39_00603230 */
