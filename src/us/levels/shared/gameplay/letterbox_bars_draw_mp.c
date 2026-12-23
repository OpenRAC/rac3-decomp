#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0058ACE0 (src/levels/shared/L39_0058A5D0.c) */
extern u32 *draw_chain_next_mp_us;
extern u32 *D_L39_0024CBD0_b;

/* localdecomp:start func_L39_00589B10 */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_L39_0024BAE0_00589B10, 4");
extern s32 D_L39_0024BAE0_00589B10;
__asm__(".extern D_L39_0024CBD0_00589B10, 4");
extern u32 *D_L39_0024CBD0_00589B10;
extern s32 letterbox_active_mp_us;
extern s32 letterbox_height_mp_us;
extern s32 D_L39_0024BAE0_b;
extern u8 D_001A5A3D __attribute__((section(".data")));
extern u128_t letterbox_state_giftag_us;
extern u128_t letterbox_vertex_giftag_us;
extern s32 screen_left_fixed_us;
extern s32 screen_top_fixed_us;
extern s32 letterbox_right_x_us;
extern s32 letterbox_bottom_y_us;

/* Updates a fade counter (up to 0x34 while `letterbox_active_mp_us` is set, down to 0 otherwise) and, when it
 * is nonzero, builds a small GS packet (a full-screen overlay) in `draw_chain_next_mp_us`. */
void letterbox_bars_draw_mp(void) {
    s32 x;
    u32 *tmp;
    u32 *p;
    long *tmp2;
    long *q;
    long *n;
    long *q2;
    if (letterbox_active_mp_us != 0) {
        if (D_L39_0024BAE0_00589B10 < 0x34) {
            D_L39_0024BAE0_00589B10++;
        }
    } else {
        if (letterbox_height_mp_us == 0) return;
        D_L39_0024BAE0_b = letterbox_height_mp_us - 1;
    }
    x = letterbox_height_mp_us;
    if (x == 0) return;
    if (D_001A5A3D != 0) return;
    D_L39_0024CBD0_00589B10[0] = 0x10000007;
    draw_chain_next_mp_us[1] = 0;
    draw_chain_next_mp_us[2] = 0;
    draw_chain_next_mp_us[3] = 0x50000007;
    p = draw_chain_next_mp_us;
    D_L39_0024CBD0_b = p + 4;
    *(u128_t *)(p + 4) = letterbox_state_giftag_us;
    *(short *)draw_chain_next_mp_us = -0x7FFF;
    q2 = (long *)draw_chain_next_mp_us;
    tmp2 = q2 + 2;
    n = tmp2;
    D_L39_0024CBD0_b = (u32 *)n;
    q2[2] = 0x104;
    n[1] = 0x80000000L;
    tmp = draw_chain_next_mp_us;
    p = tmp;
    D_L39_0024CBD0_b = p + 4;
    *(u128_t *)(p + 4) = letterbox_vertex_giftag_us;
    *(short *)draw_chain_next_mp_us = -0x7FF8;
    q = (long *)draw_chain_next_mp_us;
    n = q + 2;
    D_L39_0024CBD0_b = (u32 *)n;
    q[2] = (long)screen_left_fixed_us | ((long)screen_top_fixed_us << 16) | 0xFFFFF300000000L;
    n[1] = (long)screen_left_fixed_us | ((long)(screen_top_fixed_us + (x << 4)) << 16) | 0xFFFFF300000000L;
    n[2] = (long)letterbox_right_x_us | ((long)screen_top_fixed_us << 16) | 0xFFFFF300000000L;
    n[3] = (long)letterbox_right_x_us | ((long)(screen_top_fixed_us + (x << 4)) << 16) | 0xFFFFF300000000L;
    n[4] = (long)letterbox_right_x_us | ((long)letterbox_bottom_y_us << 16) | 0xFFFFF300000000L;
    n[5] = (long)letterbox_right_x_us | ((long)(letterbox_bottom_y_us - (x << 4)) << 16) | 0xFFFFF300000000L;
    n[6] = (long)screen_left_fixed_us | ((long)letterbox_bottom_y_us << 16) | 0xFFFFF300000000L;
    n[7] = (long)screen_left_fixed_us | ((long)(letterbox_bottom_y_us - (x << 4)) << 16) | 0xFFFFF300000000L;
    D_L39_0024CBD0_b = draw_chain_next_mp_us + 0x10;
}
/* localdecomp:end func_L39_00589B10 */
