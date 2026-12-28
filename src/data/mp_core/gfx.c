#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 mp_frame_copy_registers[] = {
#include "data_inc/D_001A4060_002836A8.inc"
};

u8 mp_launch_flag_count[] = {
#include "data_inc/D_0024139D.inc"
};

s32 mp_screen_effects_ready[] = {
#include "data_inc/D_00241474.inc"
};

s32 mp_glow_capture_bytes[] = {
#include "data_inc/D_00241478.inc"
};

s32 mp_glow_composite_bytes[] = {
#include "data_inc/D_0024147C.inc"
};

s32 mp_blur_capture_bytes[] = {
#include "data_inc/D_00241480.inc"
};

s32 mp_blur_composite_bytes[] = {
#include "data_inc/D_00241484.inc"
};

s32 mp_effect_width[] = {
#include "data_inc/D_00241488.inc"
};

s32 mp_effect_height[] = {
#include "data_inc/D_0024148C.inc"
};

s32 mp_blur_first_buffer[] = {
#include "data_inc/D_002414B0.inc"
};

u32 mp_effect_copy_tex0[] = {
#include "data_inc/D_00241B30.inc"
};

u32 mp_small_effect_copy_tex0[] = {
#include "data_inc/D_00241B38.inc"
};

s32 mp_frame_palette_block[] = {
#include "data_inc/D_00241B40.inc"
};

s32 mp_last_local_view[] = {
#include "data_inc/D_00241D64.inc"
};

s32 mp_packet_reserved_bytes[] = {
#include "data_inc/D_00241D70.inc"
};

s32 mp_packet_secondary_reserve[] = {
#include "data_inc/D_00241D74.inc"
};

s32 mp_effect_reserved_vram[] = {
#include "data_inc/D_00242664.inc"
};

u8 mp_glow_extra_filter[] = {
#include "data_inc/D_00242680.inc"
};

u8 mp_display_copy_trailer[] = {
#include "data_inc/D_00242940.inc"
};

u8 mp_scene_draw_packet[] = {
#include "data_inc/D_00242970.inc"
};

u8 mp_display_copy_preamble[] = {
#include "data_inc/D_002429B0.inc"
};

u8 mp_alternate_copy_preamble[] = {
#include "data_inc/D_002429D0.inc"
};

u32 mp_projection_viewport_factors[] = {
#include "data_inc/D_00242BE0.inc"
};

u8 mp_flat_box_setup_tag[] = {
#include "data_inc/D_00242CE0.inc"
};

u8 mp_flat_box_vertex_tag[] = {
#include "data_inc/D_00242CF0.inc"
};

u8 mp_shaded_box_tag[] = {
#include "data_inc/D_00242D80.inc"
};

u8 mp_texture_upload_tail[] = {
#include "data_inc/D_00242E70.inc"
};

u32 mp_projection_fog_multiplier[] = {
#include "data_inc/D_00243150.inc"
};

s32 mp_packet_pending_mask[] = {
#include "data_inc/D_00243B18.inc"
};

s32 mp_level_packet_sizes[] = {
#include "data_inc/D_0027A340.inc"
};

u32 mp_projection_constants[] = {
#include "data_inc/D_0027A480.inc"
};

u32 mp_geometry_projection_coefficients[] = {
#include "data_inc/D_0027A530.inc"
};

u32 mp_projection_fog_limits[] = {
#include "data_inc/D_0027A5E0.inc"
};

u32 mp_projection_scale_packet[] = {
#include "data_inc/D_0027A630.inc"
};

u8 mp_font_page_4bit_packet[] = {
#include "data_inc/D_0027A7C0.inc"
};

u8 mp_font_page_8bit_packet[] = {
#include "data_inc/D_0027A830.inc"
};

u8 mp_font_small_palette_packet[] = {
#include "data_inc/D_0027A8A0.inc"
};

u8 mp_font_large_palette_packet[] = {
#include "data_inc/D_0027A910.inc"
};

u32 mp_fog_multiplier_table[] = {
#include "data_inc/D_0027AC90.inc"
};
