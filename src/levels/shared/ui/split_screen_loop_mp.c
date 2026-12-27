#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/render_types.h"



/* localdecomp:start func_L39_005771D0 */
extern s32 mp_last_local_player_index;
extern s32 D_L39_0024C9F4;
extern s32 D_L39_0024CA58_005771D0[];
extern s32 D_L39_0024CA20_005771D0;
extern void (*split_screen_view_setup_funcs[])(void);
extern void (*split_screen_view_after_funcs[])(void);
extern s32 mp_current_mode;
extern s32 split_screen_alternate_mp;
extern s32 frame_step_count_mp;
extern s32 render_part_mask_mp;
extern s32 mp_menu_frame_count;
extern s32 mp_menu_frame_count_l39;
extern ScreenExtent screen_width_l39;
extern unsigned long frame_clock_mp;
extern s32 *mp_local_player_count;
extern s32 video_pal_flag_mp[];
extern void hero_riding_vehicle_kind_0(void);
extern void split_screen_setup_view1(void);
extern void split_screen_setup_view2(void);
extern void split_screen_setup_view3(void);
extern void split_screen_view_order(s32, s32 *);
extern void split_screen_view_render_mp(s32, s32, s32, s32);
extern void reticle_markers_clear(s32);
extern void view_layout_apply(s32);
extern void game_mode_cooldown_tick(void);
extern void screen_copy_regions_process_mp(void);
extern void draw_environment_emit_mp(void);
extern void texture_paging_begin_mp(s32);
extern void display_list_send(void);
extern void pads_rumble_update_mp(void);
extern void camera_update_all_mp(void);
extern void game_mode_apply_pending_mp(void);
extern void gfx_put_draw_env_mp(void);
extern void packet_wait_flags(s32);
extern void packet_buffers_reset(void);
extern s32 func_L39_00193590(void);
extern void font_textures_invalidate(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s32 screen_is_pending(s32);
extern void front_gui_draw_context(s32);
extern void dma_close_draw_section(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern s32 mp_sce_gs_sync_v(s32);

/* The split-screen main loop, running while the game mode is 0 and there is more than one view:
   each frame renders the views in the order `split_screen_view_order` returns (probably by recorded
   render time), draws the divider bars, and paces the frame against the hardware timer. */
void split_screen_loop_mp(void) {
    s32 view_order[8];
    s32 timer_count;

    /* Both arms set the same layout in this build: gcc cross-jumps them after reload and the
     * compare's two operand loads stay behind as dead instructions, as in retail's prologue. */
    /* BUG: both branches do the same. */
    if (mp_last_local_player_index == 1) {
        D_L39_0024CA20_005771D0 = 0x8000;
        D_L39_0024CA58_005771D0[0] = D_L39_0024C9F4;
        D_L39_0024CA58_005771D0[1] = D_L39_0024C9F4 + 0x80000;
    } else {
        D_L39_0024CA20_005771D0 = 0x8000;
        D_L39_0024CA58_005771D0[0] = D_L39_0024C9F4;
        D_L39_0024CA58_005771D0[1] = D_L39_0024C9F4 + 0x80000;
    }
    split_screen_view_setup_funcs[0] = hero_riding_vehicle_kind_0;
    split_screen_view_setup_funcs[1] = split_screen_setup_view1;
    split_screen_view_setup_funcs[2] = split_screen_setup_view2;
    split_screen_view_setup_funcs[3] = split_screen_setup_view3;
    split_screen_view_after_funcs[0] = 0;
    split_screen_view_after_funcs[1] = 0;
    split_screen_view_after_funcs[2] = 0;
    split_screen_view_after_funcs[3] = 0;
    packet_wait_flags(1);
    packet_buffers_reset();
    split_screen_alternate_mp = 1;
    while (mp_current_mode == 0 && mp_last_local_player_index != 0) {
        frame_clock_mp += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        frame_step_count_mp = 1;
        func_L39_00193590();
        screen_copy_regions_process_mp();
        render_part_mask_mp = 0xBF;
        switch (mp_last_local_player_index) {
        case 1:
            split_screen_view_order(2, &view_order[0]);
            split_screen_view_render_mp(view_order[0], view_order[0] + 1, 1, 0);
            font_textures_invalidate();
            split_screen_view_render_mp(view_order[1], view_order[1] + 1, 0, 1);
            break;
        case 2:
            split_screen_view_order(3, &view_order[4]);
            split_screen_view_render_mp(view_order[4], view_order[4] + 3, 1, 0);
            font_textures_invalidate();
            split_screen_view_render_mp(view_order[5], view_order[5] + 3, 0, 0);
            font_textures_invalidate();
            split_screen_view_render_mp(view_order[6], view_order[6] + 3, 0, 1);
            break;
        case 3:
        default:
            split_screen_view_order(4, &view_order[0]);
            split_screen_view_render_mp(view_order[0], view_order[0] + 6, 1, 0);
            font_textures_invalidate();
            split_screen_view_render_mp(view_order[1], view_order[1] + 6, 0, 0);
            font_textures_invalidate();
            split_screen_view_render_mp(view_order[2], view_order[2] + 6, 0, 0);
            font_textures_invalidate();
            split_screen_view_render_mp(view_order[3], view_order[3] + 6, 0, 1);
            break;
        }
        reticle_markers_clear(0);
        view_layout_apply(0);
        draw_environment_emit_mp();
        packet_set_gs_register(0x47, 0x33001);
        if (mp_last_local_player_index == 1) {
            fx_screen_rect(0, screen_width_l39.h >> 1, 0x155, 0x200, 0x80000000UL);
            fx_screen_rect(screen_width_l39.h >> 1, screen_width_l39.h, 0, 0xAA, 0x80000000UL);
            fx_screen_rect((screen_width_l39.h >> 1) - 1, screen_width_l39.h >> 1, 0, 0x200, 0x80000000UL);
        } else if (mp_last_local_player_index == 2) {
            fx_screen_rect(screen_width_l39.h >> 1, screen_width_l39.h, 0x100, 0x200, 0x80000000UL);
            fx_screen_rect(0, screen_width_l39.h, 0xFF, 0x100, 0x80000000UL);
            fx_screen_rect((screen_width_l39.h >> 1) - 1, screen_width_l39.h >> 1, 0, 0x200, 0x80000000UL);
        } else {
            fx_screen_rect(0, screen_width_l39.h, 0xFF, 0x100, 0x80000000UL);
            fx_screen_rect((screen_width_l39.h >> 1) - 1, screen_width_l39.h >> 1, 0, 0x200, 0x80000000UL);
        }
        texture_paging_begin_mp(0);
        if (screen_is_pending(3) == 0) {
            packet_set_gs_register(0x47, 0x33001);
            font_textures_invalidate();
            front_gui_draw_context(4);
        }
        dma_close_draw_section();
        packet_wait_flags(1);
        display_list_send();
        packet_buffer_swap();
        game_mode_cooldown_tick();
        pads_rumble_update_mp();
        if (*mp_local_player_count >= 3) {
            split_screen_alternate_mp ^= 1;
        }
        reticle_markers_clear(0);
        {
            s32 limit = 0x2580;
            s32 c = video_pal_flag_mp[0];
            timer_count = *(volatile s32 *)0x10000800;
            if (c != 0) {
                limit = 0x2D00;
            }
            if (timer_count < limit) {
                mp_sce_gs_sync_v(0);
            }
        }
        pads_rumble_update_mp();
        if (*mp_local_player_count >= 3) {
            split_screen_alternate_mp ^= 1;
        }
        if (*mp_local_player_count >= 2) {
            camera_update_all_mp();
        }
        {
            s32 limit = 0x4B00;
            s32 c = video_pal_flag_mp[0];
            timer_count = *(volatile s32 *)0x10000800;
            if (c != 0) {
                limit = 0x5A00;
            }
            if (limit < timer_count) {
                frame_step_count_mp = 2;
                reticle_markers_clear(0);
                pads_rumble_update_mp();
                if (*mp_local_player_count >= 3) {
                    split_screen_alternate_mp ^= 1;
                }
                if (*mp_local_player_count >= 2) {
                    camera_update_all_mp();
                }
            }
        }
        mp_menu_frame_count_l39 += 1;
        game_mode_apply_pending_mp();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        gfx_put_draw_env_mp();
        packet_wait_flags(1);
        mp_sce_gs_sync_v(0);
        mp_menu_frame_count += 1;
        display_list_send();
        packet_buffer_swap();
    }
}
/* localdecomp:end func_L39_005771D0 */
