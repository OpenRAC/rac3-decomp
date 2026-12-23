#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_player_hud_start.h"

/* localdecomp:start func_L39_005D9908 */
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_001D7F50_sda, 8");
__asm__(".extern D_001D7F80_sda, 1");
__asm__(".extern D_001D7FA8_sda, 4");
__asm__(".extern D_001D7FD0_sda, 4");
__asm__(".extern D_001D7FE8_sda, 4");
__asm__(".extern D_001DA5F0_sda, 4");
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_005D9908;
typedef struct { u8 pad[0x4A]; s16 f4A; } W_005D9908;
typedef struct { s32 a[6]; } MpHudAmmoString;

extern MpHudAmmoString mp_hud_ammo_strings[];
extern S_005D9908 mp_gui_manager;
extern s32 *mp_local_player_count;
typedef struct { u8 a, b, c; } T_005D9908;
extern T_005D9908 D_L39_00243691;
extern u8 mp_transition_assets_ready[8];
extern u8 mp_hud_morph_meter_active;
extern f32 D_001D7FA8_sda;
extern f32 D_001D7FD0_sda;
extern f32 D_001D7FE8_sda;
extern s32 mp_sprite_type_id;

extern s32 gui_context_index(void);
extern void func_L01_004D2110_005D9908(s32);
extern void fill_words(void *, s32, s32);
extern void gui_container_create(s32);
extern void gui_create_model(s32);
extern void gui_create_text(s32);
extern void gui_create_sprite(s32);
extern s32 func_00392A18(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern void gui_element_set_colour(s32, s32);
extern void gui_model_set_frame(s32, f32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern void gui_l01_container_create(s32);
extern s32 gui_slot_assign(s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_screen_set_state(s32, s32);
extern void mp_hud_weapon_layout_two(void);
extern void mp_hud_weapon_layout(void);
extern void mp_hud_text_line_set(s32, s32, s32, s32);

/* Opens the per-player in-game HUD screen for the current player: creates and colors its
   elements, including a row of 17 icon slots, applies the one-view or two-view layout and clears
   its three text lines. */
void mp_player_hud_start(s32 screen) {
    s32 player;
    s32 i;
    f32 a, b, c, d, e;
    S_005D9908 *q;
    s32 *base;
    void *p;
    void *w;

    player = gui_context_index();
    mp_transition_assets_ready[player] = 1;
    func_L01_004D2110_005D9908(1);
    fill_words(&mp_hud_ammo_strings[player], 0, 0x18);
    gui_container_create(0x20000);
    gui_container_create(0x20001);
    gui_container_create(0x20002);
    gui_create_model(0x20003);
    mp_gui_element_call_s32x2(0x20003, func_00392A18(), 0x20);
    gui_element_set_colour(0x20003, 0x331465B7);
    gui_model_set_frame(0x20003, D_001D7FA8_sda);
    gui_create_model(0x20004);
    mp_gui_element_call_s32x2(0x20004, func_00392A18(), 0x1F);
    gui_element_set_colour(0x20004, 0x332299DE);
    gui_model_set_frame(0x20004, D_001D7FA8_sda);
    gui_container_add_two(0x20002, 0x20003, 0x20004);

    gui_create_sprite(0x20006);
    gui_element_set_colour(0x20006, 0x706EC8FF);
    q = &mp_gui_manager;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init(); }
    p = (void *)gui_page_find_element(gui_manager_current_page(base), 0x20006);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, mp_sprite_type_id) != 0) ? p : 0;
    ((W_005D9908 *)w)->f4A = 0;
    gui_create_sprite(0x20007);
    gui_element_set_colour(0x20007, 0x506EC8FF);
    q = &mp_gui_manager;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init(); }
    p = (void *)gui_page_find_element(gui_manager_current_page(base), 0x20007);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, mp_sprite_type_id) != 0) ? p : 0;
    ((W_005D9908 *)w)->f4A = 0;
    gui_create_sprite(0x20008);
    gui_element_set_colour(0x20008, 0x306EC8FF);
    q = &mp_gui_manager;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init(); }
    p = (void *)gui_page_find_element(gui_manager_current_page(base), 0x20008);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, mp_sprite_type_id) != 0) ? p : 0;
    ((W_005D9908 *)w)->f4A = 0;

    a = 0.88f;
    gui_create_text(0x20005);
    b = 0.1f;
    gui_element_set_colour(0x20005, 0x7075D5FF);
    c = -1.2f;
    gui_l01_element_set_alignment(0x20005, 2, 1);
    d = 1.2f;
    gui_element_set_text(0x20005, (s32)&mp_hud_ammo_strings[player]);
    e = 1.2307693f;
    gui_element_set_flags(0x20005, 0x40, 1);
    gui_create_text(0x2000A);
    gui_element_set_colour(0x2000A, 0x8066CCFF);
    gui_element_set_text(0x2000A, 0);
    gui_element_set_flags(0x2000A, 0x40, 1);
    gui_container_add_five(0x20002, 0x20006, 0x20007, 0x20008, 0x20005, 0x2000A);
    gui_create_model(0x20009);
    gui_element_set_colour(0x20009, 0x706EC8FF);
    mp_gui_element_call_s32x2(0x20009, func_00392A18(), 0x6F);
    gui_create_sprite(0x2000B);
    gui_element_set_colour(0x2000B, 0x332299DE);
    gui_l01_element_set_alignment(0x2000B, 1, 3);
    gui_element_set_visible(0x2000B, 0);
    gui_container_add_two(0x20002, 0x20009, 0x2000B);
    gui_create_model(0x20011);
    mp_gui_element_call_s32x2(0x20011, func_00392A18(), 0x4F);
    gui_element_set_colour(0x20011, 0x331465B7);
    gui_create_model(0x20010);
    mp_gui_element_call_s32x2(0x20010, func_00392A18(), 0x4E);
    gui_element_set_colour(0x20010, 0x332299DE);
    gui_sprite_create(0x20012, 0x332299DE, 0.074f, 0.224f, 0.05f, 0.005f, 0);
    gui_container_add_three(0x20002, 0x20011, 0x20010, 0x20012);
    gui_container_add(0x20001, 0x20002);
    gui_container_create(0x20013);
    gui_create_model(0x20014);
    gui_element_set_flags(0x20014, 1, 0);
    mp_gui_element_call_s32x2(0x20014, func_00392A18(), 0x2F);
    gui_element_set_colour(0x20014, 0x332299DE);
    gui_element_set_position(0x20014, b, D_001D7FD0_sda + a);
    gui_element_set_size(0x20014, c, d);
    gui_create_model(0x20015);
    gui_element_set_flags(0x20015, 1, 0);
    mp_gui_element_call_s32x2(0x20015, func_00392A18(), 0x30);
    gui_element_set_colour(0x20015, 0x331465B7);
    gui_element_set_position(0x20015, b, D_001D7FD0_sda + a);
    gui_element_set_size(0x20015, c, d);
    gui_container_add_two(0x20013, 0x20015, 0x20014);
    gui_sprite_create(0x20016, 0x706EC8FF, b, D_001D7FD0_sda + 0.876f, b, 0.12f, 0);
    gui_element_set_flags(0x20016, 1, 0);
    gui_sprite_create(0x20017, 0x8000FF00, b, D_001D7FD0_sda + 0.866f, 0.03f, 0.03f, 0);
    gui_element_set_flags(0x20017, 1, 0);
    gui_element_set_sprite(0x20017, 0xED35);
    gui_sprite_create(0x20018, 0x8000FF00, 0.075f, D_001D7FD0_sda + 0.085f, 0.025f, 0.025f, 0);
    gui_element_set_flags(0x20018, 1, 0);
    gui_element_set_sprite(0x20018, 0xED35);
    gui_container_add_three(0x20013, 0x20016, 0x20017, 0x20018);
    gui_container_add(0x20001, 0x20013);
    gui_container_add(0x20000, 0x20001);
    gui_l01_container_create(0x2000C);
    gui_create_model(0x2000E);
    mp_gui_element_call_s32x2(0x2000E, func_00392A18(), 0x10);
    gui_element_set_colour(0x2000E, 0x331465B7);
    gui_create_model(0x2000D);
    mp_gui_element_call_s32x2(0x2000D, func_00392A18(), 0x11);
    gui_element_set_colour(0x2000D, 0x332299DE);
    gui_create_sprite(0x2000F);
    gui_element_set_colour(0x2000F, 0x8066CCFF);
    gui_l01_element_set_alignment(0x2000F, 3, 2);
    gui_element_set_size(0x2000F, 0.0f, 0.0f);
    gui_container_add_three(0x2000C, 0x2000E, 0x2000D, 0x2000F);
    gui_element_set_visible(0x2000C, 0);
    gui_container_add(0x20000, 0x2000C);
    gui_l01_container_create(0x20019);
    gui_l01_container_create(0x2001A);
    if (*mp_local_player_count == 2) {
        e = 1.3461539f;
    }
    for (i = 0; i < 17; i++) {
        f32 g = D_001D7FE8_sda;
        gui_sprite_create(0x2001B + i, 0x706EC8FF, 0.5f - (4.0f - (f32)i * 0.5f) * g, 0.5f, g, g * e, 0);
        gui_container_add(0x20019 + (i & 1), 0x2001B + i);
    }
    gui_element_set_visible(0x20019, 0);
    gui_element_set_visible(0x2001A, 0);
    gui_container_add_two(0x20000, 0x20019, 0x2001A);
    gui_slot_assign(6, 0x20000);
    if (*mp_local_player_count == 2) {
        mp_hud_weapon_layout_two();
    } else {
        mp_hud_weapon_layout();
    }
    mp_hud_morph_meter_active = 0;
    D_L39_00243691.a = 0;
    D_L39_00243691.b = 0;
    D_L39_00243691.c = 0;
    mp_hud_text_line_set(0, 0, 0, -1);
    mp_hud_text_line_set(0, 0, 1, -1);
    mp_hud_text_line_set(0, 0, 2, -1);
    gui_screen_set_state(screen, 1);
    func_L01_004D2110_005D9908(0);
}
/* localdecomp:end func_L39_005D9908 */

