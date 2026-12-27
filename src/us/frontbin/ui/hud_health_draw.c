#include "common.h"
#include "structs/enemy.h"
#include "names/us/frontbin.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/*
 * NTSC-U version of `hud_health_draw`: bar height 0.05 -> 0.049333, pulse step 0.06 -> 0.05, decay
 * 0.94 -> 0.95.
 */
/* localdecomp:start func_U_003DE8F0 */
extern s32 hud_health_pulse_frames_us;
extern f32 hud_health_pulse_phase_us;
extern struct Hero hero_us;
extern struct ItemOwned item_owned_us[];
extern s32 hero_max_health_us[];
extern s32 hud_health_max_text_us[2];
extern char hud_health_max_format_us[];
extern struct DamageRecord *moby_damage_record(struct Moby *);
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
__asm__(".extern D_U_001D9590, 4");
__asm__(".extern D_U_001D9598, 4");
extern void cap_f32_in_place(f32 *, f32);
extern s32 hud_digit_sprite_key(s32);
/* Updates the health HUD: sizes the health bar, sets the three digit sprites and the '/max' text
   and lays them out; below 15% health the digits pulse dark red and the HUD stays up. In a mode
   with its own health (moby class 0x1A17 or 0x107E) that moby's health is shown as a percentage;
   Clank's maximum is 4. */
void hud_health_draw(void) {
    s32 current = hero_us.health;
    s32 maximum;
    s32 initial;
    s32 ones, tens, hundreds, showHundreds, digit, color;
    f32 bar0, bar1, x0, y, x1;
    f32 start, left, pulse, health, capacity, first, center, fade;
    if ((u8)(hero_us.body_kind ^ 1) == 0) initial = 4;
    else initial = hero_max_health_us[0];
    maximum = initial;
    if (hero_us.state == 0x31 && ((struct Hero *)&hero_us)[0].vehicle_moby &&
        (((struct Hero *)&hero_us)[0].vehicle_moby->oclass == 0x1A17 || ((struct Hero *)&hero_us)[0].vehicle_moby->oclass == 0x107E)) {
        struct DamageRecord *r = moby_damage_record(((struct Hero *)&hero_us)[0].vehicle_moby);
        if (r) {
            current = (s32)(r->health * 100.0f / r->max_health);
            maximum = 100;
        }
    }
    health = current;
    capacity = maximum;
    if (item_owned_us[0].unk_20 == 0) {
        bar0 = health / capacity * 0.230333f;
        cap_f32_in_place(&bar0, 0.230333f);
        gui_element_set_size_by_id(0x9000A, 0.230333f - bar0, 0.0493329987f);
        gui_element_set_position_by_id(0x9000A, 0.615581036f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, bar0, 0.0493329987f);
        gui_element_set_position_by_id(0x9000B, 0.385248005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 0);
    } else {
        bar1 = health / capacity * 0.226833001f;
        cap_f32_in_place(&bar1, 0.226833001f);
        gui_element_set_size_by_id(0x9000A, 0.226833001f - bar1, 0.0493329987f);
        gui_element_set_position_by_id(0x9000A, 0.587747991f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, bar1, 0.0493329987f);
        gui_element_set_position_by_id(0x9000B, 0.360915005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 1);
        gui_element_set_position_by_id(0x90008, 0.598917007f, 0.074000001f);
    }
    digit = current / 10;
    ones = hud_digit_sprite_key(current % 10);
    tens = hud_digit_sprite_key(digit % 10);
    digit = (current / 100) % 10;
    showHundreds = digit != 0;
    hundreds = hud_digit_sprite_key(digit);
    gui_sprite_set_sprite_by_id(0x90003, ones);
    gui_sprite_set_sprite_by_id(0x90004, tens);
    gui_sprite_set_sprite_by_id(0x90005, hundreds);
    gui_element_set_flags_by_id(0x90005, 1, showHundreds);
    start = 0.0900000036f;
    if (showHundreds) start = 0.135000005f;
    libc_sprintf(hud_health_max_text_us, hud_health_max_format_us, maximum);
    x0 = 0.0f;
    x1 = 0.0f;
    gui_element_get_bounds(0x90006, &x0, &y, &x1, &y);
    first = x0;
    pulse = start + (x1 - first);
    center = 0.5f;
    if (item_owned_us[0].unk_20) center = 0.475f;
    left = center - pulse * 0.5f;
    if (showHundreds) {
        gui_element_set_position_by_id(0x90005, left, 0.074000001f);
        left += 0.045f;
    }
    gui_element_set_position_by_id(0x90004, left, 0.074000001f);
    left += 0.045f;
    gui_element_set_position_by_id(0x90003, left, 0.074000001f);
    gui_element_set_position_by_id(0x90006, left + 0.045f, 0.0689999983f);
    if (health < capacity * 0.15f) {
        hud_health_pulse_phase_us += 0.05f;
        if (hud_health_pulse_phase_us >= 2.0f) hud_health_pulse_phase_us -= 2.0f;
        hud_health_pulse_frames_us++;
    } else {
        if (hud_health_pulse_phase_us > 1.0f) hud_health_pulse_phase_us = 2.0f - hud_health_pulse_phase_us;
        hud_health_pulse_phase_us *= 0.95f;
    }
    if (hud_health_pulse_phase_us > 1.0f) fade = 2.0f - hud_health_pulse_phase_us;
    else fade = hud_health_pulse_phase_us;
    color = colour_lerp(0x8066CCFF, 0x60202080, (1.0f - fast_cos(fade * 3.14159274f)) * 0.5f);
    gui_element_set_colour_by_id(0x90003, color);
    gui_element_set_colour_by_id(0x90004, color);
    gui_element_set_colour_by_id(0x90005, color);
    gui_element_set_colour_by_id(0x90006, color);
}
/* localdecomp:end func_U_003DE8F0 */
