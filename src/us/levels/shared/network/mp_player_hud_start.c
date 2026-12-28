#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/ui_types.h"
#include "structs/gui.h"

/* localdecomp:start func_L39_005D7398 */
__asm__(".extern mp_hud_button_text_down, 4");
extern f32 mp_hud_button_text_down;
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_001D7F10_sda, 8");
__asm__(".extern D_001D7F40_sda, 1");
__asm__(".extern D_001D7F68_sda, 4");
__asm__(".extern D_001D7FA0_sda, 4");
__asm__(".extern D_001DA5F0_sda_005D7398, 4");
typedef struct {
    /* 0x00 */ u8 pad[0x4A];
    /* 0x4A */ s16 unk_4A;
} W_005D9908;

extern MpHudAmmoString mp_hud_ammo_strings_us[];
extern CardScreenRecheckGuiManager mp_gui_manager_us;
extern s32 *mp_local_player_count_us;
typedef struct {
    /* 0x00 */ u8 a, b, c;
} T_005D9908;
extern T_005D9908 D_L39_002437D1;
extern u8 D_001D7F10_sda[8];
extern u8 D_001D7F40_sda;
extern f32 D_001D7F68_sda;
extern f32 D_001D7FA0_sda;
extern s32 D_001DA5F0_sda_005D7398;

