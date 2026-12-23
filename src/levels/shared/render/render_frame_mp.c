#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_00588CE0 */
typedef struct { u8 pad[4]; s16 h4; } SkyHeader;
typedef struct { u8 pad[0x450]; s32 f450; u8 pad2[0xC]; } ViewCameraFill;
extern SkyHeader *sky_data_mp;
__asm__(".extern D_L39_0024C920, 16");
extern s32 render_part_mask_mp;
__asm__(".extern D_L39_0024B9C4, 16");
extern s32 D_L39_0024BB58;
__asm__(".extern D_L39_0024BB58, 16");
extern s32 glow_pending_mp;
__asm__(".extern D_L39_00245BB0, 16");
extern s32 vram_reserved_top_size_mp;
__asm__(".extern D_L39_00245BB4, 16");
extern s32 D_L39_0024BA10;
__asm__(".extern D_L39_0024BA10, 16");
extern s32 D_L39_0024BA14;
__asm__(".extern D_L39_0024BA14, 16");
extern u8 screen_overlay_mp;
__asm__(".extern D_L39_00242520, 4");
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 D_L39_0024BA08;
__asm__(".extern D_L39_0024BA08, 16");
extern s32 D_L39_0024BA0C;
__asm__(".extern D_L39_0024BA0C, 16");
extern s32 D_L39_0024BA38;
__asm__(".extern D_L39_0024BA38, 16");
extern s32 depth_blur_pending_mp;
__asm__(".extern D_L39_00245BCC, 16");
extern s32 depth_blur_previous_mp;
__asm__(".extern D_L39_00245BD0, 16");
typedef struct { void *f0; void *f4; void *f8; u8 padC[0xC]; s32 f18; } S2_00588CE0;
extern S2_00588CE0 hud_frame_refs_mp __attribute__((section(".sdata")));
extern s32 split_screen_view_index;
__asm__(".extern D_L39_00241118, 16");
extern ViewCameraFill mp_game_cameras[];
extern u8 screen_fill_red_mp;
__asm__(".extern D_L39_00244EC0, 16");
extern u8 screen_fill_green_mp;
__asm__(".extern D_L39_00244EC1, 16");
extern u8 screen_fill_blue_mp;
__asm__(".extern D_L39_00244EC2, 16");
extern u8 screen_fill_alpha_mp;
__asm__(".extern D_L39_00244EC3, 16");
extern f32 screen_fade_mp;
__asm__(".extern D_L39_0024B9D0, 16");
extern f32 screen_white_fade_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B9D8, 16");
extern s32 mp_last_local_player_index;
__asm__(".extern D_L39_00242914, 4");
extern u8 D_L39_002424A4;
__asm__(".extern D_L39_002424A4, 4");
extern s32 D_L39_00242508;
__asm__(".extern D_L39_00242508, 4");
extern u8 mp_scene_vif0_chain[];
extern s32 mp_player_settings[];
extern f32 render_time_fraction_mp;
__asm__(".extern D_L39_0024BB4C, 16");
extern int D_L39_002BA040[];
extern char D_L39_002B85A0[];
extern u64 D_L39_0025D860[];
extern u64 D_L39_0049A860[];
extern s32 local_hero_vehicle_view_mode;
__asm__(".extern D_L39_0024BB90, 16");

