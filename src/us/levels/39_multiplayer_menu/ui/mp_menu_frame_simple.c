#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

void mp_card_poll_us(void);
void sound_update_mp_us(void);
void func_L39_00679F08_0067A1F8(void);

/* localdecomp:start func_L39_0067A1F8 */
__asm__(".extern D_L39_00246940, 4");
extern s32 mp_menu_frame_simple_depth_us;
extern s32 mp_menu_frame_count_l39_us;
extern f32 frame_time_fraction_mp_us;
__asm__(".extern D_L39_0024BC48, 16");
extern s32 mp_menu_frame_count_us;
extern u8 D_L39_00242B2E;
__asm__(".extern D_L39_00242B2E, 16");
extern unsigned long frame_clock_mp_us;
__asm__(".extern D_L39_00240380, 16");
extern s32 mp_player_settings_us[];
void memcard_l39_update_us(void);
void packet_wait_flags_us(s32);
s32 mp_sce_gs_sync_v_us(s32);
void set_display_registers_us(void);
void screen_copy_regions_process_mp(void);
void display_list_send(void);
void packet_buffer_swap_us(void);
void gfx_queue_second_draw_env_us(void);
void gfx_queue_display_copy_us(s32);
void gfx_put_draw_env_mp(void);
void pads_update_all(void);

/* As `mp_menu_frame`, for the screens that run while the network code waits. */
void mp_menu_frame_simple_us(void) {
    mp_menu_frame_simple_depth_us++;
    func_L39_00679F08_0067A1F8();
    mp_menu_frame_count_l39_us++;
    memcard_l39_update_us();
    packet_wait_flags_us(1);
    frame_time_fraction_mp_us = (f32)*(volatile u32 *)0x10000800 / (mp_player_settings_us[0] != 0 ? 11520.0f : 9600.0f); /* T0_COUNT */
    mp_sce_gs_sync_v_us(0);
    D_L39_00242B2E = 0;
    mp_menu_frame_count_us++;
    set_display_registers_us();
    frame_clock_mp_us += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    screen_copy_regions_process_mp();
    display_list_send();
    packet_buffer_swap_us();
    gfx_queue_second_draw_env_us();
    gfx_queue_display_copy_us(1);
    gfx_put_draw_env_mp();
    pads_update_all();
    mp_card_poll_us();
    ((s32 (*)(void))sound_update_mp_us)();
    mp_menu_frame_simple_depth_us--;
}
/* localdecomp:end func_L39_0067A1F8 */
