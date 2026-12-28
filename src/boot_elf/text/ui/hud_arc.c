#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_arc.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "pvars/florana.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
void copy_qwords(void *, void *, s32);
extern void angle_add(f32, f32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void vec_scale(f32 *, void *, f32);
extern vu0_q camera_eye_position[];
extern void copy_qwords();
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern long fx_tex0(s32);
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern void hud_arc(s32, s32, s32, s32, struct DrawTexturedQuadRecord3 *, struct DrawTexturedQuadRecord3 *, s32, s32, f32, f32);
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern void mat4_multiply();
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern struct OcclusionDirectionTableAlt *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right, gs_window_bottom;
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern s32 vu1_loaded_program;
extern unsigned long screen_copy_tex0_256, screen_copy_tex0_64;
extern s32 packet_write_ptr;
extern s32 screen_offset_x_0038B500, screen_offset_y_0038B500;
extern s32 screen_offset_x_0038BA50, screen_offset_y_0038BA50;
extern s32 screen_offset_x_0038BC30, screen_offset_y_0038BC30;

extern void draw_textured_quad(long *, struct DrawTexturedQuadRecord3 *, struct DrawTexturedQuadRecord3 *, long, s32);
/* localdecomp:start func_0038C8E0 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */


/* Draws part of a textured ring centered on (x, y) between two radii, as 16 quads stepping
   (end_angle - start_angle) / n radians each. a4 and a5 are per-corner attribute arrays passed
   on to each quad; col selects the texture. */
void hud_arc(s32 x, s32 y, s32 radius_a, s32 radius_b, struct DrawTexturedQuadRecord3 *a4, struct DrawTexturedQuadRecord3 *a5, s32 col, s32 n, f32 start_angle, f32 end_angle) {
    long base = 0xFFFFF000000000;
    long corners[4];
    Vec4f v0, v1;
    long texture;
    f32 step, angle, next_angle;
    s32 i;
    texture = fx_tex0(col);
    step = (end_angle - start_angle) / (f32)n;
    angle = ((f32 (*)(f32, f32))angle_add)(start_angle, DEG_TO_RAD(90.0f));
    next_angle = ((f32 (*)(f32, f32))angle_add)(angle, step);
    for (i = 15; i >= 0; i--) {
        v0.x = fast_cos(angle);
        v0.y = fast_sin(angle);
        v0.z = 0.0f;
        v1.x = fast_cos(next_angle);
        v1.y = fast_sin(next_angle);
        v1.z = 0.0f;
        angle = next_angle;
        corners[0] = ((long)(s32)(v0.x * (f32)radius_a) + x) + (((long)(s32)(v0.y * (f32)radius_a) + y) << 16) + base;
        corners[1] = ((long)(s32)(v0.x * (f32)radius_b) + x) + (((long)(s32)(v0.y * (f32)radius_b) + y) << 16) + base;
        corners[2] = ((long)(s32)(v1.x * (f32)radius_a) + x) + (((long)(s32)(v1.y * (f32)radius_a) + y) << 16) + base;
        corners[3] = ((long)(s32)(v1.x * (f32)radius_b) + x) + (((long)(s32)(v1.y * (f32)radius_b) + y) << 16) + base;
        draw_textured_quad(corners, a5, a4, texture, 1);
        next_angle = ((f32 (*)(f32, f32))angle_add)(angle, step);
    }
}
/* localdecomp:end func_0038C8E0 */
TEXT_PADDING(2);

/* localdecomp:start func_0038CB30 */
__asm__(".extern D_001D5880, 4");
extern f32 D_001D5880;
extern struct RenderViewState render_view_state;
extern long gs_scissor_regs[];
extern u8 vu1_draw_program[];
extern void mat4_scale_uniform(f32 *, f32);
extern u16 vu1_draw_program_qwords[];
extern void packet_add_dma_ref(s32, u32);
extern void packet_add_draw_environment(void);


/* Builds a DMA packet that sets up VU1 for drawing: two matrices transformed by a 1024x scale
   with an offset from `camera_eye_position` (probably the camera position), some constants and a
   microprogram call. Then updates the two scissor values from the view's limits and sends them. */
void fx_strip_vu1_setup(void) {
    f32 matrix[12];
    f32 translation[4];
    struct FxStripVu1SetupPacketWritePtr *packet;
    struct FloranaEnemyProjectileVars *packet_matrix;
    u8 *dma_tag;
    struct RenderViewState *view;
    mat4_scale_uniform(matrix, 1024.0f);
    vec_scale(translation, camera_eye_position, -1024.0f);
    translation[3] = 1.0f;
    if (vu1_loaded_program != 8) {
        packet_add_dma_ref((s32)vu1_draw_program, vu1_draw_program_qwords[0]);
        vu1_loaded_program = 8;
    }
    *(s32 *)&((DmaTag *)packet_write_ptr)->a = 0x10000000;
    *(s32 *)&((DmaTag *)packet_write_ptr)->b = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr)->c = 0x11000000;
    *(s32 *)&((DmaTag *)packet_write_ptr)->d = 0x1000404;
    packet = (struct FxStripVu1SetupPacketWritePtr *)packet_write_ptr;
    packet->unk_10 = 0;
    packet->unk_14 = 0;
    packet->unk_18 = 0;
    packet->unk_1C = 0x6C0C43A4;
    packet_matrix = (struct FloranaEnemyProjectileVars *)(packet->unk_20);
    mat4_multiply(packet_matrix, (u8 *)camera_eye_position - 0x100, matrix);
    packet_matrix->position.z += D_001D5880;
    packet_matrix = (struct FloranaEnemyProjectileVars *)(packet->unk_60);
    mat4_multiply(packet_matrix, (u8 *)camera_eye_position - 0x80, matrix);
    packet_matrix->position.z += D_001D5880;
    view = &render_view_state;
    packet->unk_A0 = 0x8000;
    packet->unk_A4 = 0x303EC000;
    packet->unk_A8 = 0x412;
    packet->fog_mul = view->fog_mul;
    *(vu0_q *)&packet->unk_B0 = view->unk_190;
    *(vu0_q *)&packet->unk_C0 = view->unk_1A0;
    packet->fog_far_int = view->fog_far_int;
    *(f32 *)&packet->unk_D4 = view->fog_near_int;
    *(s32 *)&packet->unk_E0 = 0x3000000;
    *(s32 *)&packet->unk_E4 = 0x20001D2;
    *(s32 *)&packet->unk_E8 = 0x15000000;
    *(s32 *)&packet->unk_D8 = 0;
    *(s32 *)&packet->unk_DC = 0;
    packet->unk_EC = 0;
    packet_matrix = (struct FloranaEnemyProjectileVars *)(&packet->unk_F0);
    dma_tag = (u8 *)packet_write_ptr;
    *(s32 *)dma_tag |= (((u8 *)packet_matrix - dma_tag) >> 4) - 1;
    packet_write_ptr = (s32)packet_matrix;
    gs_scissor_regs[2] = view->unk_240 | ((long)view->unk_244 << 16) | ((long)view->unk_248 << 32) | ((long)view->unk_24C << 48);
    gs_scissor_regs[4] = view->unk_240 | ((long)view->unk_244 << 16) | ((long)view->unk_248 << 32) | ((long)view->unk_24C << 48);
    packet_add_draw_environment();
}
/* localdecomp:end func_0038CB30 */
