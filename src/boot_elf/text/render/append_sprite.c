#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/append_sprite.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
/* --- end of declarations from other files --- */

extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void vec_scale(f32 *, void *, f32);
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
extern s32 screen_offset_x_0038B500, screen_offset_y_0038B500;

/* localdecomp:start func_0038BA50 */
extern s32 screen_offset_x_0038BA50, screen_offset_y_0038BA50;
/* Appends a textured sprite at a fractional screen position to the current packet, clamping
   sampling to its texel rectangle. With snap_to_pixel set the corners are aligned to pixels.
   Returns 0 without drawing if it is off screen, else 1. */
s32 draw_font_sprite(s32 u, s32 v, s32 tex_width, s32 tex_height, long color, long tex0, s32 snap_to_pixel, f32 x, f32 y, f32 width, f32 height) {
    s32 u_end = u + tex_width;
    s32 v_end = v + tex_height;
    s32 left = (s32)(x * 16.0f) + screen_offset_x_0038BA50 - 8;
    s32 right = (s32)((x + width) * 16.0f) + screen_offset_x_0038BA50 - 9;
    s32 top = (s32)(y * 16.0f) + screen_offset_y_0038BA50 - 8;
    s32 bottom = (s32)((y + height) * 16.0f) + screen_offset_y_0038BA50 - 9;
    s32 u_fixed = u << 4;
    s32 u_end_fixed = u_end << 4;
    long *data;
    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000) return 0;
    if (snap_to_pixel) {
        left = (left & 0xFFF0) + 8;
        right = (right & 0xFFF0) + 8;
        top = (top & 0xFFF0) + 8;
        bottom = (bottom & 0xFFF0) + 8;
    }
    data = (long *)packet_write_ptr;
    data[0] = tex0;
    data[1] = 0x154;
    data[2] = 0xA | (long)u << 4 | (long)(u_end - 1) << 14 | (long)v << 24 | (long)(v_end - 1) << 34;
    data[3] = color;
    data[4] = (v << 20) + u_fixed;
    data[5] = left | (long)top << 16;
    data[6] = (v << 20) + u_end_fixed;
    data[7] = right | (long)top << 16;
    data[8] = (v_end << 20) + u_fixed;
    data[9] = left | (long)bottom << 16;
    data[10] = (v_end << 20) + u_end_fixed;
    data[11] = right | (long)bottom << 16;
    packet_write_ptr += 0x60;
    return 1;
}
/* localdecomp:end func_0038BA50 */

/* localdecomp:start func_0038BC30 */
extern s32 screen_offset_x_0038BC30, screen_offset_y_0038BC30;
/* Like the single-color textured sprite above, but takes a separate color for each of the four
   corners. Returns 0 if it is off screen, else 1. */
s32 draw_font_sprite_gradient(f32 x, f32 y, f32 width, f32 height, s32 u, s32 v, s32 tex_width, s32 tex_height, long *colors, long tex0, s32 snap_to_pixel) {
    s32 u_end = u + tex_width;
    s32 v_end = v + tex_height;
    s32 left = (s32)(x * 16.0f) + screen_offset_x_0038BC30 - 8;
    s32 right = (s32)((x + width) * 16.0f) + screen_offset_x_0038BC30 - 9;
    s32 top = (s32)(y * 16.0f) + screen_offset_y_0038BC30 - 8;
    s32 bottom = (s32)((y + height) * 16.0f) + screen_offset_y_0038BC30 - 9;
    s32 u_fixed = u << 4;
    s32 u_end_fixed = u_end << 4;
    long *data;
    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000) return 0;
    if (snap_to_pixel) {
        left = (left & 0xFFF0) + 8;
        right = (right & 0xFFF0) + 8;
        top = (top & 0xFFF0) + 8;
        bottom = (bottom & 0xFFF0) + 8;
    }
    data = (long *)packet_write_ptr;
    data[0] = tex0;
    data[1] = 0x154;
    data[2] = 0xA | (long)u << 4 | (long)(u_end - 1) << 14 | (long)v << 24 | (long)(v_end - 1) << 34;
    data[3] = colors[0];
    data[4] = (v << 20) + u_fixed;
    data[5] = left | (long)top << 16;
    data[6] = colors[1];
    data[7] = (v << 20) + u_end_fixed;
    data[8] = right | (long)top << 16;
    data[9] = colors[2];
    data[10] = (v_end << 20) + u_fixed;
    data[11] = left | (long)bottom << 16;
    data[12] = colors[3];
    data[13] = (v_end << 20) + u_end_fixed;
    data[14] = right | (long)bottom << 16;
    data[15] = 0;
    packet_write_ptr += 0x80;
    return 1;
}
/* localdecomp:end func_0038BC30 */

