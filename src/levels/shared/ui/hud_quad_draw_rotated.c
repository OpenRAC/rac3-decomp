#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/render_types.h"

/* localdecomp:start func_L01_00420E80 */
#include "vu0.h"


extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern s32 dma_packet_cursor;
__asm__(".extern D_L01_001E1068, 16");
extern u8 hud_rotated_quad_gif_tag[];
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_sprite_depth;


__asm__(".extern D_001D4BD0, 16");
__asm__(".extern D_001D4BD4, 16");
__asm__(".extern D_L01_001DFD0C, 16");

/* Draws a rotated textured quad centered on (x, y): w and h are half sizes, angle is in radians
   and q holds the four corner colors. With flag set the quad only spans one side of the center
   along the width. */
void hud_quad_draw_rotated(s32 texture_width, s32 texture_height, long tex0, s32 one_sided, struct HudQuadDrawColors *colors, f32 x, f32 y, f32 w, f32 h, f32 angle) {
    vu0_v4 height_axis, width_axis, center, p2, p3, p1, p4, z;
    u8 *packet;
    struct HudQuadDrawVertices *vertices;
    s32 u_fixed, v_fixed;

    center.x = x;
    center.y = y;
    height_axis.x = h * fast_sin(angle);
    height_axis.y = h * fast_cos(angle);
    width_axis.x = -w * fast_cos(angle);
    width_axis.y = w * fast_sin(angle);
    if (one_sided != 0) {
        *(vu0_q *)&z = 0;
        vec_add_ab(&p1, &center, &height_axis);
        vec_add_ab(&p1, &p1, &z);
        vec_sub_ab(&p2, &center, &height_axis);
        vec_add_ab(&p2, &p2, &z);
        vec_sub_ab(&p3, &center, &height_axis);
        vec_sub_ab(&p3, &p3, &width_axis);
        vec_add_ab(&p4, &center, &height_axis);
        vec_sub_ab(&p4, &p4, &width_axis);
    } else {
        vec_add_ab(&p4, &center, &height_axis);
        vec_sub_ab(&p4, &p4, &width_axis);
        vec_add_ab(&p1, &center, &height_axis);
        vec_add_ab(&p1, &p1, &width_axis);
        vec_sub_ab(&p3, &center, &height_axis);
        vec_sub_ab(&p3, &p3, &width_axis);
        vec_sub_ab(&p2, &center, &height_axis);
        vec_add_ab(&p2, &p2, &width_axis);
    }
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000008;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000008;
    packet = (u8 *)dma_packet_cursor + 0x10;
    dma_packet_cursor = (s32)packet;
    *(vu0_q *)packet = *(vu0_q *)hud_rotated_quad_gif_tag;
    vertices = (u8 *)dma_packet_cursor + 0x10;
    dma_packet_cursor = (s32)vertices;
    u_fixed = texture_width << 4;
    v_fixed = texture_height << 20;
    vertices->tex = tex0;
    vertices->unk_08 = 0x15C;
    *(long *)&vertices->unk_10 = colors->unk_00;
    vertices->unk_18 = 0;
    vertices->unk_20 = ((s32)p2.x + screen_offset_x - 8) | ((long)((s32)p2.y + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    *(long *)&vertices->unk_28 = colors->unk_04;
    vertices->u_fixed = u_fixed;
    vertices->unk_38 = ((s32)p3.x + screen_offset_x - 8) | ((long)((s32)p3.y + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    *(long *)&vertices->unk_40 = colors->unk_08;
    vertices->v_fixed = v_fixed;
    vertices->unk_50 = ((s32)p1.x + screen_offset_x - 8) | ((long)((s32)p1.y + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    *(long *)&vertices->unk_58 = colors->unk_0C;
    vertices->unk_60 = v_fixed + u_fixed;
    *(long *)&vertices->unk_68 = ((s32)p4.x + screen_offset_x - 8) | ((long)((s32)p4.y + screen_offset_y - 8) << 16) | ((long)hud_sprite_depth << 32);
    dma_packet_cursor = dma_packet_cursor + 0x70;
}
/* localdecomp:end func_L01_00420E80 */
