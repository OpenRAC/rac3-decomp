#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_frame.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067C948.c, which this file was cut from */
void mp_card_poll(void);
void sound_update_mp(void);
void mp_menu_draw_step(void);


/* localdecomp:start func_L39_0067CAC0 */
/*
 * mp_menu_frame: Runs one frame of the multiplayer menu with its time-out check. It raises the
 * nesting counter `mp_menu_frame_depth`, runs the draw step (`mp_menu_draw_step`), the per-frame
 * housekeeping (counters `mp_menu_frame_count_l39` and `mp_menu_frame_count`, `memcard_l39_update`, `packet_wait_flags`,
 * `mp_sce_gs_sync_v`, `set_display_registers`, `screen_copy_regions_process_mp`, `display_list_send`, `packet_buffer_swap`,
 * `gfx_queue_second_draw_env`, `gfx_queue_display_copy`, `gfx_put_draw_env_mp`, `pads_update_all`), and stores timer 0's
 * count (T0_COUNT, 0x10000800) divided by 11520 or 9600 (depending on `video_pal_flag_mp`[0], the 50
 * or 60 Hz state) in `frame_time_fraction_mp` before clearing the timer and adding it to `frame_clock_mp`.
 * Then it runs the update steps (`net_update`, `mp_card_poll`, sound_update_mp). If a menu
 * object is active (`mp_lobby_context`) it measures how long it has waited (func_00130760 minus the
 * object's +8) and calls `mp_menu_busy_icon_show` once `mp_menu_wait_timeout` is exceeded and `mp_menu_timeout_enabled`
 * is set, else `mp_menu_busy_icon_spin`.
 */
__asm__(".extern D_L39_002467DC, 4");
extern s32 mp_menu_frame_depth;
extern s32 mp_menu_frame_count_l39;
extern f32 frame_time_fraction_mp_0067CAC0;
__asm__(".extern D_L39_0024BB48_0067CAC0, 16");
extern s32 mp_menu_frame_count;
extern u8 D_L39_002429AE_0067CAC0;
__asm__(".extern D_L39_002429AE_0067CAC0, 16");
extern unsigned long frame_clock_mp_0067CAC0;
__asm__(".extern D_L39_00240200_0067CAC0, 16");
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
extern s32 video_pal_flag_mp[];
__asm__(".extern D_L39_0024680C, 4");
extern s32 mp_menu_wait_timeout;
extern u8 mp_menu_timeout_enabled;
typedef struct { u8 b0; u8 timing; u8 pad[6]; s32 start_time; } MenuWaitTimer;
void mp_menu_draw_step(void);
void memcard_l39_update(void);
void packet_wait_flags(s32);
s32 mp_sce_gs_sync_v(s32);
void set_display_registers(void);
void screen_copy_regions_process_mp(void);
void display_list_send(void);
void packet_buffer_swap(void);
void gfx_queue_second_draw_env(void);
void gfx_queue_display_copy(s32);
void gfx_put_draw_env_mp(void);
void pads_update_all(void);
void func_L39_001959F8(void);
void mp_card_poll(void);
void sound_update_mp(void);
void mp_lobby_update(void *);
extern long timer_ticks(void);
extern long func_00130760(long, long);
void mp_menu_busy_icon_show(void);
void mp_menu_busy_icon_spin(void);

void mp_menu_frame(void) {
    mp_menu_frame_depth++;
    mp_menu_draw_step();
    mp_menu_frame_count_l39++;
    memcard_l39_update();
    packet_wait_flags(1);
    frame_time_fraction_mp_0067CAC0 = (f32)*(volatile u32 *)0x10000800 / (video_pal_flag_mp[0] != 0 ? 11520.0f : 9600.0f); /* T0_COUNT */
    mp_sce_gs_sync_v(0);
    D_L39_002429AE_0067CAC0 = 0;
    mp_menu_frame_count++;
    set_display_registers();
    frame_clock_mp_0067CAC0 += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    screen_copy_regions_process_mp();
    display_list_send();
    packet_buffer_swap();
    gfx_queue_second_draw_env();
    gfx_queue_display_copy(1);
    gfx_put_draw_env_mp();
    pads_update_all();
    func_L39_001959F8();
    mp_card_poll();
    sound_update_mp();
    if (mp_lobby_context != 0) {
        MenuWaitTimer *menu_state;
        s32 waited;
        mp_lobby_update(mp_lobby_context);
        menu_state = mp_lobby_context;
        waited = 0;
        if (menu_state->timing != 0) {
            waited = (s32)func_00130760(timer_ticks(), 0x24000) - menu_state->start_time;
        }
        if (mp_menu_wait_timeout < waited && mp_menu_timeout_enabled != 0) {
            mp_menu_busy_icon_show();
        } else {
            mp_menu_busy_icon_spin();
        }
    }
    mp_menu_frame_depth--;
}
/* localdecomp:end func_L39_0067CAC0 */

/* localdecomp:start func_L39_0067CCB0 */
/*
 * mp_menu_frame_simple: The same frame as mp_menu_frame (`mp_menu_frame`) without the time-
 * out check and with its own nesting counter `mp_menu_frame_simple_depth`: draw step, frame bookkeeping,
 * timer 0's count as the frame time, then `mp_card_poll` and sound_update_mp.
 */
__asm__(".extern D_L39_002467E0, 4");
extern s32 mp_menu_frame_simple_depth;
extern s32 mp_menu_frame_count_l39;
extern f32 frame_time_fraction_mp;
__asm__(".extern D_L39_0024BB48, 16");
extern s32 mp_menu_frame_count;
extern u8 D_L39_002429AE;
__asm__(".extern D_L39_002429AE, 16");
extern unsigned long frame_clock_mp;
__asm__(".extern D_L39_00240200, 16");
extern s32 mp_player_settings[];
void memcard_l39_update(void);
void packet_wait_flags(s32);
s32 mp_sce_gs_sync_v(s32);
void set_display_registers(void);
void screen_copy_regions_process_mp(void);
void display_list_send(void);
void packet_buffer_swap(void);
void gfx_queue_second_draw_env(void);
void gfx_queue_display_copy(s32);
void gfx_put_draw_env_mp(void);
void pads_update_all(void);

void mp_menu_frame_simple(void) {
    mp_menu_frame_simple_depth++;
    mp_menu_draw_step();
    mp_menu_frame_count_l39++;
    memcard_l39_update();
    packet_wait_flags(1);
    frame_time_fraction_mp = (f32)*(volatile u32 *)0x10000800 / (mp_player_settings[0] != 0 ? 11520.0f : 9600.0f); /* T0_COUNT */
    mp_sce_gs_sync_v(0);
    D_L39_002429AE = 0;
    mp_menu_frame_count++;
    set_display_registers();
    frame_clock_mp += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    screen_copy_regions_process_mp();
    display_list_send();
    packet_buffer_swap();
    gfx_queue_second_draw_env();
    gfx_queue_display_copy(1);
    gfx_put_draw_env_mp();
    pads_update_all();
    mp_card_poll();
    ((s32 (*)(void))sound_update_mp)();
    mp_menu_frame_simple_depth--;
}
/* localdecomp:end func_L39_0067CCB0 */