/* localdecomp:start func_0038BE10 */
extern s32 screen_offset_x_0038BE10;
extern s32 screen_offset_y_0038BE10;
/* Appends a textured sprite with a drop shadow: first a copy offset by (shadow_dx, shadow_dy)
   pixels in the shadow color, then the sprite itself on top. Returns 0 if the unshifted sprite
   is off screen, else 1. */
s32 draw_font_sprite_shadowed(f32 screen_x, f32 screen_y, f32 width, f32 height, f32 shadow_dx, f32 shadow_dy, s32 u, s32 v, s32 tex_width, s32 tex_height,
                  long color, long shadow_color, long tex0, s32 snap_to_pixel) {
    s32 u_end, v_end;
    s32 left, right, top, bottom, shadow_left, shadow_right, shadow_top, shadow_bottom;
    long clamp;
    long *data;
    s32 origin_x, origin_y, shadow_offset_x, shadow_offset_y;
    s32 u_fixed, u_end_fixed;
    f32 x_end, y_end;
    x_end = screen_x + width;
    shadow_dy = shadow_dy * 16.0f;
    shadow_dx = shadow_dx * 16.0f;
    origin_x = screen_offset_x_0038BE10;
    left = (s32)(screen_x * 16.0f) + origin_x - 8;
    shadow_offset_x = (s32)shadow_dx;
    u_fixed = u << 4;
    shadow_left = left + shadow_offset_x;
    right = (s32)(x_end * 16.0f) + origin_x - 8;
    origin_y = screen_offset_y_0038BE10;
    shadow_right = right + shadow_offset_x;
    shadow_offset_y = (s32)shadow_dy;
    u_end = u + tex_width;
    y_end = screen_y + height;
    top = (s32)(screen_y * 16.0f) + origin_y - 8;
    v_end = v + tex_height;
    bottom = (s32)(y_end * 16.0f) + origin_y - 8;
    shadow_top = top + shadow_offset_y;
    shadow_bottom = bottom + shadow_offset_y;
    u_end_fixed = u_end << 4;
    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000) return 0;
    if (snap_to_pixel) {
        left = (left & 0xFFF0) + 8;
        right = (right & 0xFFF0) + 8;
        top = (top & 0xFFF0) + 8;
        bottom = (bottom & 0xFFF0) + 8;
        shadow_left = (shadow_left & 0xFFF0) + 8;
        shadow_right = (shadow_right & 0xFFF0) + 8;
        shadow_top = (shadow_top & 0xFFF0) + 8;
        shadow_bottom = (shadow_bottom & 0xFFF0) + 8;
    }
    clamp = 0xA | ((long)u << 4) | ((long)(u_end - 1) << 14) | ((long)v << 24) | ((long)(v_end - 1) << 34);
    data = (long *)packet_write_ptr;
    data[0] = tex0;
    data[1] = 0x154;
    data[2] = clamp;
    data[3] = shadow_color;
    data[4] = (v << 20) + u_fixed;
    data[5] = shadow_left | ((long)shadow_top << 16);
    data[6] = (v << 20) + u_end_fixed;
    data[7] = shadow_right | ((long)shadow_top << 16);
    data[8] = (v_end << 20) + u_fixed;
    data[9] = shadow_left | ((long)shadow_bottom << 16);
    data[10] = (v_end << 20) + u_end_fixed;
    data[11] = shadow_right | ((long)shadow_bottom << 16);
    data[12] = tex0;
    data[13] = 0x154;
    data[14] = clamp;
    data[15] = color;
    data[16] = (v << 20) + u_fixed;
    data[17] = left | ((long)top << 16);
    data[18] = (v << 20) + u_end_fixed;
    data[19] = right | ((long)top << 16);
    data[20] = (v_end << 20) + u_fixed;
    data[21] = (long)left | ((long)bottom << 16);
    data[22] = (v_end << 20) + u_end_fixed;
    data[23] = (long)right | ((long)bottom << 16);
    packet_write_ptr += 0xC0;
    return 1;
}
/* localdecomp:end func_0038BE10 */

