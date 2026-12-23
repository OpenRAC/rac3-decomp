#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_health_readout_start.h"

/* localdecomp:start func_L39_005D6AE0 */
typedef union MpScrambledFloatPair {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} MpScrambledFloatPair;

extern u8 hero_value_decode_table[];
__asm__(".extern D_001D7EF0_sda, 8");
extern u8 *mp_health_readout_heroes[2];
extern s32 *local_player_count_ptr;
extern s32 gui_context_index(void);
extern s32 hud_digit_sprite_key(s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);

/* Shows the current player's watched health as a three-digit percentage in HUD elements 0x90003
   to 0x90005, hiding the hundreds digit when it is 0. The two stored values are read through
   their scrambled encoding. */
void mp_health_readout_update(void) {
    s32 player = gui_context_index();
    s32 percent;
    s32 ones_sprite, tens_sprite, hundreds_sprite;
    s32 hundreds;
    f32 y;
    f32 health;
    f32 max_health;

    if (mp_health_readout_heroes[player] != 0) {
        {
            u8 *q = mp_health_readout_heroes[player] + 0x2476;
            if (*q == 0) {
                health = 0.0f;
            } else {
                MpScrambledFloatPair buf;
                u32 a;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                buf.w[0] = a;
                buf.w[1] ^= a;
                health = buf.f[1];
            }
        }
        health *= 100.0f;
        {
            u8 *q = mp_health_readout_heroes[player] + 0x2554;
            if (*q == 0) {
                max_health = 0.0f;
            } else {
                MpScrambledFloatPair buf;
                u32 a;
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 m = n + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                buf.w[0] = a;
                buf.w[1] ^= a;
                max_health = buf.f[1];
            }
        }
        percent = (s32)(health / max_health);
    } else {
        percent = 0;
    }
    y = 0.068f;
    ones_sprite = hud_digit_sprite_key(percent % 10);
    tens_sprite = hud_digit_sprite_key(percent / 10 % 10);
    hundreds = percent / 100 % 10;
    hundreds_sprite = hud_digit_sprite_key(hundreds);
    gui_element_set_sprite(0x90003, ones_sprite);
    gui_element_set_sprite(0x90004, tens_sprite);
    gui_element_set_sprite(0x90005, hundreds_sprite);
    if (*local_player_count_ptr == 2) {
        y = 0.085f;
    }
    if (hundreds != 0) {
        gui_element_set_position(0x90003, 0.52799f, y);
        gui_element_set_position(0x90004, 0.48049f, y);
        gui_element_set_flags(0x90005, 1, 1);
    } else {
        gui_element_set_position(0x90003, 0.51799f, y);
        gui_element_set_position(0x90004, 0.47049f, y);
        gui_element_set_flags(0x90005, 1, 0);
    }
}
/* localdecomp:end func_L39_005D6AE0 */

