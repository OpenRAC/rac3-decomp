#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00609700 */
__asm__(".extern D_L39_0024BAC8, 16");
__asm__(".extern D_L39_0024BAC8_b, 4");
__asm__(".extern D_L39_0024BC40, 16");
__asm__(".extern D_L39_00244000, 16");
__asm__(".extern D_L39_00240408_00609700, 16");
extern s32 mp_menu_frame_count_us;
extern s32 D_L39_0024BAC8_b;
extern s32 requested_level_mp_us;
extern s32 pending_cutscene_id_mp_us;
extern s32 D_L39_00240408_00609700;
extern u8 D_001DA120_sda_00609700;
extern u8 D_001DA121_sda_00609700;
extern u8 D_001DA144_sda_00609700;
extern f32 D_001DA140_sda_00609700;
extern s32 level_occlusion_mode_mp_us;

extern s32 func_00195AE8(void);
extern void level_transition_shutdown_mp_us(void);
extern void level_transition_begin_mp_us(void);
extern void reset_draw_queues_us(void);
extern void pads_update_all(void);
extern s32 transition_update_mp(s32);
extern void occlusion_update_us(void);
extern void transition_draw_frame_mp(void);
extern void memcard_l39_update_us(void);
extern void save_l39_screen_update_us(void);
extern void packet_wait_flags_us(s32);
extern s32 mp_sce_gs_sync_v_us(s32);
extern s32 service_level_archive_load(void);
extern void display_list_send(void);
extern void packet_buffer_swap_us(void);
extern void gfx_queue_second_draw_env_us(void);
extern void transition_fixed_packets_append_us(void);
extern void gfx_queue_display_copy_us(s32);
extern void gfx_put_draw_env_mp(void);
extern void queue_clear_packet_us(s32);
extern void fade_to_black_mp_us(s32);
extern void level_transition_end_mp(void);

/* Runs a level loop: each pass draws with PutDrawBufferSmall and `gfx_put_draw_env_mp` (probably
 * PutDrawBufferLarge) and updates the game until `transition_update_mp` says done, or returns 1 at once
 * when `requested_level_mp_us` is negative. */
s32 level_transition_run_mp_us(void) {
    s32 done;

    func_00195AE8();
    if (requested_level_mp_us < 0) {
        level_transition_shutdown_mp_us();
        return 1;
    }
    done = 0;
    func_00195AE8();
    level_transition_begin_mp_us();
    func_00195AE8();
    D_001DA120_sda_00609700 = 0;
    D_001DA121_sda_00609700 = 0;
    while (1) {
        display_list_send();
        packet_buffer_swap_us();
        gfx_queue_second_draw_env_us();
        if (D_001DA144_sda_00609700 != 0) {
            transition_fixed_packets_append_us();
        } else {
            gfx_queue_display_copy_us(1);
        }
        gfx_put_draw_env_mp();
        queue_clear_packet_us(0);
        if (done != 0) {
            break;
        }
        reset_draw_queues_us();
        pads_update_all();
        func_00195AE8();
        done = transition_update_mp(D_001DA120_sda_00609700);
        level_occlusion_mode_mp_us = 0;
        occlusion_update_us();
        transition_draw_frame_mp();
        memcard_l39_update_us();
        save_l39_screen_update_us();
        packet_wait_flags_us(1);
        mp_sce_gs_sync_v_us(0);
        D_L39_0024BAC8_b = mp_menu_frame_count_us + 1;
        if (pending_cutscene_id_mp_us == 0) {
            D_001DA121_sda_00609700 = service_level_archive_load() != 0;
        }
        D_001DA120_sda_00609700 = D_L39_00240408_00609700 >= 2;
    }
    packet_wait_flags_us(1);
    mp_sce_gs_sync_v_us(0);
    if (D_001DA140_sda_00609700 > 0.0f) {
        fade_to_black_mp_us(2);
    }
    level_transition_end_mp();
    return 1;
}
/* localdecomp:end func_L39_00609700 */