extern s32 gui_context_index(void);
extern void func_L01_004CE450_005D7398(s32);
extern void fill_words_us(void *, s32, s32);
extern void movie_play_us(s32);
extern void gui_create_model_us(s32);
extern void gui_create_text_us(s32);
extern void gui_create_sprite_us(s32);
extern s32 hud_gui_movie_block_get_us(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern void gui_element_set_colour(s32, s32);
extern void gui_model_set_frame(s32, f32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern s32 gui_container_add_five_us(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern void gui_l01_container_create(s32);
extern s32 gui_slot_assign_us(s32, s32);
extern void *gui_manager_init_us();
extern s32 gui_manager_current_page_us(void *);
extern s32 gui_page_find_element_us();
extern void func_L01_00512C88_005D7398(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_sprite_create_us(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_screen_set_state_us(s32, s32);
extern void mp_hud_weapon_layout_two(void);
extern void mp_hud_weapon_layout(void);
extern void mp_hud_text_line_set(s32, s32, s32, s32);


/* Builds a UI page: clears its slot data with FastMemSet, creates widgets 0x20000 to 0x20006 with
 * set colours and linked pairs, and fills a state record. */
void mp_player_hud_start_us(s32 arg0) {
    s32 idx;
    s32 i;
    f32 a, b, c, d, e;
    CardScreenRecheckGuiManager *q;
    s32 *base;
    MpPlayerHudStartData *p;
    W_005D9908 *w;

    idx = gui_context_index();
    D_001D7F10_sda[idx] = 1;
    func_L01_004CE450_005D7398(1);
    fill_words_us(&mp_hud_ammo_strings_us[idx], 0, 0x18);
    movie_play_us(0x20000);
    movie_play_us(0x20001);
    movie_play_us(0x20002);
    gui_create_model_us(0x20003);
    mp_gui_element_call_s32x2(0x20003, hud_gui_movie_block_get_us(), 0x20);
    gui_element_set_colour(0x20003, 0x331465B7);
    gui_model_set_frame(0x20003, D_001D7F68_sda);
    gui_create_model_us(0x20004);
    mp_gui_element_call_s32x2(0x20004, hud_gui_movie_block_get_us(), 0x1F);
    gui_element_set_colour(0x20004, 0x332299DE);
    gui_model_set_frame(0x20004, D_001D7F68_sda);
    gui_container_add_two_us(0x20002, 0x20003, 0x20004);

    gui_create_sprite_us(0x20006);
    gui_element_set_colour(0x20006, 0x706EC8FF);
    q = &mp_gui_manager_us;
    if (q->unk_04 != 0) { base = (s32 *)q; } else { base = gui_manager_init_us(); }
    p = (void *)gui_page_find_element_us(gui_manager_current_page_us(base), 0x20006);
    w = (p != 0 && (((struct GuiElementMethods *) p->unk_08)->is_kind)(p, D_001DA5F0_sda_005D7398) != 0) ? p : 0;
    w->unk_4A = 0;
    gui_create_sprite_us(0x20007);
    gui_element_set_colour(0x20007, 0x506EC8FF);
    q = &mp_gui_manager_us;
    if (q->unk_04 != 0) { base = (s32 *)q; } else { base = gui_manager_init_us(); }
    p = (void *)gui_page_find_element_us(gui_manager_current_page_us(base), 0x20007);
    w = (p != 0 && (((struct GuiElementMethods *) p->unk_08)->is_kind)(p, D_001DA5F0_sda_005D7398) != 0) ? p : 0;
    w->unk_4A = 0;
    gui_create_sprite_us(0x20008);
    gui_element_set_colour(0x20008, 0x306EC8FF);
    q = &mp_gui_manager_us;
    if (q->unk_04 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init_us(); }
    p = (void *)gui_page_find_element_us(gui_manager_current_page_us(base), 0x20008);
    w = (p != 0 && (((struct GuiElementMethods *) p->unk_08)->is_kind)(p, D_001DA5F0_sda_005D7398) != 0) ? p : 0;
    w->unk_4A = 0;

    a = 0.88f;
    gui_create_text_us(0x20005);
    b = 0.1f;
    gui_element_set_colour(0x20005, 0x7075D5FF);
    c = -1.2f;
    func_L01_00512C88_005D7398(0x20005, 2, 1);
    d = 1.2f;
    gui_element_set_text(0x20005, (s32)&mp_hud_ammo_strings_us[idx]);
    e = 1.2307693f;
    gui_element_set_flags(0x20005, 0x40, 1);
    gui_create_text_us(0x2000A);
    gui_element_set_colour(0x2000A, 0x8066CCFF);
    gui_element_set_text(0x2000A, 0);
    gui_element_set_flags(0x2000A, 0x40, 1);
    gui_container_add_five_us(0x20002, 0x20006, 0x20007, 0x20008, 0x20005, 0x2000A);
    gui_create_model_us(0x20009);
    gui_element_set_colour(0x20009, 0x706EC8FF);
    mp_gui_element_call_s32x2(0x20009, hud_gui_movie_block_get_us(), 0x6F);
    gui_create_sprite_us(0x2000B);
    gui_element_set_colour(0x2000B, 0x332299DE);
    func_L01_00512C88_005D7398(0x2000B, 1, 3);
    gui_element_set_visible(0x2000B, 0);
    gui_container_add_two_us(0x20002, 0x20009, 0x2000B);
    gui_create_model_us(0x20011);
    mp_gui_element_call_s32x2(0x20011, hud_gui_movie_block_get_us(), 0x4F);
    gui_element_set_colour(0x20011, 0x331465B7);
    gui_create_model_us(0x20010);
    mp_gui_element_call_s32x2(0x20010, hud_gui_movie_block_get_us(), 0x4E);
    gui_element_set_colour(0x20010, 0x332299DE);
    gui_sprite_create_us(0x20012, 0x332299DE, 0.074f, 0.224f, 0.05f, 0.005f, 0);
    gui_container_add_three(0x20002, 0x20011, 0x20010, 0x20012);
    gui_container_add_us(0x20001, 0x20002);
    movie_play_us(0x20013);
    gui_create_model_us(0x20014);
    gui_element_set_flags(0x20014, 1, 0);
    mp_gui_element_call_s32x2(0x20014, hud_gui_movie_block_get_us(), 0x2F);
    gui_element_set_colour(0x20014, 0x332299DE);
    gui_element_set_position(0x20014, b, ASIA_OR(mp_hud_button_text_down + a, a));
    gui_element_set_size(0x20014, c, d);
    gui_create_model_us(0x20015);
    gui_element_set_flags(0x20015, 1, 0);
    mp_gui_element_call_s32x2(0x20015, hud_gui_movie_block_get_us(), 0x30);
    gui_element_set_colour(0x20015, 0x331465B7);
    gui_element_set_position(0x20015, b, ASIA_OR(mp_hud_button_text_down + a, a));
    gui_element_set_size(0x20015, c, d);
    gui_container_add_two_us(0x20013, 0x20015, 0x20014);
    gui_sprite_create_us(0x20016, 0x706EC8FF, b, ASIA_OR(mp_hud_button_text_down + 0.876f, 0.876f), b, 0.12f, 0);
    gui_element_set_flags(0x20016, 1, 0);
    gui_sprite_create_us(0x20017, 0x8000FF00, b, ASIA_OR(mp_hud_button_text_down + 0.866f, 0.866f), 0.03f, 0.03f, 0);
    gui_element_set_flags(0x20017, 1, 0);
    gui_element_set_sprite(0x20017, 0xED35);
    gui_sprite_create_us(0x20018, 0x8000FF00, 0.075f, ASIA_OR(mp_hud_button_text_down + 0.085f, 0.085f), 0.025f, 0.025f, 0);
    gui_element_set_flags(0x20018, 1, 0);
    gui_element_set_sprite(0x20018, 0xED35);
    gui_container_add_three(0x20013, 0x20016, 0x20017, 0x20018);
    gui_container_add_us(0x20001, 0x20013);
    gui_container_add_us(0x20000, 0x20001);
    gui_l01_container_create(0x2000C);
    gui_create_model_us(0x2000E);
    mp_gui_element_call_s32x2(0x2000E, hud_gui_movie_block_get_us(), 0x10);
    gui_element_set_colour(0x2000E, 0x331465B7);
    gui_create_model_us(0x2000D);
    mp_gui_element_call_s32x2(0x2000D, hud_gui_movie_block_get_us(), 0x11);
    gui_element_set_colour(0x2000D, 0x332299DE);
    gui_create_sprite_us(0x2000F);
    gui_element_set_colour(0x2000F, 0x8066CCFF);
    func_L01_00512C88_005D7398(0x2000F, 3, 2);
    gui_element_set_size(0x2000F, 0.0f, 0.0f);
    gui_container_add_three(0x2000C, 0x2000E, 0x2000D, 0x2000F);
    gui_element_set_visible(0x2000C, 0);
    gui_container_add_us(0x20000, 0x2000C);
    gui_l01_container_create(0x20019);
    gui_l01_container_create(0x2001A);
    if (*mp_local_player_count_us == 2) {
        e = 1.3461539f;
    }
    for (i = 0; i < 17; i++) {
        f32 g = D_001D7FA0_sda;
        gui_sprite_create_us(0x2001B + i, 0x706EC8FF, 0.5f - (4.0f - (f32)i * 0.5f) * g, 0.5f, g, g * e, 0);
        gui_container_add_us(0x20019 + (i & 1), 0x2001B + i);
    }
    gui_element_set_visible(0x20019, 0);
    gui_element_set_visible(0x2001A, 0);
    gui_container_add_two_us(0x20000, 0x20019, 0x2001A);
    gui_slot_assign_us(6, 0x20000);
    if (*mp_local_player_count_us == 2) {
        mp_hud_weapon_layout_two();
    } else {
        mp_hud_weapon_layout();
    }
    D_001D7F40_sda = 0;
    D_L39_002437D1.a = 0;
    D_L39_002437D1.b = 0;
    D_L39_002437D1.c = 0;
    mp_hud_text_line_set(0, 0, 0, -1);
    mp_hud_text_line_set(0, 0, 1, -1);
    mp_hud_text_line_set(0, 0, 2, -1);
    gui_screen_set_state_us(arg0, 1);
    func_L01_004CE450_005D7398(0);
}
/* localdecomp:end func_L39_005D7398 */
