#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0067CCB0 (src/levels/39_multiplayer_menu/L39_0067CCB0.c) */
void mp_card_poll(void);
void func_L39_005EF018(void);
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
void memcard_l39_update(void);
void func_003A3DA0(s32);
s32 func_00139E08(s32);
void func_00383A90(void);
void screen_copy_regions_process_mp(void);
void display_list_send(void);
void func_003A3C00(void);
void func_0038DB98(void);
void func_0038DF10(s32);
void gfx_put_draw_env_mp(void);
void pads_update_all(void);

void mp_menu_frame_simple(void) {
    mp_menu_frame_simple_depth_us++;
    func_L39_00679F08_0067A1F8();
    mp_menu_frame_count_l39_us++;
    memcard_l39_update();
    func_003A3DA0(1);
    frame_time_fraction_mp_us = (f32)*(volatile u32 *)0x10000800 / (mp_player_settings_us[0] != 0 ? 11520.0f : 9600.0f); /* T0_COUNT */
    func_00139E08(0);
    D_L39_00242B2E = 0;
    mp_menu_frame_count_us++;
    func_00383A90();
    frame_clock_mp_us += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    screen_copy_regions_process_mp();
    display_list_send();
    func_003A3C00();
    func_0038DB98();
    func_0038DF10(1);
    gfx_put_draw_env_mp();
    pads_update_all();
    mp_card_poll();
    ((s32 (*)(void))func_L39_005EF018)();
    mp_menu_frame_simple_depth_us--;
}
/* localdecomp:end func_L39_0067A1F8 */
