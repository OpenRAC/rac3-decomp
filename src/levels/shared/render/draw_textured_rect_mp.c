#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0058B9F8 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 draw_chain_next_mp;
__asm__(".extern D_L39_0024CAD0, 16");
extern u8 textured_rect_tag_mp[];
extern s32 screen_left_fixed;
extern s32 screen_top_fixed;
__asm__(".extern D_L39_00240310, 16");
__asm__(".extern D_L39_00240314, 16");

/* Appends a textured rectangle to the draw chain: the u_width by v_height texels at (u, v) of
   tex, tinted by rgba, drawn at (screen_x, screen_y) with size width by height in pixels. From
   rac2-decomp's func_0027E018 (float x/y/w/h variant). */
void draw_textured_rect_mp(s32 u, s32 v, s32 u_width, s32 v_height, unsigned long rgba, unsigned long tex, f32 screen_x, f32 screen_y, f32 width, f32 height) {
    int left = (s32)(screen_x * 16.0f) + screen_left_fixed - 8;
    int top_edge = (s32)(screen_y * 16.0f) + screen_top_fixed;
    int bottom_edge = (s32)((screen_y + height) * 16.0f) + screen_top_fixed;
    int right = (s32)((screen_x + width) * 16.0f) + screen_left_fixed - 8;
    int u_right = (u + u_width) * 16;
    int u_left = u * 16;
    int top = top_edge - 8;
    int bottom = bottom_edge - 8;
    int v_bottom = v + v_height;
    long *packet;
    int *header;

    ((int *)draw_chain_next_mp)[0] = 0x10000007;
    ((int *)draw_chain_next_mp)[1] = 0;
    ((int *)draw_chain_next_mp)[2] = 0;
    ((int *)draw_chain_next_mp)[3] = 0x50000007;
    header = (int *)draw_chain_next_mp;
    draw_chain_next_mp += 16;
    *(u128_t *)(header + 4) = *(u128_t *)textured_rect_tag_mp;
    packet = (long *)(draw_chain_next_mp + 16);
    draw_chain_next_mp = (s32)packet;
    packet[0] = tex;
    packet[1] = 0x154;
    packet[2] = rgba;
    packet[3] = (v << 20) + u_left;
    packet[4] = left | ((long)top << 16) | ((long)0xFFFFF0 << 32);
    packet[5] = (v << 20) + u_right;
    packet[6] = right | ((long)top << 16) | ((long)0xFFFFF0 << 32);
    packet[7] = (v_bottom << 20) + u_left;
    packet[8] = left | ((long)bottom << 16) | ((long)0xFFFFF0 << 32);
    packet[9] = (v_bottom << 20) + u_right;
    packet[10] = right | ((long)bottom << 16) | ((long)0xFFFFF0 << 32);
    packet[11] = 0;
    draw_chain_next_mp += 0x60;
}
/* localdecomp:end func_L39_0058B9F8 */