/* localdecomp:start func_0038C0B8 */
extern s32 screen_offset_x_0038C0B8;
extern s32 screen_offset_y_0038C0B8;


/* Draws a textured sprite of size width by height rotated by angle about the point (px, py),
   optionally mirrored, at the given depth. pivot_x is the fraction of the width on the +x side
   of the point and pivot_y the fraction of the height on the -y side (before rotation); 0.5 for
   both centers it. */
void hud_sprite(f32 px, f32 py, f32 width, f32 height, f32 angle, s32 tex_width, s32 tex_height, long tex0, s32 depth, s32 color,
                   s32 flip_x, s32 flip_y, f32 pivot_x, f32 pivot_y) {
    vu0_v4 height_axis, width_axis, pivot, scaled, corner0, corner1, corner2, corner3;
    s32 u0, u1, v0, v1;
    f32 rest_x, rest_y, sin_angle;
    long depth_bits;
    u8 mirror_x = flip_x;
    u8 mirror_y = flip_y;
    if (mirror_x) {
        u0 = tex_width << 4;
        u1 = 0x10;
    } else {
        u1 = tex_width << 4;
        u0 = 0x10;
    }
    if (mirror_y) {
        v0 = tex_height << 20;
        v1 = 0x100000;
    } else {
        v1 = tex_height << 20;
        v0 = 0x100000;
    }
    pivot.x = px;
    pivot.y = py;
    sin_angle = fast_sin(angle);
    rest_x = 1.0f;
    rest_y = rest_x - pivot_y;
    rest_x = rest_x - pivot_x;
    height_axis.x = height * sin_angle;
    height_axis.y = height * fast_cos(angle);
    width_axis.x = width * fast_cos(angle);
    width_axis.y = -width * fast_sin(angle);
    vec_scale(&scaled.x, &height_axis, rest_y);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(pivot));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(r1)); }
    vec_scale(&scaled.x, &width_axis, rest_x);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner0));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(r1)); }
    vec_scale(&scaled.x, &height_axis, rest_y);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(pivot));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(r1)); }
    vec_scale(&scaled.x, &width_axis, pivot_x);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner1));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(r1)); }
    vec_scale(&scaled.x, &height_axis, pivot_y);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(pivot));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(r1)); }
    vec_scale(&scaled.x, &width_axis, rest_x);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner2));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(r1)); }
    vec_scale(&scaled.x, &height_axis, pivot_y);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(pivot));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(r1)); }
    vec_scale(&scaled.x, &width_axis, pivot_x);
    { vu0_q r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(corner3));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(scaled));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(r2), "j"(r1));
      __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(r2)); }
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_00 = 0x10000007;
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_04 = 0;
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_08 = 0;
    *(u32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_0C = 0x50000007;
    depth_bits = (long)depth << 32;
    {
        long *data = (long *)(packet_write_ptr + 0x10);
        packet_write_ptr = (s32)data;
        data[0] = 0xB400000000008001UL;
        data[2] = tex0;
        data[1] = (0xA6A6A6A6UL << 11) | 0x106;
        data[4] = color;
        data[3] = 0x154;
        data[5] = u0 | v0;
        data[6] = ((s32)(corner0.x * 16.0f) + screen_offset_x_0038C0B8 - 8) | ((long)((s32)(corner0.y * 16.0f) + screen_offset_y_0038C0B8 - 8) << 16) | depth_bits;
        data[7] = u1 | v0;
        data[8] = ((s32)(corner1.x * 16.0f) + screen_offset_x_0038C0B8 - 8) | ((long)((s32)(corner1.y * 16.0f) + screen_offset_y_0038C0B8 - 8) << 16) | depth_bits;
        data[9] = u0 | v1;
        data[10] = ((s32)(corner2.x * 16.0f) + screen_offset_x_0038C0B8 - 8) | ((long)((s32)(corner2.y * 16.0f) + screen_offset_y_0038C0B8 - 8) << 16) | depth_bits;
        data[11] = u1 | v1;
        data[12] = ((s32)(corner3.x * 16.0f) + screen_offset_x_0038C0B8 - 8) | ((long)((s32)(corner3.y * 16.0f) + screen_offset_y_0038C0B8 - 8) << 16) | depth_bits;
        data[13] = 0;
    }
    packet_write_ptr += 0x70;
}
/* localdecomp:end func_0038C0B8 */

