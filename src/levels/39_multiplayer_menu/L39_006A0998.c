#include "common.h"

/* localdecomp:start func_L39_006A0998 */
/* best: 3 diff (--as ps2as; default assembler 57). Only diff: retail computes a1 = a0+0x2B4 before the two
 * mov.s f12/f13 = 0.5. Tried struct fields, casts of a0. */
extern void func_L39_00688460(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
extern s32 func_L39_0067F1B0(void);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8630(s32, s32);
extern s32 D_001DBC5C_sda;
typedef struct {
    u8 pad0[0x2B0];
    s32 innerFrame, outerFrame, backdrop, leftEdge, border, highlight, separator;
} ErrorDialogScreen;
/* mp_error_dialog_frame: (screen) Allocate the frame, movable button highlight and separator
 * line. */
void func_L39_006A0998(ErrorDialogScreen *screen)
{
    func_L39_00688460(screen, &screen->outerFrame, &screen->border, &screen->backdrop, &screen->leftEdge, &screen->innerFrame,
                      0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    screen->highlight = func_L39_0067F1B0();
    func_003E9270(screen->highlight, 0x332299DE, 0.5f, 0.58f, 0.25f, 0.05f, 0.004f, 0.005f);
    func_003E8630(D_001DBC5C_sda, screen->highlight);
    screen->separator = func_L39_0067F1B0();
    func_003E9138(screen->separator, 0x332299DE, 0, 0.5f, 0.36f, 0.44f, 0.005f);
    func_003E8630(D_001DBC5C_sda, screen->separator);
}
/* localdecomp:end func_L39_006A0998 */
