#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_glyph_quad */
extern s32 mp_packet_cursor;
extern s32 mp_screen_left_fixed_0027F458;
extern s32 mp_screen_top_fixed_0027F458;
extern u8 mp_textured_glyph_tag[];
/*
 * Draw a textured rectangle at x and y with the given size, UV origin and span, colour and tex0.
 * Emit a complete DMA packet.
 */
void mp_draw_glyph_quad(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uSpan, s32 vSpan, long colour, long tex0)
{
  u8 *tag;
  u8 *header;
  struct MpDrawGlyphPacket *packet;
  s32 originX;
  s32 originY;
  long x0;
  long y0;
  long x1;
  long y1;
  long depth;
  s32 u0;
  s32 u1;
  s32 v0;
  s32 v1;
  originX = mp_screen_left_fixed_0027F458;
  originY = mp_screen_top_fixed_0027F458;
  *((s32 *) (mp_packet_cursor + 0)) = 0x10000007;
  u1 = (u + uSpan) << 4;
  x1 = (((x + width) << 4) + originX) - 8;
  y0 = ((long) (((y << 4) + originY) - 8)) << 16;
  *((s32 *) (mp_packet_cursor + 4)) = 0;
  *((s32 *) (mp_packet_cursor + 8)) = 0;
  *((s32 *) (mp_packet_cursor + 0xC)) = 0x50000007;
  tag = (u8 *) mp_packet_cursor;
  depth = 0xFFFFF000000000UL;
  mp_packet_cursor = ((s32) tag) + 0x10;
  x0 = ((x << 4) + originX) - 8;
  v1 = (v + vSpan) << 20;
  u0 = u << 4;
  v0 = v << 20;
  *((vu0_q *) (tag + 0x10)) = *((vu0_q *) mp_textured_glyph_tag);
  y1 = ((long) ((((y + height) << 4) + originY) - 8)) << 16;
  header = (u8 *) mp_packet_cursor;
  packet = header + 0x10;
  mp_packet_cursor = (s32) packet;
  *((long *) (header + 0x10)) = tex0;
  *((long *) ((u8 *)packet + 8)) = 0x154;
  *((long *) ((u8 *)packet + 0x18)) = v0 + u0;
  *((long *) ((u8 *)packet + 0x20)) = (x0 | y0) | depth;
  *((long *) ((u8 *)packet + 0x28)) = v0 + u1;
  *((long *) ((u8 *)packet + 0x30)) = (x1 | y0) | depth;
  *((long *) ((u8 *)packet + 0x38)) = v1 + u0;
  *((long *) ((u8 *)packet + 0x40)) = (x0 | y1) | depth;
  *((long *) ((u8 *)packet + 0x48)) = v1 + u1;
  *((long *) ((u8 *)packet + 0x10)) = colour;
  *((long *) ((u8 *)packet + 0x50)) = (x1 | y1) | depth;
  packet->unk_58 = 0;
  mp_packet_cursor = mp_packet_cursor + 0x60;
}
/* localdecomp:end mp_draw_glyph_quad */
