#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003E41F8 (boot_elf). */
extern void libc_sprintf();
extern s32 colour_lerp(s32, s32, f32);
extern s32 D_U_001D9590;
extern f32 hud_health_pulse_phase_us;
extern s32 hero_max_health_us[];
extern s32 hud_health_max_text_us[2];
extern char hud_health_max_format_us[];
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern s32 hud_digit_sprite_key(s32);
extern void cap_f32_in_place(f32 *, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 func_U_003E7DD8_003E40B0(s32, f32 *, f32 *, f32 *, f32 *);
extern void libc_sprintf(void *, char *, s32);
extern void libc_sprintf();
extern s32 colour_lerp(s32, s32, f32);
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
extern s32 D_U_001D9590;
extern f32 hud_health_pulse_phase_us;
extern HudHealthHero D_001A4BE0_003E40B0[];
extern HudHealthItemFlags D_00142CA0_003E40B0[];
extern s32 hero_max_health_us[];
extern s32 hud_health_max_text_us[2];
extern char hud_health_max_format_us[];
extern VehicleHealthRecord *func_U_00382748_003E40B0(HudHealthMoby *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern s32 hud_digit_sprite_key(s32);
extern void cap_f32_in_place(f32 *, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 func_U_003E7DD8_003E40B0(s32, f32 *, f32 *, f32 *, f32 *);
extern void libc_sprintf(void *, char *, s32);

/* localdecomp:start func_U_003E40B0 */
__asm__(".extern D_U_001D9590, 4");
__asm__(".extern D_U_001D9598, 4");
void hud_health_draw_boot_us(void) {
    extern VehicleHealthRecord *func_U_00382748_003E40B0(HudHealthMoby *);
    extern void cap_f32_in_place(f32 *, f32);
    extern s32 gui_element_set_size_by_id(s32, f32, f32);
    extern s32 gui_element_set_position_by_id(s32, f32, f32);
    extern s32 gui_element_set_visible_by_id(s32, s32);
    extern s32 hud_digit_sprite_key(s32);
    extern s32 gui_sprite_set_sprite_by_id(s32, s32);
    extern s32 gui_element_set_flags_by_id(s32, s32, s32);
    extern void libc_sprintf(void *, char *, s32);
    extern s32 func_U_003E7DD8_003E40B0(s32, f32 *, f32 *, f32 *, f32 *);
    extern f32 fast_cos(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern s32 gui_element_set_colour_by_id(s32, s32);
    s32 current = D_001A4BE0_003E40B0[0].x2850;
    s32 maximum;
    s32 initial;
    s32 ones, tens, hundreds, showHundreds, digit, color;
    f32 bar0, bar1, x0, y, x1;
    f32 start, left, pulse, health, capacity, first, center, fade;
    if ((u8)(D_001A4BE0_003E40B0[0].x25E4 ^ 1) == 0) initial = 4;
    else initial = hero_max_health_us[0];
    maximum = initial;
    if (D_001A4BE0_003E40B0[0].x25C4 == 0x31 && D_001A4BE0_003E40B0[0].x19E0 &&
        (D_001A4BE0_003E40B0[0].x19E0->xAA == 0x1A17 || D_001A4BE0_003E40B0[0].x19E0->xAA == 0x107E)) {
        VehicleHealthRecord *r = func_U_00382748_003E40B0(D_001A4BE0_003E40B0[0].x19E0);
        if (r) {
            current = (s32)(r->f0 * 100.0f / r->h4);
            maximum = 100;
        }
    }
    health = current;
    capacity = maximum;
    if (D_00142CA0_003E40B0[0].x20 == 0) {
        bar0 = health / capacity * 0.230333f;
        cap_f32_in_place(&bar0, 0.230333f);
        gui_element_set_size_by_id(0x9000A, 0.230333f - bar0, 0.04933299869298935f);
        gui_element_set_position_by_id(0x9000A, 0.615581036f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, bar0, 0.04933299869298935f);
        gui_element_set_position_by_id(0x9000B, 0.385248005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 0);
    } else {
        bar1 = health / capacity * 0.226833001f;
        cap_f32_in_place(&bar1, 0.226833001f);
        gui_element_set_size_by_id(0x9000A, 0.226833001f - bar1, 0.04933299869298935f);
        gui_element_set_position_by_id(0x9000A, 0.587747991f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, bar1, 0.04933299869298935f);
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
    func_U_003E7DD8_003E40B0(0x90006, &x0, &y, &x1, &y);
    first = x0;
    pulse = start + (x1 - first);
    center = 0.5f;
    if (D_00142CA0_003E40B0[0].x20) center = 0.475f;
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
        hud_health_pulse_phase_us += 0.05000000074505806f;
        if (hud_health_pulse_phase_us >= 2.0f) hud_health_pulse_phase_us -= 2.0f;
        D_U_001D9590++;
    } else {
        if (hud_health_pulse_phase_us > 1.0f) hud_health_pulse_phase_us = 2.0f - hud_health_pulse_phase_us;
        hud_health_pulse_phase_us *= 0.949999988079071f;
    }
    if (hud_health_pulse_phase_us > 1.0f) fade = 2.0f - hud_health_pulse_phase_us;
    else fade = hud_health_pulse_phase_us;
    color = colour_lerp(0x8066CCFF, 0x60202080, (1.0f - fast_cos(fade * 3.14159274f)) * 0.5f);
    gui_element_set_colour_by_id(0x90003, color);
    gui_element_set_colour_by_id(0x90004, color);
    gui_element_set_colour_by_id(0x90005, color);
    gui_element_set_colour_by_id(0x90006, color);
}
/* localdecomp:end func_U_003E40B0 */