/* localdecomp:start func_L39_005D6DC8 */
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_001D7EE8_sda, 8");
__asm__(".extern D_001DA5F0_sda, 4");
typedef struct { s32 f0; s32 f4; s32 f8[4]; } MpHealthGuiManager;
typedef struct { u8 pad[0x4A]; s16 f4A; } MpHealthDigitElement;
extern MpHealthGuiManager mp_gui_manager;
extern s32 *mp_local_player_count;
extern u8 mp_health_readout_enabled[8];
extern f32 D_001D7F00_sda;
__asm__(".extern D_001D7F00_sda, 4");
extern f32 D_001D7F04_sda;
__asm__(".extern D_001D7F04_sda, 4");
extern s32 mp_sprite_type_id;
extern s32 D_L39_0024C278;
extern s32 gui_context_index(void);
extern void func_L01_004D2110(s32);
extern void fill_words(void *, s32, s32);
extern void gui_container_create(s32);
extern void gui_create_model(s32);
extern void gui_create_sprite(s32);
extern s32 func_00392A18(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_colour(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_l01_element_set_alignment(s32, s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void gui_slot_assign(s32, s32);
extern void gui_container_add(s32, s32);
extern void gui_screen_set_state(s32, s32);
extern void mp_health_readout_update(void);

/* Opens the health readout HUD screen for the current player: creates its elements, lays them
   out for one or two views, colors them and links them to the screen. */
void mp_health_readout_start(s32 screen) {
    MpHealthGuiManager *q;
    s32 *base;
    void *p;
    void *w;
    f32 a;
    f32 b;

    mp_health_readout_enabled[gui_context_index()] = 1;
    func_L01_004D2110(1);
    fill_words(&D_L39_0024C278, 0, 4);
    gui_container_create(0x90000);
    gui_create_model(0x90001);
    gui_create_model(0x90002);
    gui_create_sprite(0x90006);
    gui_create_sprite(0x90003);
    gui_create_sprite(0x90004);
    gui_create_sprite(0x90005);
    mp_gui_element_call_s32x2(0x90002, func_00392A18(), 0x52);
    mp_gui_element_call_s32x2(0x90001, func_00392A18(), 0x53);
    if (*mp_local_player_count == 2) {
        b = 0.085f;
        gui_element_set_position(0x90002, D_001D7F00_sda, D_001D7F04_sda);
        gui_element_set_position(0x90001, D_001D7F00_sda, D_001D7F04_sda);
        gui_element_set_position(0x90006, 0.358f, 0.095f);
        gui_element_set_size(0x90006, 0.28f, 0.07f);
    } else {
        b = 0.068f;
        gui_element_set_position(0x90006, 0.358f, 0.074f);
        gui_element_set_size(0x90006, 0.28f, 0.048f);
    }
    gui_element_set_position(0x90003, 0.52799f, b);
    a = 0.035f;
    gui_element_set_position(0x90004, 0.48049f, b);
    gui_element_set_position(0x90005, 0.43747f, b);
    gui_element_set_colour(0x90001, 0x331465B7);
    gui_element_set_colour(0x90002, 0x332299DE);
    gui_element_set_colour(0x90003, 0x8066CCFF);
    gui_element_set_colour(0x90004, 0x706EC8FF);
    gui_element_set_colour(0x90005, 0x8066CCFF);
    gui_element_set_size(0x90003, a, a);
    gui_element_set_size(0x90004, a, a);
    gui_element_set_size(0x90005, a, a);
    gui_element_set_flags(0x90003, 0x40, 1);
    gui_element_set_flags(0x90004, 0x40, 1);
    gui_element_set_flags(0x90005, 0x40, 1);
    gui_element_set_colour(0x90006, 0x3666CCFF);
    gui_l01_element_set_alignment(0x90006, 1, 3);
    gui_element_set_sprite(0x90003, 0xED1C);
    q = &mp_gui_manager;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init(); }
    p = (void *)gui_page_find_element(gui_manager_current_page(base), 0x90003);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, mp_sprite_type_id) != 0) ? p : 0;
    ((MpHealthDigitElement *)w)->f4A = 0;
    gui_element_set_sprite(0x90004, 0xED1D);
    q = &mp_gui_manager;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init(); }
    p = (void *)gui_page_find_element(gui_manager_current_page(base), 0x90004);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, mp_sprite_type_id) != 0) ? p : 0;
    ((MpHealthDigitElement *)w)->f4A = 0;
    gui_element_set_sprite(0x90005, 0xED1E);
    q = &mp_gui_manager;
    if (q->f4 != 0) { base = (s32 *)q; } else { base = (s32 *)gui_manager_init(); }
    p = (void *)gui_page_find_element(gui_manager_current_page(base), 0x90005);
    w = (p != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)p + 8)) + 0x10))(p, mp_sprite_type_id) != 0) ? p : 0;
    ((MpHealthDigitElement *)w)->f4A = 0;
    gui_container_add(0x90000, 0x90001);
    gui_container_add(0x90000, 0x90002);
    gui_container_add(0x90000, 0x90006);
    gui_container_add(0x90000, 0x90003);
    gui_container_add(0x90000, 0x90004);
    gui_container_add(0x90000, 0x90005);
    gui_slot_assign(7, 0x90000);
    gui_screen_set_state(screen, 1);
    mp_health_readout_update();
    func_L01_004D2110(0);
}
/* localdecomp:end func_L39_005D6DC8 */
