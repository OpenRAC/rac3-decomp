#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/fx_screen_rect_textured.h"
#include "structs/frontbin_records.h"
#include "vu0.h"
#include "structs/ui_types.h"
#include "structs/gs_packets.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* --- end of declarations from other files --- */

extern s32 front_dma_cursor;
extern vu0_q fx_screen_rect_textured_giftag_0038B120[];
extern s32 front_screen_offset_x, front_screen_offset_y;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);


/* localdecomp:start func_0038B120 */
/*
 * Stores a + b in out with the vector unit; x, y and z are added and w comes from a. Needs
 * -mvu0-use-vf0-vf2. Saves $ra and $s0-$s6 with sq (config/frontbin/sq_ra_funcs.txt), so
 * 38B120.c's flag line has no -fopt-stack.
 */
static __inline__ void vadd_3869E8(vu0_v4 *out, vu0_v4 *a, vu0_v4 *b) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(x) : "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*out) : "j"(x));
}
/* Stores a - b in out with the vector unit; x, y and z are subtracted and w comes from a. */
static __inline__ void vsub_3869E8(vu0_v4 *out, vu0_v4 *a, vu0_v4 *b) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*b));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(x) : "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*out) : "j"(x));
}
/* Queues a textured, alpha-blended quad of w by h pixels, rotated by angle radians about the
   center of the rectangle at (x, y). The texture rectangle starts at texel (u, v) and is du by
   dv; color is the vertex color and tex the texture register value. */
void fx_screen_rect_textured_rotated(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, f32 angle, long color, long tex) {
    vu0_v4 down_axis, side_axis, center, corner[4];
    s32 half_width, half_height, u_right, v1, u_left, uw4, v_top, v_bottom;
    long depth;
    long *data;
    half_height = h >> 1;
    half_width = w >> 1;
    center.x = x + half_width;
    center.y = y + half_height;
    u_left = u << 4;
    u_right = (u + du) << 4;
    v1 = v + dv;
    down_axis.x = (f32)half_height * fast_sin(angle);
    down_axis.y = (f32)half_height * fast_cos(angle);
    side_axis.x = (f32)-half_width * fast_cos(angle);
    side_axis.y = (f32)half_width * fast_sin(angle);
    v_top = v << 20;
    v_bottom = v1 << 20;
    depth = 0xFFFFF000000000UL;
    vadd_3869E8(&corner[3], &center, &down_axis);
    vsub_3869E8(&corner[3], &corner[3], &side_axis);
    vadd_3869E8(&corner[2], &center, &down_axis);
    vadd_3869E8(&corner[2], &corner[2], &side_axis);
    vsub_3869E8(&corner[1], &center, &down_axis);
    vsub_3869E8(&corner[1], &corner[1], &side_axis);
    vsub_3869E8(&corner[0], &center, &down_axis);
    vadd_3869E8(&corner[0], &corner[0], &side_axis);
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor)->unk_00 = 0x10000007;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor)->unk_04 = 0;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor)->unk_08 = 0;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor)->unk_0C = 0x50000007;
    front_dma_cursor += 0x10;
    *(vu0_q *)front_dma_cursor = fx_screen_rect_textured_giftag_0038B120[0];
    front_dma_cursor += 0x10;
    data = (long *)front_dma_cursor;
    data[0] = tex;
    data[1] = 0x154;
    data[2] = color;
    data[3] = v_top + u_left;
    data[4] = (long)(((s32)corner[0].x << 4) + front_screen_offset_x - 8) | (long)(((s32)corner[0].y << 4) + front_screen_offset_y - 8) << 16 | depth;
    data[5] = v_top + u_right;
    data[6] = (long)(((s32)corner[1].x << 4) + front_screen_offset_x - 8) | (long)(((s32)corner[1].y << 4) + front_screen_offset_y - 8) << 16 | depth;
    data[7] = v_bottom + u_left;
    data[8] = (long)(((s32)corner[2].x << 4) + front_screen_offset_x - 8) | (long)(((s32)corner[2].y << 4) + front_screen_offset_y - 8) << 16 | depth;
    data[9] = v_bottom + u_right;
    data[10] = (long)(((s32)corner[3].x << 4) + front_screen_offset_x - 8) | (long)(((s32)corner[3].y << 4) + front_screen_offset_y - 8) << 16 | depth;
    data[11] = 0;
    front_dma_cursor += 0x60;
}
/* localdecomp:end func_0038B120 */

extern u8 fx_screen_rect_textured_giftag[];
/* localdecomp:start func_0038B4D0 */
/* Queues a textured, alpha-blended screen rectangle of w by h pixels at (x, y), showing the uw
   by vh texel region at (u, v), with the given color and texture register value. */
void fx_screen_rect_textured(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, long color, long tex)
{
  u8 *tag;
  u8 *p;
  struct TexturedRectPacket *q;
  s32 offset_x;
  s32 offset_y;
  long left;
  long top;
  long right;
  long bottom;
  long depth;
  s32 u_left;
  s32 u_right;
  s32 v_top;
  s32 v_bottom;
  /* KEPT: the fields are written through pointers, plain field writes change the order of the code. */
  offset_x = front_screen_offset_x;
  offset_y = front_screen_offset_y;
  *(s32 *) &((struct DmaPacketStart *) front_dma_cursor)->tag = 0x10000007;
  u_right = (u + uw) << 4;
  right = (((x + w) << 4) + offset_x) - 8;
  top = ((long) (((y << 4) + offset_y) - 8)) << 16;
  *(s32 *) &((struct DmaPacketStart *) front_dma_cursor)->address = 0;
  *(s32 *) &((struct DmaPacketStart *) front_dma_cursor)->vif_code_0 = 0;
  *(s32 *) &((struct DmaPacketStart *) front_dma_cursor)->vif_code_1 = 0x50000007;
  tag = (u8 *) front_dma_cursor;
  depth = 0xFFFFF000000000UL;
  front_dma_cursor = ((s32) tag) + 0x10;
  left = ((x << 4) + offset_x) - 8;
  v_bottom = (v + vh) << 20;
  u_left = u << 4;
  v_top = v << 20;
  *((vu0_q *) (tag + 0x10)) = *((vu0_q *) fx_screen_rect_textured_giftag);
  bottom = ((long) ((((y + h) << 4) + offset_y) - 8)) << 16;
  p = (u8 *) front_dma_cursor;
  q = p + 0x10;
  front_dma_cursor = (s32) q;
  *(long *) &q->tex0 = tex;
  *(long *) &q->prim = 0x154;
  *(long *) &q->uv_top_left = v_top + u_left;
  *(long *) &q->xyz_top_left = (left | top) | depth;
  *(long *) &q->uv_top_right = v_top + u_right;
  *(long *) &q->xyz_top_right = (right | top) | depth;
  *(long *) &q->uv_bottom_left = v_bottom + u_left;
  *(long *) &q->xyz_bottom_left = (left | bottom) | depth;
  *(long *) &q->uv_bottom_right = v_bottom + u_right;
  *(long *) &q->colour = color;
  *(long *) &q->xyz_bottom_right = (right | bottom) | depth;
  q->unk_58 = 0;
  front_dma_cursor = front_dma_cursor + 0x60;
}
/* localdecomp:end func_0038B4D0 */
