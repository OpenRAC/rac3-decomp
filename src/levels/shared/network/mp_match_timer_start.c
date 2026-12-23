#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_match_timer_start.h"

/* declared by functions of L39_005E20A8.c, which this file was cut from */
extern s32 *mp_local_player_count;

/* localdecomp:start func_L39_005E2140 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } MpTimerGuiManager;
typedef struct { u8 pad0[8]; void **f8; u8 padC[0x14]; f32 f20; f32 f24; } MpTimerGuiElement;
extern u8 mp_match_timer_open;
extern s32 D_001DA620_sda;
extern s32 *mp_local_player_count;
extern u8 mp_match_timer_no_pad[];
extern MpTimerGuiManager mp_gui_manager;
extern void func_L01_004D2110_005E2140(s32);
extern void gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern void gui_create_text(s32);
extern s32 func_00392A18(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_model_set_frame(s32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_text(s32, void *);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void gui_screen_set_state(s32, s32);

/* Start callback of the match timer HUD: creates its frame, bars, clock sprite and time text,
   laid out differently for two players. */
void mp_match_timer_start(s32 screen) {
    MpTimerGuiElement *element;
    void *manager;

    func_L01_004D2110_005E2140(1);
    mp_match_timer_open = 1;
    gui_container_create(0x40000);
    gui_create_model(0x40001);
    gui_create_model(0x40002);
    gui_create_model(0x40003);
    gui_create_model(0x40004);
    gui_create_sprite(0x40009);
    gui_create_sprite(0x40005);
    gui_create_sprite(0x40006);
    gui_create_sprite(0x40007);
    gui_create_sprite(0x40008);
    gui_create_sprite(0x4000A);
    gui_create_text(0x4000B);
    mp_gui_element_call_s32x2(0x40003, func_00392A18(), 0xC);
    mp_gui_element_call_s32x2(0x40004, func_00392A18(), 0xC);
    mp_gui_element_call_s32x2(0x40001, func_00392A18(), 0x6A);
    mp_gui_element_call_s32x2(0x40002, func_00392A18(), 0x6B);
    gui_element_set_position(0x40003, 0.26f, 0.841f);
    gui_element_set_position(0x40004, 0.042f, 0.841f);
    gui_element_set_position(0x40009, 0.153f, 0.874f);
    gui_element_set_position(0x40005, 0.153f, 0.826f);
    gui_element_set_position(0x40006, 0.153f, 0.84f);
    gui_element_set_position(0x40007, 0.153f, 0.908f);
    gui_element_set_position(0x40008, 0.153f, 0.9236f);
    gui_element_set_size(0x40005, 0.142f, 0.004f);
    gui_element_set_size(0x40006, 0.142f, 0.004f);
    gui_element_set_size(0x40007, 0.142f, 0.004f);
    gui_element_set_size(0x40008, 0.142f, 0.004f);
    gui_element_set_size(0x40003, 1.0f, 1.0f);
    gui_element_set_size(0x40004, -1.0f, 1.0f);
    gui_element_set_size(0x40009, 0.22f, 0.062f);
    gui_model_set_frame(0x40003, 0.03f);
    gui_model_set_frame(0x40004, 0.03f);
    gui_element_set_position(0x40001, 0.76f, 0.928f);
    gui_element_set_position(0x40002, 0.76f, 0.928f);
    gui_element_set_colour(0x40005, 0x332299DE);
    gui_element_set_colour(0x40006, 0x332299DE);
    gui_element_set_colour(0x40007, 0x332299DE);
    gui_element_set_colour(0x40008, 0x332299DE);
    gui_element_set_colour(0x40003, 0x332299DE);
    gui_element_set_colour(0x40004, 0x332299DE);
    gui_element_set_colour(0x40001, 0x332299DE);
    gui_element_set_colour(0x40002, 0x331465B7);
    gui_element_set_colour(0x40009, 0x331465B7);
    gui_element_set_size(0x40001, 1.15f, 1.15f);
    gui_element_set_size(0x40002, 1.15f, 1.15f);
    gui_model_set_frame(0x40001, 0.155f);
    gui_model_set_frame(0x40002, 0.155f);
    gui_element_set_colour(0x4000A, 0x706EC8FF);
    gui_element_set_sprite(0x4000A, 0xEC5A);
    if (*mp_local_player_count == 2) {
        gui_element_set_position(0x4000A, 0.08f, 0.874f);
        gui_element_set_size(0x4000A, 0.04f, 0.04f);
        gui_element_set_position(0x4000B, 0.248f, 0.874f);
        gui_element_set_size(0x4000B, 1.0f, 1.0f);
    } else {
        gui_element_set_position(0x4000A, 0.58f, 0.93f);
        gui_element_set_size(0x4000A, 0.04f, 0.04f);
        gui_element_set_position(0x4000B, 0.76f, 0.93f);
        gui_element_set_size(0x4000B, 1.0f, 1.0f);
    }
    gui_element_set_colour(0x4000B, 0x8066CCFF);
    gui_element_set_text(0x4000B, mp_match_timer_no_pad);
    gui_l01_element_set_alignment(0x4000B, 2, 3);
    if (mp_gui_manager.f4 != 0) {
        manager = &mp_gui_manager;
    } else {
        manager = gui_manager_init(&mp_gui_manager);
    }
    element = (MpTimerGuiElement *)gui_page_find_element(gui_manager_current_page(manager), 0x4000B);
    if ((element == 0) || (((s32 (*)(void *, s32))element->f8[4])(element, D_001DA620_sda) == 0)) {
        element = 0;
    }
    gui_element_set_flags_front(element, 0x40, 1);
    element->f20 = 0.005f;
    element->f24 = 0.005f;
    gui_container_add(0x40000, 0x40009);
    gui_container_add(0x40000, 0x40003);
    gui_container_add(0x40000, 0x40004);
    gui_container_add(0x40000, 0x40005);
    gui_container_add(0x40000, 0x40006);
    gui_container_add(0x40000, 0x40007);
    gui_container_add(0x40000, 0x40008);
    gui_container_add(0x40000, 0x40002);
    gui_container_add(0x40000, 0x40001);
    gui_container_add(0x40000, 0x4000A);
    gui_container_add(0x40000, 0x4000B);
    gui_slot_assign(0x16, 0x40000);
    gui_screen_set_state(screen, 1);
    func_L01_004D2110_005E2140(0);
}
/* localdecomp:end func_L39_005E2140 */

