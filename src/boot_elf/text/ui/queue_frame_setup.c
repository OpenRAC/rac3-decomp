#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/queue_frame_setup.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void queue_frame_setup(void);
extern void set_display_registers(void);
/* --- end of declarations from other files --- */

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

/* localdecomp:start func_00388348 */
extern u32 *packet_write_ptr_00388348;
__asm__(".extern D_001DA050_g, 4");
extern u32 *packet_write_ptr_g;
extern u8 gfx_frame_start_packet[];
extern u8 draw_env_packet[];
extern long gs_scissor_regs[];
extern struct RenderViewState render_view_state;
extern void copy_memory_aligned();
extern void packet_set_gs_register(s32, unsigned long);
/* Appends the commands that start a frame's drawing to the DMA chain: the data at `gfx_frame_start_packet`,
   the draw environment at `draw_env_packet`, the view's scissor rectangle for both drawing contexts and
   the view's fog color. */
void queue_frame_setup(void) {
    packet_write_ptr_00388348[0] = 0x30000013;
    packet_write_ptr_00388348[1] = (u32)gfx_frame_start_packet;
    packet_write_ptr_00388348[2] = 0;
    packet_write_ptr_00388348[3] = 0x50000013;
    packet_write_ptr_00388348 += 4;
    packet_write_ptr_00388348[0] = 0x30000009;
    packet_write_ptr_00388348[1] = (u32)draw_env_packet;
    packet_write_ptr_00388348[2] = 0;
    packet_write_ptr_00388348[3] = 0x50000009;
    packet_write_ptr_00388348 += 4;
    packet_write_ptr_00388348[0] = 0x10000003;
    packet_write_ptr_00388348[1] = 0;
    packet_write_ptr_00388348[2] = 0;
    packet_write_ptr_00388348[3] = 0x50000003;
    gs_scissor_regs[2] = render_view_state.unk_240 | ((long)render_view_state.unk_244 << 16) | ((long)render_view_state.unk_248 << 32) | ((long)render_view_state.unk_24C << 48);
    packet_write_ptr_00388348 += 4;
    gs_scissor_regs[4] = render_view_state.unk_240 | ((long)render_view_state.unk_244 << 16) | ((long)render_view_state.unk_248 << 32) | ((long)render_view_state.unk_24C << 48);
    copy_memory_aligned(packet_write_ptr_00388348, gs_scissor_regs, 0x30);
    packet_write_ptr_g = (u32 *)((u8 *)packet_write_ptr_00388348 + 0x30);
    packet_set_gs_register(0x3D, render_view_state.unk_250 | ((long)render_view_state.unk_254 << 8) | ((long)render_view_state.unk_258 << 16));
    packet_set_gs_register(0x51, 0);
}
/* localdecomp:end func_00388348 */

extern unsigned long gfx_display_register_values[];
/* localdecomp:start func_00388518 */
/* Writes the display registers of the GS (the chip's video output) from the three values at
   `gfx_display_register_values`, using the same framebuffer and display settings for both read circuits. */
void set_display_registers(void) {
    *(volatile unsigned long *)0x120000E0 = 0;
    *(volatile unsigned long *)0x12000000 = 0xFFA1;
    *(volatile unsigned long *)0x12000020 = gfx_display_register_values[0];
    *(volatile unsigned long *)0x12000070 = gfx_display_register_values[1];
    *(volatile unsigned long *)0x12000090 = gfx_display_register_values[1];
    *(volatile unsigned long *)0x12000080 = gfx_display_register_values[2];
    *(volatile unsigned long *)0x120000A0 = gfx_display_register_values[2];
    *(volatile unsigned long *)0x120000D0 = 0;
}
/* localdecomp:end func_00388518 */

/* localdecomp:start func_00388590 */
extern void render_target_begin(s32, s32, s32, s32);
extern void gfx_draw_center_mask_rect(s32, s32);
/* Redirects drawing to an offscreen texture of 2^width_log2 by 2^height_log2 pixels at the top
   of video memory, then draws over a 256 by 256 area, probably to clear it. */
void begin_texture_render(s32 width_log2, s32 height_log2) {
    s32 size_log2 = width_log2 + height_log2;
    if (size_log2 > 16) {
        size_log2 = 16;
    }
    render_target_begin(width_log2, height_log2, ((0x3FF000 - (4 << size_log2)) >> 13) << 13, 1);
    packet_set_gs_register(0x47, 0x30000);
    packet_set_gs_register(0x42, 0x8000000044);
    gfx_draw_center_mask_rect(0x100, 0x100);
    packet_set_gs_register(0x42, 0x8000000044);
}
/* localdecomp:end func_00388590 */
