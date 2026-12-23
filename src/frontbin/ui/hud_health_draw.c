#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_health_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0xAA]; s16 xAA; } HudHealthMoby;
typedef struct { f32 f0; s16 h4; } VehicleHealthRecord;
typedef struct {
    u8 pad0[0x19E0];
    HudHealthMoby *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 x25E4;
    u8 pad25E5[0x2850 - 0x25E5];
    s32 x2850;
} HudHealthHero;
typedef struct { u8 pad[0x20]; u8 x20; } HudHealthItemFlags;
extern s32 hud_health_pulse_frames;
extern f32 hud_health_pulse_phase;
extern HudHealthHero hero_short[];
extern HudHealthItemFlags item_owned[];
extern s32 hero_max_health[];
extern s32 hud_health_max_text[2];
extern char hud_health_max_format[];
extern VehicleHealthRecord *moby_damage_record(HudHealthMoby *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_get_bounds(s32, f32 *, f32 *, f32 *, f32 *);
extern void libc_sprintf(void *, char *, s32);
/* localdecomp:start func_003E3E40 */
/* `hud_health_draw`: from boot_elf's twin func_003E41F8 (src/boot_elf/text/3E41F8.c), callees renamed
   through config/frontend_pairs.tsv; the twin's in-body externs moved to file scope. */
__asm__(".extern D_001D9550, 4");
__asm__(".extern D_001D9558, 4");
extern void cap_f32_in_place(f32 *, f32);
extern s32 hud_digit_sprite_key(s32);
/* Updates the health HUD: sizes the health bar, sets the three digit sprites and the '/max' text
   and lays them out; below 15% health the digits pulse dark red and the HUD stays up. In a mode
   with its own health (moby class 0x1A17 or 0x107E) that moby's health is shown as a percentage;
   Clank's maximum is 4. */
void hud_health_draw(void) {
    s32 health_points = hero_short[0].x2850;
    s32 maximum;
    s32 initial;
    s32 ones_key, tens_key, hundreds_key, show_hundreds, digit, digit_color;
    f32 bar0, bar1, x0, y, x1;
    f32 row_width, left, total_width, health, max_health, first, center, pulse_amount;
    if ((u8)(hero_short[0].x25E4 ^ 1) == 0) initial = 4;
    else initial = hero_max_health[0];
    maximum = initial;
    if (hero_short[0].x25C4 == 0x31 && hero_short[0].x19E0 &&
        (hero_short[0].x19E0->xAA == 0x1A17 || hero_short[0].x19E0->xAA == 0x107E)) {
        VehicleHealthRecord *damage = moby_damage_record(hero_short[0].x19E0);
        if (damage) {
            health_points = (s32)(damage->f0 * 100.0f / damage->h4);
            maximum = 100;
        }
    }
    health = health_points;
    max_health = maximum;
    if (item_owned[0].x20 == 0) {
        bar0 = health / max_health * 0.230333f;
        cap_f32_in_place(&bar0, 0.230333f);
        gui_element_set_size_by_id(0x9000A, 0.230333f - bar0, 0.05f);
        gui_element_set_position_by_id(0x9000A, 0.615581036f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, bar0, 0.05f);
        gui_element_set_position_by_id(0x9000B, 0.385248005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 0);
    } else {
        bar1 = health / max_health * 0.226833001f;
        cap_f32_in_place(&bar1, 0.226833001f);
        gui_element_set_size_by_id(0x9000A, 0.226833001f - bar1, 0.05f);
        gui_element_set_position_by_id(0x9000A, 0.587747991f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, bar1, 0.05f);
        gui_element_set_position_by_id(0x9000B, 0.360915005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 1);
        gui_element_set_position_by_id(0x90008, 0.598917007f, 0.074000001f);
    }
    digit = health_points / 10;
    ones_key = hud_digit_sprite_key(health_points % 10);
    tens_key = hud_digit_sprite_key(digit % 10);
    digit = (health_points / 100) % 10;
    show_hundreds = digit != 0;
    hundreds_key = hud_digit_sprite_key(digit);
    gui_sprite_set_sprite_by_id(0x90003, ones_key);
    gui_sprite_set_sprite_by_id(0x90004, tens_key);
    gui_sprite_set_sprite_by_id(0x90005, hundreds_key);
    gui_element_set_flags_by_id(0x90005, 1, show_hundreds);
    row_width = 0.0900000036f;
    if (show_hundreds) row_width = 0.135000005f;
    libc_sprintf(hud_health_max_text, hud_health_max_format, maximum);
    x0 = 0.0f;
    x1 = 0.0f;
    gui_element_get_bounds(0x90006, &x0, &y, &x1, &y);
    first = x0;
    total_width = row_width + (x1 - first);
    center = 0.5f;
    if (item_owned[0].x20) center = 0.475f;
    left = center - total_width * 0.5f;
    if (show_hundreds) {
        gui_element_set_position_by_id(0x90005, left, 0.074000001f);
        left += 0.045f;
    }
    gui_element_set_position_by_id(0x90004, left, 0.074000001f);
    left += 0.045f;
    gui_element_set_position_by_id(0x90003, left, 0.074000001f);
    gui_element_set_position_by_id(0x90006, left + 0.045f, 0.0689999983f);
    if (health < max_health * 0.15f) {
        hud_health_pulse_phase += 0.0600000024f;
        if (hud_health_pulse_phase >= 2.0f) hud_health_pulse_phase -= 2.0f;
        hud_health_pulse_frames++;
    } else {
        if (hud_health_pulse_phase > 1.0f) hud_health_pulse_phase = 2.0f - hud_health_pulse_phase;
        hud_health_pulse_phase *= 0.94f;
    }
    if (hud_health_pulse_phase > 1.0f) pulse_amount = 2.0f - hud_health_pulse_phase;
    else pulse_amount = hud_health_pulse_phase;
    digit_color = colour_lerp(0x8066CCFF, 0x60202080, (1.0f - fast_cos(pulse_amount * 3.14159274f)) * 0.5f);
    gui_element_set_colour_by_id(0x90003, digit_color);
    gui_element_set_colour_by_id(0x90004, digit_color);
    gui_element_set_colour_by_id(0x90005, digit_color);
    gui_element_set_colour_by_id(0x90006, digit_color);
}
/* localdecomp:end func_003E3E40 */

typedef struct { u8 pad[0x28B4]; s32 a; s32 b; } HeroXpThresholds;
extern HeroXpThresholds hero;
extern s32 hero_xp[];
extern void func_00381D30();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_003E4440 */
/* Sets the width of the HUD's experience bar from the hero's XP between the previous and next
   health upgrade thresholds. */
s32 hud_health_xp_bar(void) {
    s32 thresholds[3];
    s32 xp;
    f32 span;
    f32 gained;
    f32 fraction;
    xp = hero_xp[0] >> 5;
    thresholds[0] = hero.b;
    thresholds[1] = hero.a;
    if (thresholds[0] == 0) {
        thresholds[2] = 0;
        func_00381D30(thresholds, thresholds + 1, thresholds + 2);
    }
    gained = (f32)(xp - thresholds[0]);
    span = (f32)(thresholds[1] - thresholds[0]);
    fraction = (span <= 0.0f) ? 0.0f : gained / span;
    return gui_element_set_size_by_id(0x90007, fraction * 0.1285f, 0.009f);
}
/* localdecomp:end func_003E4440 */

extern u8 hero_has_nanopak[];
extern u8 story_flags[];
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_003E4508 */
extern u8 hero_has_nanopak_003E4508[];
extern u8 story_flags_003E4508[];
extern s32 gui_element_set_size_by_id_003E4508(s32, f32, f32);
/* When item 0x20 is owned, sets the width of HUD element 0x90008 to the fraction given by the
   bytes at `story_flags`+0xD3 and +0xD4. */
void hud_health_item_meter_update(void) {
    if (hero_has_nanopak_003E4508[0]) {
        u8 *counters = story_flags_003E4508;
        f32 fraction = 0.0f;
        if (counters[0xD4]) fraction = (f32)counters[0xD3] / (f32)counters[0xD4];
        gui_element_set_size_by_id_003E4508(0x90008, fraction * 0.0430830009f, 0.0504160002f);
    }
}
/* localdecomp:end func_003E4508 */

typedef struct { s32 x0, x4, x8, xC; } GuiManager;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; u8 padC[0x3E]; s16 x4A; } GuiSpriteElement;
extern u8 hud_health_active;
extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 gui_sprite_class_id;
extern s32 hud_health_max_text[2];
extern GuiManager gui_manager[];
extern void func_003E73B0_003E4588(s32);
extern void fill_words(void *, s32, s32);
extern void gui_container_create(s32);
extern s32 text_get(s32);
extern s32 func_00392A18(void);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_sprite_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_text_by_id_003E4588(s32, void *);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void gui_screen_set_state_003E4588(s32, s32);
extern void hud_health_draw(void);
extern GuiManager *gui_manager_init_003E4588(GuiManager *);
extern s32 gui_manager_current_page_003E4588(GuiManager *);
extern GuiSpriteElement *gui_page_find_element(s32, s32);
/* localdecomp:start func_003E4588 */
/* `hud_health_create` (from rac3-uya-decomp func_003E47F8, commit 13cf5c5), names moved to PAL
   addresses where known. Matches the PAL retail bytes with this file's own compiler flags.
   PAL differs from the US draft in three float constants: 0.13f (was 0.1335f), 0.009f
   (was 0.008f), and 0.05f (was 0.049333f, in both `gui_sprite_create_003E4588` calls, where it is shared). */