extern void queue_clear_packet(s32);
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void occlusion_update(void);
extern void draw_environment_emit_mp(void);
extern void sky_draw_mp(void);
extern void func_L39_005F4690(void);
extern void packet_add_irq_tag(s32);
extern void gfx_frame_vif0_chains_run_mp(void);
extern void gs_alpha_blend_state_add(void);
extern void texture_paging_begin_mp(s32);
extern void draw_callbacks3_run(void);
extern void dma_close_draw_section(void);
extern void func_L01_004C5DC8(void);
extern void func_L39_005EDE28(void);
extern void screen_overlay_draw_mp(u8 *);
extern void draw_callbacks4_run(void);
extern void cutscene_screen_draw_mp(void);
extern void moby_draw_all(void);
extern void draw_callbacks2_run(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void lens_flare_draw(void);
extern void front_flat_decals_draw(void);
extern void mp_flush_cache(s32);
extern void particle_draw_all(void);
extern void draw_callbacks_run(void);
extern void glow_draw_blur(s32);
extern void glow_draw_composite(void);
extern void depth_blur_draw(s32);
extern void front_frame_draw_callbacks_run(void);
extern void reticle_markers_draw_mp(s32);
extern void gfx_frame_texture_copy_send(void);
extern s32 screen_is_pending(s32);
extern void letterbox_bars_draw_mp(void);
extern void map_reveal_set_disabled(s32);
extern void gui_object_draw_mp(void);
extern void hud_widgets_draw(void);
extern void mp_screen_fade_update(void);
extern void gui_run_callbacks_before_draw(void);
extern void front_gui_draw_context(s32);
extern void gui_run_callbacks_after_draw(void);
extern void help_box_draw_mp(void);
extern void subtitles_draw_mp(void);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);
extern void draw_banded_overlay(void);
extern void vif0_send_chain(void *);
extern void packet_wait_flags(s32);
extern void tfrag_lights_apply(void *);
extern void patch_tfrag_gifs(void);
extern void tie_proc(void);
extern void patch_tie_gifs(void);
extern void moby_lights_apply(void *);
extern void shrub_patch_packet_textures(void);
extern void patch_moby_gifs(void);
extern void fog_apply(s32);

/* true when bit 0 of a flags byte is clear */
static __inline__ s32 flagOff_00588CE0(u8 flags) { return !(flags & 1); }
/* Draws one frame for a view. The bits of `render_part_mask_mp` select the parts (sky, terrain,
   scenery, mobys, effects, HUD, fades and so on). It measures the CPU time taken, then patches
   the texture uploads and finishes the renderer state for the frame. */
