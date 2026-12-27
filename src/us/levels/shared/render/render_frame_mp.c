#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_00587B70 */
extern struct SkyData *sky_data_mp_us;
__asm__(".extern D_L39_0024CA20, 16");
extern s32 render_part_mask_mp_us;
__asm__(".extern D_L39_0024BAC4, 16");
extern s32 D_L39_0024BC58;
__asm__(".extern D_L39_0024BC58, 16");
extern s32 glow_pending_mp_us;
__asm__(".extern D_L39_00245D30, 16");
extern s32 vram_reserved_top_size_mp_us;
__asm__(".extern D_L39_00245D34, 16");
extern s32 D_L39_0024BB10;
__asm__(".extern D_L39_0024BB10, 16");
extern s32 D_L39_0024BB14;
__asm__(".extern D_L39_0024BB14, 16");
extern u8 screen_overlay_mp_us;
__asm__(".extern D_L39_002426A0, 4");
extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern s32 D_L39_0024BB08;
__asm__(".extern D_L39_0024BB08, 16");
extern s32 D_L39_0024BB0C;
__asm__(".extern D_L39_0024BB0C, 16");
extern s32 D_L39_0024BB38;
__asm__(".extern D_L39_0024BB38, 16");
extern s32 depth_blur_pending_mp_us;
__asm__(".extern D_L39_00245D4C, 16");
extern s32 depth_blur_previous_mp_us;
__asm__(".extern D_L39_00245D50, 16");
extern RenderFrameView hud_texture_pairs_mp_us __attribute__((section(".sdata")));
extern s32 D_L39_00241298_00587B70;
__asm__(".extern D_L39_00241298_00587B70, 16");
extern struct GameCamera mp_game_cameras_us[];
extern u8 screen_fill_red_mp_us;
__asm__(".extern D_L39_00245040, 16");
extern u8 screen_fill_green_mp_us;
__asm__(".extern D_L39_00245041, 16");
extern u8 screen_fill_blue_mp_us;
__asm__(".extern D_L39_00245042, 16");
extern u8 screen_fill_alpha_mp_us;
__asm__(".extern D_L39_00245043, 16");
extern f32 screen_fade_mp_us;
__asm__(".extern D_L39_0024BAD0, 16");
extern f32 D_L39_0024BAD8_00587B70[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAD8_00587B70, 16");
extern s32 mp_last_local_player_index_us;
__asm__(".extern D_L39_00242A94, 4");
extern u8 D_L39_00242624;
__asm__(".extern D_L39_00242624, 4");
extern s32 D_L39_00242688;
__asm__(".extern D_L39_00242688, 4");
extern u8 mp_scene_vif0_chain_us[];
extern s32 mp_player_settings_us[];
extern f32 render_time_fraction_mp_us;
__asm__(".extern D_L39_0024BC4C, 16");
extern int D_L39_002BA140[];
extern char D_L39_002B86A0[];
extern u64 D_L39_0025D960[];
extern u64 D_L39_0049A920[];
extern s32 local_hero_vehicle_view_mode_us;
__asm__(".extern D_L39_0024BC90, 16");

extern void queue_clear_packet_us(s32);
extern void view_matrices_update_us(void);
extern void anim_pose_slots_update_us(void);
extern void occlusion_update_us(void);
extern void draw_environment_emit_mp_us(void);
extern void sky_draw_mp(void);
extern void gfx_begin_render_frame(void);
extern void packet_add_irq_tag_us(s32);
extern void gfx_frame_vif0_chains_run_mp(void);
extern void gs_alpha_blend_state_add(void);
extern void texture_paging_begin_mp(s32);
extern void draw_callbacks3_run(void);
extern void dma_close_draw_section_us(void);
extern void gs_state_packet_add_1d9d80(void);
extern void gfx_begin_render_setup(void);
extern void screen_overlay_draw_mp(u8 *);
extern void draw_callbacks4_run(void);
extern void cutscene_screen_draw_mp(void);
extern void moby_draw_all_us(void);
extern void draw_callbacks2_run(void);
extern void random_point_near_us(s32, unsigned long);
extern void lens_flare_draw_us(void);
extern void front_flat_decals_draw_us(void);
extern void mp_flush_cache_us(s32);
extern void particle_draw_all_us(void);
extern void draw_callbacks_run(void);
extern void glow_draw_blur_us(s32);
extern void glow_draw_composite_us(void);
extern void depth_blur_draw_us(s32);
extern void front_frame_draw_callbacks_run_us(void);
extern void reticle_markers_draw_mp(s32);
extern void gfx_frame_texture_copy_send(void);
extern s32 screen_is_pending_us(s32);
extern void letterbox_bars_draw_mp_us(void);
extern void map_reveal_set_disabled(s32);
extern void gui_object_draw_mp(void);
extern void hud_widgets_draw_us(void);
extern void mp_screen_fade_update(void);
extern void gui_run_callbacks_before_draw(void);
extern void front_gui_draw_context_us(s32);
extern void gui_run_callbacks_after_draw(void);
extern void help_box_draw_mp_us(void);
extern void subtitles_draw_mp_us(void);
extern void screen_fill_rgba_mp_us(s32, s32, s32, s32);
extern void draw_banded_overlay_us(void);
extern void vif0_send_chain_us(void *);
extern void packet_wait_flags_us(s32);
extern void tfrag_lights_apply_us(void *);
extern void func_003C9AE0(void);
extern void tie_proc_us(void);
extern void func_003D46E0(void);
extern void shrub_lights_apply_us(void *);
extern void func_003D98D0(void);
extern void patch_moby_gifs_us(void);
extern void fog_apply_us(s32);

/* true when bit 0 of a flags byte is clear */
static __inline__ s32 flagOff_00588CE0(u8 flags) { return !(flags & 1); }
/* Draws one frame for a view. The bits of `render_part_mask_mp` select the parts (sky, terrain,
   scenery, mobys, effects, HUD, fades and so on). It measures the CPU time taken, then patches
   the texture uploads and finishes the renderer state for the frame. */
void render_frame_mp_us(s32 a0) {
    s32 t;
    f32 d;

    if (sky_data_mp_us == 0 || sky_data_mp_us->unk_04 != 0 || flagOff_00588CE0(render_part_mask_mp_us)) {
        queue_clear_packet_us(0);
    }
    view_matrices_update_us();
    anim_pose_slots_update_us();
    occlusion_update_us();
    draw_environment_emit_mp_us();
    D_L39_0024BC58 = -1;
    glow_pending_mp_us = 0;
    vram_reserved_top_size_mp_us = 0;
    if (sky_data_mp_us != 0 && (render_part_mask_mp_us & 1)) {
        sky_draw_mp();
    }
    if ((render_part_mask_mp_us & 2)) {
        gfx_begin_render_frame();
    }
    packet_add_irq_tag_us(0x2010000);
    if ((render_part_mask_mp_us & 4)) {
        gfx_frame_vif0_chains_run_mp();
    }
    packet_add_irq_tag_us(0x2020000);
    if ((render_part_mask_mp_us & 0x20) && D_L39_0024BB10) {
        gs_alpha_blend_state_add();
        texture_paging_begin_mp(1);
        draw_callbacks3_run();
        dma_close_draw_section_us();
        gs_state_packet_add_1d9d80();
    }
    if ((render_part_mask_mp_us & 8)) {
        gfx_begin_render_setup();
    }
    packet_add_irq_tag_us(0x2040000);
    if (screen_overlay_mp_us) {
        screen_overlay_draw_mp(&screen_overlay_mp_us);
    }
    if ((render_part_mask_mp_us & 0x20) && D_L39_0024BB14) {
        gs_alpha_blend_state_add();
        texture_paging_begin_mp(1);
        draw_callbacks4_run();
        dma_close_draw_section_us();
        gs_state_packet_add_1d9d80();
    }
    if ((render_part_mask_mp_us & 0x10)) {
        if (D_L39_002412A8 == 2) {
            cutscene_screen_draw_mp();
        } else {
            moby_draw_all_us();
        }
    }
    packet_add_irq_tag_us(0x2080000);
    texture_paging_begin_mp(0);
    if ((render_part_mask_mp_us & 0x20)) {
        gs_alpha_blend_state_add();
        if (D_L39_0024BB08) {
            draw_callbacks2_run();
        }
        random_point_near_us(0x42, 0x8000000048UL);
        lens_flare_draw_us();
        gs_alpha_blend_state_add();
        front_flat_decals_draw_us();
        random_point_near_us(8, 5);
        gs_alpha_blend_state_add();
        random_point_near_us(0x47, 0x53001);
        mp_flush_cache_us(0);
        particle_draw_all_us();
        D_L39_0024BC58 = 9;
        random_point_near_us(0x47, 0x5360B);
        if (D_L39_0024BB0C) {
            gs_alpha_blend_state_add();
            draw_callbacks_run();
        }
        dma_close_draw_section_us();
        if (glow_pending_mp_us) {
            glow_draw_blur_us(0);
            if (glow_pending_mp_us) {
                glow_draw_composite_us();
            }
        }
        if (depth_blur_pending_mp_us) {
            depth_blur_draw_us(0);
        }
        depth_blur_previous_mp_us = depth_blur_pending_mp_us;
        depth_blur_pending_mp_us = 0;
        texture_paging_begin_mp(0);
        if (D_L39_0024BB38) {
            gs_alpha_blend_state_add();
            front_frame_draw_callbacks_run_us();
        }
        random_point_near_us(0x42, 0x8000000044UL);
        reticle_markers_draw_mp(a0);
        dma_close_draw_section_us();
    }
    gfx_frame_texture_copy_send();
    texture_paging_begin_mp(0);
    gs_alpha_blend_state_add();
    if ((render_part_mask_mp_us & 0x180) && screen_is_pending_us(3) == 0) {
        random_point_near_us(0x47, 0x33001);
        letterbox_bars_draw_mp_us();
        if ((render_part_mask_mp_us & 0x80)) {
            map_reveal_set_disabled(0);
            gui_object_draw_mp();
            t = hud_texture_pairs_mp_us.saved;
            hud_widgets_draw_us();
            hud_texture_pairs_mp_us.saved = t;
            mp_screen_fade_update();
            gui_run_callbacks_before_draw();
            front_gui_draw_context_us(D_L39_00241298_00587B70);
            gui_run_callbacks_after_draw();
            help_box_draw_mp_us();
        }
    }
    if (D_L39_002412A8 == 2) {
        subtitles_draw_mp_us();
    }
    dma_close_draw_section_us();
    if ((render_part_mask_mp_us & 0x40)) {
        random_point_near_us(0x42, 0x8000000044UL);
        if ((mp_game_cameras_us + a0)->unk_450) {
            screen_fill_rgba_mp_us(screen_fill_red_mp_us, screen_fill_green_mp_us, screen_fill_blue_mp_us, screen_fill_alpha_mp_us);
        }
        if (screen_fade_mp_us > 0.0f && mp_last_local_player_index_us == 0) {
            if (screen_fade_mp_us > 1.0f) {
                screen_fade_mp_us = 1.0f;
            }
            screen_fill_rgba_mp_us(0, 0, 0, screen_fade_mp_us * 128.0f);
        }
        if (D_L39_0024BAD8_00587B70[0] > 0.0f && mp_last_local_player_index_us == 0) {
            if (D_L39_0024BAD8_00587B70[0] > 1.0f) {
                D_L39_0024BAD8_00587B70[0] = 1.0f;
            }
            screen_fill_rgba_mp_us(0xFF, 0xFF, 0xFF, D_L39_0024BAD8_00587B70[a0] * 128.0f);
        }
        if (D_L39_00242624 && D_L39_00242688) {
            draw_banded_overlay_us();
        }
    }
    vif0_send_chain_us(mp_scene_vif0_chain_us);
    mp_flush_cache_us(0);
    d = (f32)*(volatile u32 *)0x10000800;
    render_time_fraction_mp_us = d / (mp_player_settings_us[0] ? 11520.0f : 9600.0f);
    packet_wait_flags_us(2);
    if ((render_part_mask_mp_us & 2)) {
        tfrag_lights_apply_us(D_L39_002BA140);
        func_003C9AE0();
    }
    packet_wait_flags_us(4);
    if ((render_part_mask_mp_us & 4)) {
        D_L39_0049A920[0] = D_L39_0025D960[0];
        D_L39_0049A920[1] = D_L39_0025D960[-1];
        D_L39_0049A920[2] = D_L39_0025D960[2];
        tie_proc_us();
        func_003D46E0();
    }
    packet_wait_flags_us(8);
    if ((render_part_mask_mp_us & 8)) {
        shrub_lights_apply_us(D_L39_002B86A0);
        func_003D98D0();
    }
    packet_wait_flags_us(0x10);
    if ((render_part_mask_mp_us & 0x10)) {
        patch_moby_gifs_us();
    }
    fog_apply_us(a0);
    local_hero_vehicle_view_mode_us = 0;
}
/* localdecomp:end func_L39_00587B70 */
