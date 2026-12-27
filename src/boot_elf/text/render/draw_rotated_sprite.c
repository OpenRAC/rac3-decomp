#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/draw_rotated_sprite.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"
#include "structs/gs_packets.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* --- end of declarations from other files --- */

extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void copy_qwords();
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern struct OcclusionDirectionTableAlt *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right, gs_window_bottom;
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern unsigned long screen_copy_tex0_256, screen_copy_tex0_64;
extern s32 packet_write_ptr;

/* localdecomp:start func_0038B500 */
/* VU0 j-form (needs -mvu0-use-vf0-vf2, on every line of tools/text_parts.txt).
   Saves $ra and $s0-$s6 with sq (tools/sq_ra_funcs.txt), so the override also drops -fopt-stack. */
extern vu0_q rotated_sprite_gif_tag_0038B500[];
extern s32 screen_offset_x_0038B500, screen_offset_y_0038B500;


/* Stores a + b (x, y and z) in dst using the vector unit. */
static __inline__ void vadd_3869E8(vu0_v4 *dst, vu0_v4 *a, vu0_v4 *b) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(x) : "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*dst) : "j"(x));
}
/* Stores a - b (x, y and z) in dst using the vector unit. */
static __inline__ void vsub_3869E8(vu0_v4 *dst, vu0_v4 *a, vu0_v4 *b) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*b));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(x) : "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*dst) : "j"(x));
}
/* Draws a textured sprite of size w by h rotated by angle about its center. (x, y) is the
   top-left corner before rotation and (u, v, tex_width, tex_height) the texel rectangle. */
void fx_screen_rect_textured_rotated(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 tex_width, s32 tex_height, f32 angle, long color, long tex0) {
    vu0_v4 height_axis, width_axis, center, corners[4];
    s32 half_width, half_height, u_right_fixed, v_bottom, u_left_fixed, uw4, v_top_bits, v_bottom_bits;
    long depth_bits;
    long *data;
    half_height = h >> 1;
    half_width = w >> 1;
    center.x = x + half_width;
    center.y = y + half_height;
    u_left_fixed = u << 4;
    u_right_fixed = (u + tex_width) << 4;
    v_bottom = v + tex_height;
    height_axis.x = (f32)half_height * fast_sin(angle);
    height_axis.y = (f32)half_height * fast_cos(angle);
    width_axis.x = (f32)-half_width * fast_cos(angle);
    width_axis.y = (f32)half_width * fast_sin(angle);
    v_top_bits = v << 20;
    v_bottom_bits = v_bottom << 20;
    depth_bits = 0xFFFFF000000000UL;
    vadd_3869E8(&corners[3], &center, &height_axis);
    vsub_3869E8(&corners[3], &corners[3], &width_axis);
    vadd_3869E8(&corners[2], &center, &height_axis);
    vadd_3869E8(&corners[2], &corners[2], &width_axis);
    vsub_3869E8(&corners[1], &center, &height_axis);
    vsub_3869E8(&corners[1], &corners[1], &width_axis);
    vsub_3869E8(&corners[0], &center, &height_axis);
    vadd_3869E8(&corners[0], &corners[0], &width_axis);
    *(s32 *)&((DmaTag *)packet_write_ptr)->a = 0x10000007;
    *(s32 *)&((DmaTag *)packet_write_ptr)->b = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->c = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->d = 0x50000007;
    packet_write_ptr += 0x10;
    *(vu0_q *)packet_write_ptr = rotated_sprite_gif_tag_0038B500[0];
    packet_write_ptr += 0x10;
    data = (long *)packet_write_ptr;
    data[0] = tex0;
    data[1] = 0x154;
    data[2] = color;
    data[3] = v_top_bits + u_left_fixed;
    data[4] = (long)(((s32)corners[0].x << 4) + screen_offset_x_0038B500 - 8) | (long)(((s32)corners[0].y << 4) + screen_offset_y_0038B500 - 8) << 16 | depth_bits;
    data[5] = v_top_bits + u_right_fixed;
    data[6] = (long)(((s32)corners[1].x << 4) + screen_offset_x_0038B500 - 8) | (long)(((s32)corners[1].y << 4) + screen_offset_y_0038B500 - 8) << 16 | depth_bits;
    data[7] = v_bottom_bits + u_left_fixed;
    data[8] = (long)(((s32)corners[2].x << 4) + screen_offset_x_0038B500 - 8) | (long)(((s32)corners[2].y << 4) + screen_offset_y_0038B500 - 8) << 16 | depth_bits;
    data[9] = v_bottom_bits + u_right_fixed;
    data[10] = (long)(((s32)corners[3].x << 4) + screen_offset_x_0038B500 - 8) | (long)(((s32)corners[3].y << 4) + screen_offset_y_0038B500 - 8) << 16 | depth_bits;
    data[11] = 0;
    packet_write_ptr += 0x60;
}
/* localdecomp:end func_0038B500 */

