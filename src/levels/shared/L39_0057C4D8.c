#include "common.h"

/* localdecomp:start func_L39_0057C4D8 */
typedef struct { u8 p0[0x20]; u8 b20; } H_57B530;
typedef struct { u8 p0[0x10]; f32 size; u8 p14[0xC]; H_57B530 *f20; u8 in_world; u8 view; u8 p26[0xA]; f32 screen_x, screen_y; u8 p38[8]; } E_57B530;
typedef struct { E_57B530 e[14]; s32 count; } T_57B530;
extern T_57B530 D_L39_00257900;
extern s32 D_L39_00242914;
extern s32 D_L39_00240300, D_L39_00240304, D_L39_00240310, D_L39_00240314;
extern void func_003860A8(f32 *, void *);
extern void func_00385398(void *, f32, f32);
/* Draws the screen markers queued for one view. A marker is placed either by projecting its
   world position or by screen fractions. With D_L39_00242914 set (probably split screen) markers
   are drawn at three quarters size and the queue is kept. */
void func_L39_0057C4D8(s32 view) {
    f32 screen_pos[2];
    s32 i;
    E_57B530 *marker;
    if (D_L39_00257900.count == 0) return;
    for (i = 0; i < D_L39_00257900.count; i++) {
        marker = &D_L39_00257900.e[i];
        if (marker->view != view || marker->f20 == 0 || marker->f20->b20 == 0xFE || marker->f20->b20 == 0xFD) continue;
        if (marker->in_world != 0) {
            func_003860A8(screen_pos, marker);
            screen_pos[0] = (screen_pos[0] - (f32)D_L39_00240310) * 0.0625f;
            screen_pos[1] = (screen_pos[1] - (f32)D_L39_00240314) * 0.0625f;
        } else {
            screen_pos[0] = (f32)D_L39_00240300 * marker->screen_x;
            screen_pos[1] = (f32)D_L39_00240304 * marker->screen_y;
        }
        if (D_L39_00242914 != 0) marker->size *= 0.75f;
        func_00385398(marker, screen_pos[0], screen_pos[1]);
    }
    if (D_L39_00242914 == 0) D_L39_00257900.count = 0;
}
/* localdecomp:end func_L39_0057C4D8 */