/* localdecomp:start func_0038C518 */
extern u8 textured_quad_gif_tag[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} AppendSpriteDmaTag;

/* Writes a textured, per-vertex colored quad into the packet from four positions, texture
   coordinates and colors, using texture tex0. A nonzero clamp turns on texture clamping. */
void draw_textured_quad(long *positions, struct DrawTexturedQuadRecord3 *uvs, struct DrawTexturedQuadRecord3 *colors, long tex0, s32 clamp) {
    AppendSpriteDmaTag *dma_tag;
    struct PacketWritePtrRecord *data_tag;
    struct DrawTexturedQuadRecord *data;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_00 = 0x10000009;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_04 = 0;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_08 = 0;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_0C = 0x50000009;
    dma_tag = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)dma_tag + 0x10;
    *(vu0_q *)&dma_tag->unk_10 = *(vu0_q *)textured_quad_gif_tag;
    data_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    data = &data_tag->unk_10;
    packet_write_ptr = (s32)data;
    if (clamp) {
        data_tag->unk_10 = 5;
    } else {
        data_tag->unk_10 = 0;
    }
    data->tex = tex0;
    data->unk_10 = 0x154;
    data->colors = colors->colors;
    data->colors2 = uvs->colors;
    data->unk_28 = positions[0];
    data->unk_30 = colors->unk_04;
    data->unk_38 = uvs->unk_04;
    data->unk_40 = positions[1];
    data->unk_48 = colors->unk_08;
    data->unk_50 = uvs->unk_08;
    data->unk_58 = positions[2];
    data->unk_60 = colors->unk_0C;
    data->unk_68 = uvs->unk_0C;
    data->unk_70 = positions[3];
    *(long *)&data->unk_78 = 0;
    packet_write_ptr = packet_write_ptr + 0x80;
}
/* localdecomp:end func_0038C518 */

/* localdecomp:start func_0038C628 */
extern u8 gradient_quad_gif_tag[];
/* Writes an untextured, blended quad from four packed positions and two colors: colors[0] goes
   to vertices 0 and 2, colors[1] to vertices 1 and 3. */
void draw_gradient_quad(long *positions, s32 *colors) {
    struct PacketWritePtrRecord *data_tag;
    struct DrawGradientQuadRecord *data;
    struct DrawGradientQuadDmaTag *dma_tag;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_00 = 0x10000005;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_04 = 0;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_08 = 0;
    *(s32 *)&((PacketWritePtrData *)packet_write_ptr)->unk_0C = 0x50000005;
    dma_tag = (struct DrawGradientQuadDmaTag *)packet_write_ptr;
    packet_write_ptr = (s32)dma_tag + 0x10;
    *(vu0_q *)&dma_tag->unk_10 = *(vu0_q *)gradient_quad_gif_tag;
    data_tag = (struct PacketWritePtrRecord *)packet_write_ptr;
    data = &data_tag->unk_10;
    packet_write_ptr = (s32)data;
    data_tag->unk_10 = 0x4C;
    data->unk_08 = colors[0];
    data->unk_10 = positions[0];
    data->unk_18 = positions[2];
    data->unk_20 = colors[1];
    data->unk_28 = positions[1];
    data->unk_30 = positions[3];
    *(long *)&data->unk_38 = 0;
    packet_write_ptr = packet_write_ptr + 0x40;
}
/* localdecomp:end func_0038C628 */