/* localdecomp:start func_0038B8B0 */
extern s32 screen_offset_x_0038B8B0;
extern s32 screen_offset_y_0038B8B0;
extern u8 rotated_sprite_gif_tag[];
/* Draws a textured sprite at (x, y) with size w by h in screen pixels, mapped to the texel
   rectangle (u, v, tex_width, tex_height), with one color and texture. */
void fx_screen_rect_textured(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 tex_width, s32 tex_height, long color, long tex0)
{
  u8 *dma_tag;
  u8 *data_tag;
  struct TexturedRectPacket *data;
  s32 origin_x;
  s32 origin_y;
  long left;
  long top;
  long right;
  long bottom;
  long depth_bits;
  s32 u_left;
  s32 u_right;
  s32 v_top;
  s32 v_bottom;
  /* KEPT: the fields are written through pointers, plain field writes change the order of the code. */
  origin_x = screen_offset_x_0038B8B0;
  origin_y = screen_offset_y_0038B8B0;
  *(s32 *) &((struct DmaPacketStart *) packet_write_ptr)->tag = 0x10000007;
  u_right = (u + tex_width) << 4;
  right = (((x + w) << 4) + origin_x) - 8;
  top = ((long) (((y << 4) + origin_y) - 8)) << 16;
  *(s32 *) &((struct DmaPacketStart *) packet_write_ptr)->address = 0;
  *(s32 *) &((struct DmaPacketStart *) packet_write_ptr)->vif_code_0 = 0;
  *(s32 *) &((struct DmaPacketStart *) packet_write_ptr)->vif_code_1 = 0x50000007;
  dma_tag = (u8 *) packet_write_ptr;
  depth_bits = 0xFFFFF000000000UL;
  packet_write_ptr = ((s32) dma_tag) + 0x10;
  left = ((x << 4) + origin_x) - 8;
  v_bottom = (v + tex_height) << 20;
  u_left = u << 4;
  v_top = v << 20;
  *((vu0_q *) (dma_tag + 0x10)) = *((vu0_q *) rotated_sprite_gif_tag);
  bottom = ((long) ((((y + h) << 4) + origin_y) - 8)) << 16;
  data_tag = (u8 *) packet_write_ptr;
  data = data_tag + 0x10;
  packet_write_ptr = (s32) data;
  *(long *) &data->tex0 = tex0;
  *(long *) &data->prim = 0x154;
  *(long *) &data->uv_top_left = v_top + u_left;
  *(long *) &data->xyz_top_left = (left | top) | depth_bits;
  *(long *) &data->uv_top_right = v_top + u_right;
  *(long *) &data->xyz_top_right = (right | top) | depth_bits;
  *(long *) &data->uv_bottom_left = v_bottom + u_left;
  *(long *) &data->xyz_bottom_left = (left | bottom) | depth_bits;
  *(long *) &data->uv_bottom_right = v_bottom + u_right;
  *(long *) &data->colour = color;
  *(long *) &data->xyz_bottom_right = (right | bottom) | depth_bits;
  data->unk_58 = 0;
  packet_write_ptr = packet_write_ptr + 0x60;
}
/* localdecomp:end func_0038B8B0 */