__asm__(".extern D_001D9554_003E4588, 1");
__asm__(".extern D_001D955D_003E4588, 1");
__asm__(".extern D_001D955C_003E4588, 1");
__asm__(".extern D_001D9760_003E4588, 4");
typedef struct { s32 x0, x4, x8, xC; } S_3DF038_003E4588;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3DF038_003E4588;
typedef struct { u8 pad[8]; VT_3DF038_003E4588 *vt; u8 padC[0x3E]; s16 x4A; } W_3DF038_003E4588;

extern u8 hud_health_active_003E4588;
extern u8 hud_health_layout_current_003E4588;
extern u8 hud_health_layout_changed_003E4588;
extern s32 gui_sprite_class_id_003E4588;
extern s32 hud_health_max_text_003E4588[2];
extern S_3DF038_003E4588 gui_manager_003E4588[];

extern void func_003E73B0_003E4588_003E4588(s32);
extern void fill_words_003E4588(void *, s32, s32);
extern void gui_container_create_003E4588(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern s32 text_get_003E4588(s32);
extern s32 func_00392A18_003E4588(void);
extern s32 gui_text_create_003E4588(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create_003E4588(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled_003E4588(s32, s32);
extern s32 gui_element_set_alignment_003E4588(s32, s32, s32);
extern s32 gui_element_set_flags_by_id_003E4588(s32, s32, s32);
extern s32 gui_sprite_set_corner_colours_003E4588(s32, s32, s32, s32, s32);
extern s32 gui_model_set_model_003E4588(s32, s32, s32);
extern s32 gui_element_set_position_by_id_003E4588(s32, f32, f32);
extern s32 gui_element_set_shadow_offset_by_id_003E4588(s32, f32, f32);
extern s32 gui_element_set_size_by_id_003E4588(s32, f32, f32);
extern s32 gui_element_set_font_003E4588(s32, s32);
extern s32 gui_element_set_colour_by_id_003E4588(s32, s32);
extern s32 gui_element_set_text_by_id_003E4588_003E4588(s32, void *);
extern s32 gui_sprite_set_sprite_by_id_003E4588(s32, s32);
extern s32 gui_container_add_003E4588(s32, s32);
extern s32 gui_slot_assign_003E4588(s32, s32);
extern void gui_screen_set_state_003E4588_003E4588(s32, s32);
extern void hud_health_draw_003E4588(void);
extern S_3DF038_003E4588 *gui_manager_init_003E4588_003E4588(S_3DF038_003E4588 *);
extern s32 gui_manager_current_page_003E4588_003E4588(S_3DF038_003E4588 *);
extern W_3DF038_003E4588 *gui_page_find_element_003E4588(s32, s32);

/* Builds the health HUD when its screen starts: creates the model, sprite and text elements,
   places, sizes and colors them, adds them to container 0x90000, puts it in root slot 7 and
   draws the first values. */
void hud_health_create(s32 screen) {
    S_3DF038_003E4588 *p;
    S_3DF038_003E4588 *q;
    W_3DF038_003E4588 *t;
    W_3DF038_003E4588 *v;

    hud_health_active_003E4588 = 1;
    func_003E73B0_003E4588_003E4588(1);
    fill_words_003E4588(hud_health_max_text_003E4588, 0, 8);
    gui_container_create_003E4588(0x90000);
    gui_create_model(0x90001);
    gui_create_model(0x90002);
    gui_create_sprite(0x90003);
    gui_create_sprite(0x90004);
    gui_create_sprite(0x90005);
    gui_create_text(0x90006);
    gui_create_sprite(0x90007);
    gui_text_create_003E4588(0x9000C, text_get_003E4588(0x182D), 0x8066CCFF, 0.4285f, 0.1315f, 0.6f, 0.6f);
    gui_element_set_shadow_enabled_003E4588(0x9000C, 1);
    gui_sprite_create_003E4588(0x90008, 0x706EC8FF, 0, 0.598917f, 0.074f, 0.043083f, 0.050416f);
    gui_element_set_alignment_003E4588(0x90008, 1, 3);
    gui_sprite_set_corner_colours_003E4588(0x90008, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    gui_model_set_model_003E4588(0x90002, func_00392A18_003E4588(), 0x8C);
    gui_model_set_model_003E4588(0x90001, func_00392A18_003E4588(), 0x8D);
    gui_element_set_position_by_id_003E4588(0x90003, 0.487997f, 0.074f);
    gui_element_set_position_by_id_003E4588(0x90004, 0.440497f, 0.074f);
    gui_element_set_position_by_id_003E4588(0x90005, 0.39347f, 0.074f);
    gui_element_set_position_by_id_003E4588(0x90006, 0.627999f, 0.069f);
    gui_element_set_shadow_offset_by_id_003E4588(0x90006, 0.003f, 0.003f);
    gui_element_set_font_003E4588(0x90006, 1);
    gui_element_set_position_by_id_003E4588(0x90007, 0.464136f, 0.13f);
    gui_element_set_size_by_id_003E4588(0x90003, 0.035f, 0.035f);
    gui_element_set_size_by_id_003E4588(0x90004, 0.035f, 0.035f);
    gui_element_set_size_by_id_003E4588(0x90005, 0.035f, 0.035f);
    gui_element_set_size_by_id_003E4588(0x90006, 1.0f, 1.0f);
    gui_element_set_size_by_id_003E4588(0x90007, 0.0f, 0.009f);
    gui_element_set_colour_by_id_003E4588(0x90001, 0x331465B7);
    gui_element_set_colour_by_id_003E4588(0x90002, 0x332299DE);
    gui_element_set_colour_by_id_003E4588(0x90003, 0x8066CCFF);
    gui_element_set_colour_by_id_003E4588(0x90004, 0x8066CCFF);
    gui_element_set_colour_by_id_003E4588(0x90005, 0x8066CCFF);
    gui_element_set_colour_by_id_003E4588(0x90006, 0x8066CCFF);
    gui_element_set_colour_by_id_003E4588(0x90007, 0x706EC8FF);
    gui_element_set_text_by_id_003E4588_003E4588(0x90006, hud_health_max_text_003E4588);
    gui_element_set_alignment_003E4588(0x90006, 1, 1);
    gui_element_set_alignment_003E4588(0x90007, 1, 3);
    gui_element_set_flags_by_id_003E4588(0x90006, 0x40, 1);
    gui_element_set_flags_by_id_003E4588(0x90003, 0x40, 1);
    gui_element_set_flags_by_id_003E4588(0x90004, 0x40, 1);
    gui_element_set_flags_by_id_003E4588(0x90005, 0x40, 1);
    gui_element_set_alignment_003E4588(0x90003, 1, 3);
    gui_element_set_alignment_003E4588(0x90004, 1, 3);
    gui_element_set_alignment_003E4588(0x90005, 1, 3);

    gui_sprite_set_sprite_by_id_003E4588(0x90003, 0xED1C);
    p = gui_manager_003E4588;
    if (p->x4) q = p; else q = gui_manager_init_003E4588_003E4588(p);
    t = gui_page_find_element_003E4588(gui_manager_current_page_003E4588_003E4588(q), 0x90003);
    v = (t != 0 && t->vt->isA(t, gui_sprite_class_id_003E4588) != 0) ? t : 0;
    v->x4A = 0;

    gui_sprite_set_sprite_by_id_003E4588(0x90004, 0xED1D);
    p = gui_manager_003E4588;
    if (p->x4) q = p; else q = gui_manager_init_003E4588_003E4588(p);
    t = gui_page_find_element_003E4588(gui_manager_current_page_003E4588_003E4588(q), 0x90004);
    v = (t != 0 && t->vt->isA(t, gui_sprite_class_id_003E4588) != 0) ? t : 0;
    v->x4A = 0;

    gui_sprite_set_sprite_by_id_003E4588(0x90005, 0xED1E);
    p = gui_manager_003E4588;
    if (p->x4) q = p; else q = gui_manager_init_003E4588_003E4588(p);
    t = gui_page_find_element_003E4588(gui_manager_current_page_003E4588_003E4588(q), 0x90005);
    v = (t != 0 && t->vt->isA(t, gui_sprite_class_id_003E4588) != 0) ? t : 0;
    v->x4A = 0;

    gui_sprite_create_003E4588(0x9000A, 0x59000000, 0, 0.61558104f, 0.0739995f, 0.230333f, 0.05f);
    gui_element_set_alignment_003E4588(0x9000A, 2, 3);
    gui_sprite_create_003E4588(0x9000B, 0x59000000, 0, 0.385248f, 0.0739995f, 0.230333f, 0.05f);
    gui_element_set_alignment_003E4588(0x9000B, 1, 3);
    gui_sprite_set_corner_colours_003E4588(0x9000B, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    gui_container_add_003E4588(0x90000, 0x90001);
    gui_container_add_003E4588(0x90000, 0x90002);
    gui_container_add_003E4588(0x90000, 0x9000A);
    gui_container_add_003E4588(0x90000, 0x9000B);
    gui_container_add_003E4588(0x90000, 0x90006);
    gui_container_add_003E4588(0x90000, 0x90007);
    gui_container_add_003E4588(0x90000, 0x90008);
    gui_container_add_003E4588(0x90000, 0x90003);
    gui_container_add_003E4588(0x90000, 0x90004);
    gui_container_add_003E4588(0x90000, 0x90005);
    gui_container_add_003E4588(0x90000, 0x9000C);
    gui_slot_assign_003E4588(7, 0x90000);
    gui_screen_set_state_003E4588_003E4588(screen, 1);
    hud_health_draw_003E4588();
    func_003E73B0_003E4588_003E4588(0);
    hud_health_layout_current_003E4588 = 0;
    hud_health_layout_changed_003E4588 = 1;
}
/* localdecomp:end func_003E4588 */