/* localdecomp:start func_L39_005E2890 */
__asm__(".extern D_001D82B0_sda, 4");
__asm__(".extern D_001D82B4_sda, 1");
extern s32 mp_match_timer_frames;
extern u8 mp_match_timer_expired;
extern s32 *mp_local_player_count;
extern s32 net_time[];
extern s32 mp_score_table[];
extern u8 mp_match_timer_no_pad[];
extern u8 mp_match_timer_format[];
extern u8 mp_match_timer_zero_pad[];
extern u8 mp_match_timer_text[] __attribute__((section(".sdata")));
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 hud_gauges_screen(s32);
extern s32 gui_screen_get_state_mp(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void gui_element_set_text(s32, void *);

/* Update callback of the match timer HUD: shows the parts that suit the player count while
   frames remain, and writes the time left in the match as minutes and seconds. */
void mp_match_timer_update(void) {
    s32 time_left;
    s32 minutes;
    s32 seconds;

    if (mp_match_timer_frames != 0) {
        if (*mp_local_player_count == 2) {
            gui_element_set_flags(0x40002, 1, 0);
            gui_element_set_flags(0x40001, 1, 0);
            gui_element_set_flags(0x40005, 1, 1);
            gui_element_set_flags(0x40006, 1, 1);
            gui_element_set_flags(0x40007, 1, 1);
            gui_element_set_flags(0x40008, 1, 1);
            gui_element_set_flags(0x40009, 1, 1);
            gui_element_set_flags(0x40003, 1, 1);
            gui_element_set_flags(0x40004, 1, 1);
        } else {
            gui_element_set_flags(0x40002, 1, 1);
            gui_element_set_flags(0x40001, 1, 1);
            gui_element_set_flags(0x40005, 1, 0);
            gui_element_set_flags(0x40006, 1, 0);
            gui_element_set_flags(0x40007, 1, 0);
            gui_element_set_flags(0x40008, 1, 0);
            gui_element_set_flags(0x40009, 1, 0);
            gui_element_set_flags(0x40003, 1, 0);
            gui_element_set_flags(0x40004, 1, 0);
        }
        mp_match_timer_frames--;
    } else {
        gui_element_set_flags(0x40000, 1, 0);
        mp_match_timer_expired = 1;
    }
    if (mp_match_timer_expired == 0) {
        if (gui_screen_get_state_mp(hud_gauges_screen(0)) == 1) {
            /* Milliseconds: the time limit less the time elapsed since the start. */
            time_left = mp_score_table[0] - (net_time[0] - mp_score_table[1]);
            if (time_left < 0) {
                time_left = 0;
            }
            minutes = time_left / 60000;
            seconds = (time_left % 60000) / 1000;
            mp_sprintf(mp_match_timer_text, mp_match_timer_format, (minutes < 10) ? mp_match_timer_zero_pad : mp_match_timer_no_pad, minutes, (seconds < 10) ? mp_match_timer_zero_pad : mp_match_timer_no_pad, seconds);
            gui_element_set_text(0x4000B, mp_match_timer_text);
        }
    }
}
/* localdecomp:end func_L39_005E2890 */