void render_frame_mp(s32 view) {
    s32 saved_value;
    f32 load;

    if (sky_data_mp == 0 || sky_data_mp->h4 != 0 || flagOff_00588CE0(render_part_mask_mp)) {
        queue_clear_packet(0);
    }
    view_matrices_update();
    anim_pose_slots_update();
    occlusion_update();
    draw_environment_emit_mp();
    D_L39_0024BB58 = -1;
    glow_pending_mp = 0;
    vram_reserved_top_size_mp = 0;
    if (sky_data_mp != 0 && (render_part_mask_mp & 1)) {
        sky_draw_mp();
    }
    if ((render_part_mask_mp & 2)) {
        func_L39_005F4690();
    }
    packet_add_irq_tag(0x2010000);
    if ((render_part_mask_mp & 4)) {
        gfx_frame_vif0_chains_run_mp();
    }
    packet_add_irq_tag(0x2020000);
    if ((render_part_mask_mp & 0x20) && D_L39_0024BA10) {
        gs_alpha_blend_state_add();
        texture_paging_begin_mp(1);
        draw_callbacks3_run();
        dma_close_draw_section();
        func_L01_004C5DC8();
    }
    if ((render_part_mask_mp & 8)) {
        func_L39_005EDE28();
    }
    packet_add_irq_tag(0x2040000);
    if (screen_overlay_mp) {
        screen_overlay_draw_mp(&screen_overlay_mp);
    }
    if ((render_part_mask_mp & 0x20) && D_L39_0024BA14) {
        gs_alpha_blend_state_add();
        texture_paging_begin_mp(1);
        draw_callbacks4_run();
        dma_close_draw_section();
        func_L01_004C5DC8();
    }
    if ((render_part_mask_mp & 0x10)) {
        if (mp_current_mode == 2) {
            cutscene_screen_draw_mp();
        } else {
            moby_draw_all();
        }
    }
    packet_add_irq_tag(0x2080000);
    texture_paging_begin_mp(0);
    if ((render_part_mask_mp & 0x20)) {
        gs_alpha_blend_state_add();
        if (D_L39_0024BA08) {
            draw_callbacks2_run();
        }
        packet_set_gs_register(0x42, 0x8000000048UL);
        lens_flare_draw();
        gs_alpha_blend_state_add();
        front_flat_decals_draw();
        packet_set_gs_register(8, 5);
        gs_alpha_blend_state_add();
        packet_set_gs_register(0x47, 0x53001);
        mp_flush_cache(0);
        particle_draw_all();
        D_L39_0024BB58 = 9;
        packet_set_gs_register(0x47, 0x5360B);
        if (D_L39_0024BA0C) {
            gs_alpha_blend_state_add();
            draw_callbacks_run();
        }
        dma_close_draw_section();
        if (glow_pending_mp) {
            glow_draw_blur(0);
            if (glow_pending_mp) {
                glow_draw_composite();
            }
        }
        if (depth_blur_pending_mp) {
            depth_blur_draw(0);
        }
        depth_blur_previous_mp = depth_blur_pending_mp;
        depth_blur_pending_mp = 0;
        texture_paging_begin_mp(0);
        if (D_L39_0024BA38) {
            gs_alpha_blend_state_add();
            front_frame_draw_callbacks_run();
        }
        packet_set_gs_register(0x42, 0x8000000044UL);
        reticle_markers_draw_mp(view);
        dma_close_draw_section();
    }
    gfx_frame_texture_copy_send();
    texture_paging_begin_mp(0);
    gs_alpha_blend_state_add();
    if ((render_part_mask_mp & 0x180) && screen_is_pending(3) == 0) {
        packet_set_gs_register(0x47, 0x33001);
        letterbox_bars_draw_mp();
        if ((render_part_mask_mp & 0x80)) {
            map_reveal_set_disabled(0);
            gui_object_draw_mp();
            saved_value = hud_frame_refs_mp.f18;
            hud_widgets_draw();
            hud_frame_refs_mp.f18 = saved_value;
            mp_screen_fade_update();
            gui_run_callbacks_before_draw();
            front_gui_draw_context(split_screen_view_index);
            gui_run_callbacks_after_draw();
            help_box_draw_mp();
        }
    }
    if (mp_current_mode == 2) {
        subtitles_draw_mp();
    }
    dma_close_draw_section();
    if ((render_part_mask_mp & 0x40)) {
        packet_set_gs_register(0x42, 0x8000000044UL);
        if ((mp_game_cameras + view)->f450) {
            screen_fill_rgba_mp(screen_fill_red_mp, screen_fill_green_mp, screen_fill_blue_mp, screen_fill_alpha_mp);
        }
        if (screen_fade_mp > 0.0f && mp_last_local_player_index == 0) {
            if (screen_fade_mp > 1.0f) {
                screen_fade_mp = 1.0f;
            }
            screen_fill_rgba_mp(0, 0, 0, screen_fade_mp * 128.0f);
        }
        if (screen_white_fade_mp[0] > 0.0f && mp_last_local_player_index == 0) {
            if (screen_white_fade_mp[0] > 1.0f) {
                screen_white_fade_mp[0] = 1.0f;
            }
            screen_fill_rgba_mp(0xFF, 0xFF, 0xFF, screen_white_fade_mp[view] * 128.0f);
        }
        if (D_L39_002424A4 && D_L39_00242508) {
            draw_banded_overlay();
        }
    }
    vif0_send_chain(mp_scene_vif0_chain);
    mp_flush_cache(0);
    /* 0x10000800 is the EE timer 0 counter; the divisor depends on the PAL flag. */
    load = (f32)*(volatile u32 *)0x10000800;
    render_time_fraction_mp = load / (mp_player_settings[0] ? 11520.0f : 9600.0f);
    packet_wait_flags(2);
    if ((render_part_mask_mp & 2)) {
        tfrag_lights_apply(D_L39_002BA040);
        patch_tfrag_gifs();
    }
    packet_wait_flags(4);
    if ((render_part_mask_mp & 4)) {
        D_L39_0049A860[0] = D_L39_0025D860[0];
        D_L39_0049A860[1] = D_L39_0025D860[-1];
        D_L39_0049A860[2] = D_L39_0025D860[2];
        tie_proc();
        patch_tie_gifs();
    }
    packet_wait_flags(8);
    if ((render_part_mask_mp & 8)) {
        moby_lights_apply(D_L39_002B85A0);
        shrub_patch_packet_textures();
    }
    packet_wait_flags(0x10);
    if ((render_part_mask_mp & 0x10)) {
        patch_moby_gifs();
    }
    fog_apply(view);
    local_hero_vehicle_view_mode = 0;
}
/* localdecomp:end func_L39_00588CE0 */