/* localdecomp:start func_L39_005DA400 */
extern s32 *mp_local_player_count;
__asm__(".extern D_001D7FD8_sda, 8");
__asm__(".extern D_001D7FC0_sda, 8");
__asm__(".extern D_001D7FB0_sda, 8");
__asm__(".extern D_001D7F98_sda, 8");
__asm__(".extern D_001D7F88_sda, 8");
__asm__(".extern D_001D7F48_sda, 8");
__asm__(".extern D_001D7F80_sda, 8");
__asm__(".extern D_001D7F38_sda, 8");
extern s32 D_001D7FD8_sda[2];
extern s32 mp_hud_morph_victim_timer[2];
extern f32 mp_hud_morph_victim_fraction[2];
extern s32 mp_hud_morph_meter_value[2];
extern f32 mp_hud_morph_meter_fraction[2];
extern u8 mp_weapon_hud_expired[8];
extern s32 mp_weapon_hud_timer[2];
extern s32 gui_context_index(void);
extern s32 timer_tick(void *);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_colour(s32, s32);

/* Per-frame update of the player HUD: counts down the icon row, the timed bar and the timed
   message for the current player, hiding each when its time is up. */
void mp_player_hud_update(void) {
    s32 player;
    s32 player_count;
    f32 bar_width;

    player = gui_context_index();
    timer_tick(&D_001D7FD8_sda[player]);
    if (D_001D7FD8_sda[player] == 0) {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x20019, 0);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x2001A, 0);
    }
    if (mp_hud_morph_victim_timer[player] != 0) {
        timer_tick(&mp_hud_morph_victim_timer[player]);
        player_count = *mp_local_player_count;
        if (player_count != 1) {
            bar_width = 0.332f;
            if (player_count == 2) {
                bar_width = 0.45f;
            }
        } else {
            bar_width = 0.234f;
        }
        gui_element_set_size(0x2000F, 0.024f, bar_width * mp_hud_morph_victim_fraction[player]);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x2000C, 1);
    } else {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x2000C, 0);
    }
    if (mp_weapon_hud_timer[player] != 0) {
        if ((&mp_hud_morph_meter_active)[gui_context_index()] != 0) {
            ((s32 (*)(s32, s32, s32))gui_element_set_flags)(0x2000B, 1, 1);
            ((s32 (*)(s32, s32, s32))gui_element_set_flags)(0x20005, 1, 0);
            ((s32 (*)(s32, s32))gui_element_set_colour)(0x2000B, mp_hud_morph_meter_value[player]);
            gui_element_set_size(0x2000B, mp_hud_morph_meter_fraction[player] * 0.19f, 0.04f);
        } else {
            ((s32 (*)(s32, s32, s32))gui_element_set_flags)(0x2000B, 1, 0);
            ((s32 (*)(s32, s32, s32))gui_element_set_flags)(0x20005, 1, 1);
        }
        mp_weapon_hud_timer[player]--;
    } else {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x20001, 0);
        mp_weapon_hud_expired[player] = 1;
    }
}
/* localdecomp:end func_L39_005DA400 */
