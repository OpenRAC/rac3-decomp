#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00359F30 */
extern f32 vidcomic_hud_aspect;
__asm__(".extern D_L30_001DDAD8, 4");
extern f32 vidcomic_hud_margin_x;
__asm__(".extern D_L30_001DDB2C, 4");
extern f32 vidcomic_hud_margin_y;
__asm__(".extern D_L30_001DDB30, 4");
extern f32 vidcomic_hud_weapon_middle_extra_width;
__asm__(".extern D_L30_001DDB34, 4");
extern f32 vidcomic_hud_weapon_middle_offset_x;
__asm__(".extern D_L30_001DDB38, 4");
extern f32 vidcomic_hud_weapon_cap_width;
__asm__(".extern D_L30_001DDB44, 4");
extern f32 vidcomic_hud_weapon_cap_height;
__asm__(".extern D_L30_001DDB48, 4");
extern f32 vidcomic_hud_weapon_icon_area_width;
__asm__(".extern D_L30_001DDB4C, 4");
extern f32 vidcomic_hud_weapon_end_width;
__asm__(".extern D_L30_001DDB5C, 4");
extern f32 vidcomic_hud_weapon_icon_size;
__asm__(".extern D_L30_001DDB60, 4");
extern f32 vidcomic_hud_weapon_end_height;
__asm__(".extern D_L30_001DDB64, 4");
extern f32 vidcomic_hud_weapon_body_width;
__asm__(".extern D_L30_001DDB68, 4");
extern f32 vidcomic_hud_ammo_scale_x;
__asm__(".extern D_L30_001DDB6C, 4");
extern f32 vidcomic_hud_ammo_scale_y;
__asm__(".extern D_L30_001DDB70, 4");
extern f32 vidcomic_hud_token_middle_extra_width;
__asm__(".extern D_L30_001DDB74, 4");
extern f32 vidcomic_hud_token_middle_offset_x;
__asm__(".extern D_L30_001DDB78, 4");
extern f32 vidcomic_hud_token_cap_width;
__asm__(".extern D_L30_001DDB7C, 4");
extern f32 vidcomic_hud_token_cap_height;
__asm__(".extern D_L30_001DDB80, 4");
extern f32 vidcomic_hud_token_body_offset_x;
__asm__(".extern D_L30_001DDB84, 4");
extern f32 vidcomic_hud_token_end_width;
__asm__(".extern D_L30_001DDB90, 4");
extern f32 vidcomic_hud_token_icon_offset_x;
__asm__(".extern D_L30_001DDB94, 4");
extern f32 vidcomic_hud_token_icon_offset_y;
__asm__(".extern D_L30_001DDB98, 4");
extern f32 vidcomic_hud_token_icon_size;
__asm__(".extern D_L30_001DDB9C, 4");
extern f32 vidcomic_hud_token_end_height;
__asm__(".extern D_L30_001DDBA0, 4");
extern f32 vidcomic_hud_token_body_width;
__asm__(".extern D_L30_001DDBA4, 4");
extern f32 vidcomic_hud_token_line_spacing;
__asm__(".extern D_L30_001DDBA8, 4");
extern f32 vidcomic_hud_token_scale_x;
__asm__(".extern D_L30_001DDBAC, 4");
extern f32 vidcomic_hud_token_scale_y;
__asm__(".extern D_L30_001DDBB0, 4");
extern f32 vidcomic_hud_bars_cap_width;
__asm__(".extern D_L30_001DDBB4, 4");
extern f32 vidcomic_hud_bars_cap_height;
__asm__(".extern D_L30_001DDBB8, 4");
extern f32 vidcomic_hud_bars_body_offset_x;
__asm__(".extern D_L30_001DDBBC, 4");
extern f32 vidcomic_hud_bars_body_width;
__asm__(".extern D_L30_001DDBD8, 4");
extern f32 vidcomic_hud_bar_height;
__asm__(".extern D_L30_001DDBDC, 4");
extern f32 vidcomic_hud_bar_offset_x;
__asm__(".extern D_L30_001DDBE0, 4");
extern f32 vidcomic_hud_bar_width;
__asm__(".extern D_L30_001DDBE4, 4");
extern f32 vidcomic_hud_bars_icon_scale;
__asm__(".extern D_L30_001DDBE8, 4");
extern f32 vidcomic_hud_health_cap_width;
__asm__(".extern D_L30_001DDBF4, 4");
extern f32 vidcomic_hud_health_cap_height;
__asm__(".extern D_L30_001DDBF8, 4");
extern f32 vidcomic_hud_health_back_width;
__asm__(".extern D_L30_001DDBFC, 4");
extern f32 vidcomic_hud_health_bar_offset_x;
__asm__(".extern D_L30_001DDC00, 4");
extern f32 vidcomic_hud_health_bar_height;
__asm__(".extern D_L30_001DDC04, 4");
extern f32 vidcomic_hud_health_back_overlap;
__asm__(".extern D_L30_001DDC08, 4");
extern f32 vidcomic_hud_health_segment_height;
__asm__(".extern D_L30_001DDC0C, 4");
extern f32 vidcomic_hud_health_segment_width;
__asm__(".extern D_L30_001DDC10, 4");
extern f32 vidcomic_hud_health_segment_step;
__asm__(".extern D_L30_001DDC14, 4");
extern f32 vidcomic_hud_health_end_width;
__asm__(".extern D_L30_001DDC18, 4");
extern f32 vidcomic_hud_timer_middle_extra_width;
__asm__(".extern D_L30_001DDC28, 4");
extern f32 vidcomic_hud_timer_middle_offset_x;
__asm__(".extern D_L30_001DDC2C, 4");
extern f32 vidcomic_hud_timer_end_width;
__asm__(".extern D_L30_001DDC30, 4");
extern f32 vidcomic_hud_timer_end_height;
__asm__(".extern D_L30_001DDC34, 4");
extern f32 vidcomic_hud_timer_width;
__asm__(".extern D_L30_001DDC38, 4");
extern f32 vidcomic_hud_time_scale_x;
__asm__(".extern D_L30_001DDC3C, 4");
extern f32 vidcomic_hud_time_scale_y;
__asm__(".extern D_L30_001DDC40, 4");
extern s32 vidcomic_hud_text_color;
__asm__(".extern D_L30_001DDB1C, 4");
extern s32 vidcomic_hud_sprite_color;
__asm__(".extern D_L30_001DDB28, 4");
extern s32 vidcomic_hud_bar1_color_end;
__asm__(".extern D_L30_001DDBC0, 4");
extern s32 vidcomic_hud_bar2_color_end;
__asm__(".extern D_L30_001DDBC4, 4");
extern s32 vidcomic_hud_bar3_color_end;
__asm__(".extern D_L30_001DDBC8, 4");
extern s32 vidcomic_hud_bar1_color_start;
__asm__(".extern D_L30_001DDBCC, 4");
extern s32 vidcomic_hud_bar2_color_start;
__asm__(".extern D_L30_001DDBD0, 4");
extern s32 vidcomic_hud_bar3_color_start;
__asm__(".extern D_L30_001DDBD4, 4");
extern s32 vidcomic_hud_health_color_low;
__asm__(".extern D_L30_001DDBEC, 4");
extern s32 vidcomic_hud_health_color_full;
__asm__(".extern D_L30_001DDBF0, 4");
extern s32 vidcomic_hud_slide_counter;
__asm__(".extern D_L30_001DDC24, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern char vidcomic_hud_ammo_initial_text[];
extern char vidcomic_hud_tokens_initial_text[];
extern char vidcomic_hud_tokens_total_initial_text[];
extern char vidcomic_hud_time_initial_text[];
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_eight(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* Builds the vid-comic HUD as GUI elements under the root 0x100011: the weapon and ammo panel,
   the token counter, three bars, the health bar with ten segments and the timer. */
void vidcomic_hud_create(void) {
    s32 i;

    gui_sprite_create(0x100014, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x, 1.0f - vidcomic_hud_margin_y, -vidcomic_hud_weapon_cap_width, vidcomic_hud_weapon_cap_height);
    func_L01_00516B90(0x100014, 2, 2);
    gui_element_set_sprite(0x100014, 0xED82);
    gui_sprite_create(0x100015, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width * 0.5f, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f, vidcomic_hud_weapon_icon_size, vidcomic_hud_weapon_icon_size * vidcomic_hud_aspect);
    func_L01_00516B90(0x100015, 3, 3);
    gui_sprite_create(0x100016, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f, vidcomic_hud_weapon_end_width, vidcomic_hud_weapon_end_height);
    func_L01_00516B90(0x100016, 1, 3);
    gui_element_set_sprite(0x100016, 0xED8A);
    gui_sprite_create(0x100017, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width + vidcomic_hud_weapon_body_width, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f, -vidcomic_hud_weapon_end_width, vidcomic_hud_weapon_end_height);
    func_L01_00516B90(0x100017, 1, 3);
    gui_element_set_sprite(0x100017, 0xED8A);
    gui_sprite_create(0x100018, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width + vidcomic_hud_weapon_end_width + vidcomic_hud_weapon_middle_offset_x, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f, vidcomic_hud_weapon_body_width - (vidcomic_hud_weapon_end_width + vidcomic_hud_weapon_end_width) + vidcomic_hud_weapon_middle_extra_width, vidcomic_hud_weapon_end_height);
    func_L01_00516B90(0x100018, 1, 3);
    gui_element_set_sprite(0x100018, 0xED89);
    gui_text_create(0x100019, (s32)vidcomic_hud_ammo_initial_text, vidcomic_hud_text_color, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width + vidcomic_hud_weapon_body_width * 0.5f, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f, 1.0f, 1.0f);
    gui_element_set_size(0x100019, vidcomic_hud_ammo_scale_x, vidcomic_hud_ammo_scale_y);
    gui_container_create(0x100013);
    gui_container_add_six(0x100013, 0x100014, 0x100015, 0x100016, 0x100018, 0x100017, 0x100019);

    gui_sprite_create(0x10001B, vidcomic_hud_sprite_color, 0, 1.0f - vidcomic_hud_margin_x, vidcomic_hud_margin_y, vidcomic_hud_token_cap_width, vidcomic_hud_token_cap_height);
    func_L01_00516B90(0x10001B, 2, 1);
    gui_element_set_sprite(0x10001B, 0xED82);
    gui_sprite_create(0x10001C, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_icon_offset_x, vidcomic_hud_margin_y + vidcomic_hud_token_icon_offset_y, vidcomic_hud_token_icon_size, vidcomic_hud_token_icon_size * vidcomic_hud_aspect);
    func_L01_00516B90(0x10001C, 3, 3);
    gui_element_set_sprite(0x10001C, 0xED81);
    gui_sprite_create(0x10001D, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f, vidcomic_hud_token_end_width, vidcomic_hud_token_end_height);
    func_L01_00516B90(0x10001D, 1, 3);
    gui_element_set_sprite(0x10001D, 0xED84);
    gui_sprite_create(0x10001E, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_body_offset_x, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f, -vidcomic_hud_token_end_width, vidcomic_hud_token_end_height);
    func_L01_00516B90(0x10001E, 1, 3);
    gui_element_set_sprite(0x10001E, 0xED84);
    gui_sprite_create(0x10001F, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f + vidcomic_hud_token_middle_offset_x, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f, vidcomic_hud_token_body_width - (vidcomic_hud_token_end_width + vidcomic_hud_token_end_width) + vidcomic_hud_token_middle_extra_width, vidcomic_hud_token_end_height);
    func_L01_00516B90(0x10001F, 3, 3);
    gui_element_set_sprite(0x10001F, 0xED89);
    gui_sprite_create(0x100020, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f, vidcomic_hud_token_body_width - (vidcomic_hud_token_end_width + vidcomic_hud_token_end_width) + vidcomic_hud_token_middle_extra_width, vidcomic_hud_token_end_height);
    func_L01_00516B90(0x100020, 3, 3);
    gui_element_set_sprite(0x100020, 0xED83);
    gui_text_create(0x100021, (s32)vidcomic_hud_tokens_initial_text, vidcomic_hud_text_color, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f - vidcomic_hud_token_line_spacing * vidcomic_hud_token_end_height, 1.0f, 1.0f);
    gui_element_set_size(0x100021, vidcomic_hud_token_scale_x, vidcomic_hud_token_scale_y);
    gui_text_create(0x100022, (s32)vidcomic_hud_tokens_total_initial_text, vidcomic_hud_text_color, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f + vidcomic_hud_token_line_spacing * vidcomic_hud_token_end_height, 1.0f, 1.0f);
    gui_element_set_size(0x100022, vidcomic_hud_token_scale_x, vidcomic_hud_token_scale_y);
    gui_container_create(0x10001A);
    gui_container_add_eight(0x10001A, 0x10001B, 0x10001C, 0x10001F, 0x10001D, 0x10001E, 0x100020, 0x100021, 0x100022);

    gui_sprite_create(0x100024, vidcomic_hud_sprite_color, 0, 1.0f - vidcomic_hud_margin_x, 1.0f - vidcomic_hud_margin_y, vidcomic_hud_bars_cap_width, vidcomic_hud_bars_cap_height);
    func_L01_00516B90(0x100024, 2, 2);
    gui_element_set_sprite(0x100024, 0xED85);
    gui_sprite_create(0x100025, 0x73808080, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_bars_cap_width * 0.5f, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_bars_cap_height * 0.5f, vidcomic_hud_bars_icon_scale * vidcomic_hud_bars_cap_width, vidcomic_hud_bars_icon_scale * vidcomic_hud_bars_cap_height);
    func_L01_00516B90(0x100025, 3, 3);
    if (level_current == 0x20) {
        gui_element_set_sprite(0x100025, 0xED87);
    } else {
        gui_element_set_sprite(0x100025, 0xED88);
    }
    gui_sprite_create(0x100026, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_bars_body_offset_x - vidcomic_hud_bar_offset_x, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_bars_cap_height * 0.5f, vidcomic_hud_bar_width, vidcomic_hud_bar_height);
    func_L01_00516B90(0x100026, 2, 3);
    gui_element_set_corner_colours(0x100026, vidcomic_hud_bar1_color_start, vidcomic_hud_bar1_color_end, vidcomic_hud_bar1_color_start, vidcomic_hud_bar1_color_end);
    gui_sprite_create(0x100027, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_bars_body_offset_x - vidcomic_hud_bar_offset_x, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_bars_cap_height * 0.5f, vidcomic_hud_bar_width, vidcomic_hud_bar_height);
    func_L01_00516B90(0x100027, 2, 3);
    gui_element_set_corner_colours(0x100027, vidcomic_hud_bar2_color_start, vidcomic_hud_bar2_color_end, vidcomic_hud_bar2_color_start, vidcomic_hud_bar2_color_end);
    gui_sprite_create(0x100028, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_bars_body_offset_x - vidcomic_hud_bar_offset_x, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_bars_cap_height * 0.5f, vidcomic_hud_bar_width, vidcomic_hud_bar_height);
    func_L01_00516B90(0x100028, 2, 3);
    gui_element_set_corner_colours(0x100028, vidcomic_hud_bar3_color_start, vidcomic_hud_bar3_color_end, vidcomic_hud_bar3_color_start, vidcomic_hud_bar3_color_end);
    gui_sprite_create(0x100029, vidcomic_hud_sprite_color, 0, (1.0f - vidcomic_hud_margin_x) - vidcomic_hud_bars_body_offset_x, 1.0f - vidcomic_hud_margin_y, vidcomic_hud_bars_body_width, vidcomic_hud_bars_cap_height);
    func_L01_00516B90(0x100029, 2, 2);
    gui_element_set_sprite(0x100029, 0xED86);
    gui_container_create(0x100023);
    gui_container_add_six(0x100023, 0x100024, 0x100025, 0x100028, 0x100027, 0x100026, 0x100029);

    gui_sprite_create(0x10002B, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x, vidcomic_hud_margin_y, vidcomic_hud_health_cap_width, vidcomic_hud_health_cap_height);
    func_L01_00516B90(0x10002B, 1, 1);
    gui_element_set_sprite(0x10002B, 0xED8E);
    gui_sprite_create(0x10002C, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width - vidcomic_hud_health_back_overlap, vidcomic_hud_margin_y, vidcomic_hud_health_back_width + vidcomic_hud_health_back_overlap, vidcomic_hud_health_cap_height);
    func_L01_00516B90(0x10002C, 1, 1);
    gui_element_set_sprite(0x10002C, 0xED8B);
    gui_sprite_create(0x10002D, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, vidcomic_hud_health_segment_step * 10.0f, vidcomic_hud_health_bar_height);
    func_L01_00516B90(0x10002D, 1, 3);
    gui_element_set_corner_colours(0x10002D, vidcomic_hud_health_color_full, vidcomic_hud_health_color_low, vidcomic_hud_health_color_full, vidcomic_hud_health_color_low);
    for (i = 0; i < 10; i++) {
        gui_sprite_create(0x10002E + i, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x + (f32)i * vidcomic_hud_health_segment_step, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, vidcomic_hud_health_segment_width, vidcomic_hud_health_segment_height);
        func_L01_00516B90(0x10002E + i, 1, 3);
        gui_element_set_sprite(0x10002E + i, 0xED8D);
    }
    gui_sprite_create(0x100038, vidcomic_hud_sprite_color, 0, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x + vidcomic_hud_health_segment_step * 10.0f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, vidcomic_hud_health_end_width, vidcomic_hud_health_segment_height);
    func_L01_00516B90(0x100038, 1, 3);
    gui_element_set_sprite(0x100038, 0xED8C);
    gui_container_create(0x10002A);
    gui_container_add_eight(0x10002A, 0x10002B, 0x10002D, 0x10002C, 0x10002E, 0x10002F, 0x100030, 0x100031, 0x100032);
    gui_container_add_six(0x10002A, 0x100033, 0x100034, 0x100035, 0x100036, 0x100037, 0x100038);

    vidcomic_hud_slide_counter = 0;
    gui_sprite_create(0x10003A, vidcomic_hud_sprite_color, 0, 0.5f - vidcomic_hud_timer_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, vidcomic_hud_timer_end_width, vidcomic_hud_timer_end_height);
    func_L01_00516B90(0x10003A, 1, 3);
    gui_element_set_sprite(0x10003A, 0xED8A);
    gui_sprite_create(0x10003B, vidcomic_hud_sprite_color, 0, vidcomic_hud_timer_width * 0.5f + 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, -vidcomic_hud_timer_end_width, vidcomic_hud_timer_end_height);
    func_L01_00516B90(0x10003B, 1, 3);
    gui_element_set_sprite(0x10003B, 0xED8A);
    gui_sprite_create(0x10003C, vidcomic_hud_sprite_color, 0, vidcomic_hud_timer_middle_offset_x + 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, vidcomic_hud_timer_width - (vidcomic_hud_timer_end_width + vidcomic_hud_timer_end_width) + vidcomic_hud_timer_middle_extra_width, vidcomic_hud_timer_end_height);
    func_L01_00516B90(0x10003C, 3, 3);
    gui_element_set_sprite(0x10003C, 0xED89);
    gui_text_create(0x10003D, (s32)vidcomic_hud_time_initial_text, vidcomic_hud_text_color, 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f, 1.0f, 1.0f);
    gui_element_set_size(0x10003D, vidcomic_hud_time_scale_x, vidcomic_hud_time_scale_y);
    gui_container_create(0x100039);
    gui_container_add_four(0x100039, 0x10003C, 0x10003B, 0x10003A, 0x10003D);
    gui_container_create(0x100012);
    gui_container_add_five(0x100012, 0x100013, 0x10001A, 0x100023, 0x10002A, 0x100039);
    gui_container_create(0x100011);
    gui_container_add(0x100011, 0x100012);
    gui_slot_assign(0, 0x100011);
}
/* localdecomp:end func_L30_00359F30 */

/* localdecomp:start func_L30_0035ADB8 */
extern s32 D_L30_002E47B0[];
extern u8 D_00143955[];
extern s32 vidcomic_hud_slide_counter;
extern s32 D_L30_001DDC20;
extern f32 vidcomic_hud_slide_distance;
extern f32 vidcomic_hud_margin_x;
extern f32 vidcomic_hud_margin_y;
extern f32 vidcomic_hud_weapon_middle_extra_width;
extern f32 vidcomic_hud_weapon_middle_offset_x;
extern f32 vidcomic_hud_weapon_cap_width;
extern f32 vidcomic_hud_weapon_cap_height;
extern f32 vidcomic_hud_weapon_icon_area_width;
extern f32 vidcomic_hud_weapon_end_width;
extern f32 vidcomic_hud_weapon_end_height;
extern f32 vidcomic_hud_weapon_body_width;
extern f32 vidcomic_hud_ammo_scale_x;
extern f32 vidcomic_hud_ammo_scale_y;
extern f32 vidcomic_hud_token_middle_extra_width;
extern f32 vidcomic_hud_token_middle_offset_x;
extern f32 vidcomic_hud_token_cap_width;
extern f32 vidcomic_hud_token_cap_height;
extern f32 vidcomic_hud_token_body_offset_x;
extern f32 vidcomic_hud_token_end_width;
extern f32 vidcomic_hud_token_icon_offset_x;
extern f32 vidcomic_hud_token_icon_offset_y;
extern f32 vidcomic_hud_token_icon_size;
extern f32 vidcomic_hud_aspect;
extern f32 vidcomic_hud_token_end_height;
extern f32 vidcomic_hud_token_body_width;
extern f32 vidcomic_hud_token_line_spacing;
extern f32 vidcomic_hud_token_scale_x;
extern f32 vidcomic_hud_token_scale_y;
extern f32 vidcomic_hud_bars_cap_width;
extern f32 vidcomic_hud_bars_cap_height;
extern f32 vidcomic_hud_bars_body_offset_x;
extern s32 vidcomic_hud_bar1_color_end;
extern s32 vidcomic_hud_bar2_color_end;
extern s32 vidcomic_hud_bar3_color_end;
extern s32 vidcomic_hud_bar1_color_start;
extern s32 vidcomic_hud_bar2_color_start;
extern s32 vidcomic_hud_bar3_color_start;
extern f32 vidcomic_hud_bars_body_width;
extern f32 vidcomic_hud_bar_height;
extern f32 vidcomic_hud_bar_offset_x;
extern f32 vidcomic_hud_bar_width;
extern f32 vidcomic_hud_bars_icon_scale;
extern s32 vidcomic_hud_health_color_low;
extern s32 vidcomic_hud_health_color_full;
extern f32 vidcomic_hud_health_cap_width;
extern f32 vidcomic_hud_health_cap_height;
extern f32 vidcomic_hud_health_back_width;
extern f32 vidcomic_hud_health_bar_offset_x;
extern f32 vidcomic_hud_health_bar_height;
extern f32 vidcomic_hud_health_back_overlap;
extern f32 vidcomic_hud_health_segment_height;
extern f32 vidcomic_hud_health_segment_width;
extern f32 vidcomic_hud_health_segment_step;
extern f32 vidcomic_hud_health_end_width;
extern f32 vidcomic_hud_timer_middle_extra_width;
extern f32 vidcomic_hud_timer_middle_offset_x;
extern f32 vidcomic_hud_timer_end_width;
extern f32 vidcomic_hud_timer_end_height;
extern f32 vidcomic_hud_timer_width;
extern f32 vidcomic_hud_time_scale_x;
extern f32 vidcomic_hud_time_scale_y;
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);

/* Lays out the vid-comic HUD elements again each frame. While a message is showing with
   D_00143955 set (probably a subtitle box), some panels slide down to make room. */
void vidcomic_hud_layout(void) {
    f32 slide_offset;
    s32 i;

    if ((D_L30_002E47B0[0] != 0 || D_L30_002E47B0[9] != -1) && D_00143955[0]) {
        if (++vidcomic_hud_slide_counter > D_L30_001DDC20) {
            vidcomic_hud_slide_counter = D_L30_001DDC20;
        }
    } else {
        if (--vidcomic_hud_slide_counter < 0) {
            vidcomic_hud_slide_counter = 0;
        }
    }
    slide_offset = vidcomic_hud_slide_distance * (f32)vidcomic_hud_slide_counter / (f32)D_L30_001DDC20;

    gui_element_set_position(0x100014, vidcomic_hud_margin_x, 1.0f - vidcomic_hud_margin_y);
    gui_element_set_size(0x100014, -vidcomic_hud_weapon_cap_width, vidcomic_hud_weapon_cap_height);
    gui_element_set_position(0x100016, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f);
    gui_element_set_size(0x100016, vidcomic_hud_weapon_end_width, vidcomic_hud_weapon_end_height);
    gui_element_set_position(0x100017, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width + vidcomic_hud_weapon_body_width, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f);
    gui_element_set_size(0x100017, -vidcomic_hud_weapon_end_width, vidcomic_hud_weapon_end_height);
    gui_element_set_position(0x100018, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width + vidcomic_hud_weapon_end_width + vidcomic_hud_weapon_middle_offset_x, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f);
    gui_element_set_size(0x100018, vidcomic_hud_weapon_body_width - (vidcomic_hud_weapon_end_width + vidcomic_hud_weapon_end_width) + vidcomic_hud_weapon_middle_extra_width, vidcomic_hud_weapon_end_height);
    gui_element_set_position(0x100019, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width + vidcomic_hud_weapon_body_width * 0.5f, (1.0f - vidcomic_hud_margin_y) - vidcomic_hud_weapon_cap_height * 0.5f);
    gui_element_set_size(0x100019, vidcomic_hud_ammo_scale_x, vidcomic_hud_ammo_scale_y);

    gui_element_set_position(0x10001B, 1.0f - vidcomic_hud_margin_x, vidcomic_hud_margin_y + slide_offset);
    gui_element_set_size(0x10001B, vidcomic_hud_token_cap_width, vidcomic_hud_token_cap_height);
    gui_element_set_position(0x10001C, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_icon_offset_x, vidcomic_hud_margin_y + vidcomic_hud_token_icon_offset_y + slide_offset);
    gui_element_set_size(0x10001C, vidcomic_hud_token_icon_size, vidcomic_hud_token_icon_size * vidcomic_hud_aspect);
    gui_element_set_position(0x10001D, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10001D, vidcomic_hud_token_end_width, vidcomic_hud_token_end_height);
    gui_element_set_position(0x10001E, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_body_offset_x, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10001E, -vidcomic_hud_token_end_width, vidcomic_hud_token_end_height);
    gui_element_set_position(0x10001F, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f + vidcomic_hud_token_middle_offset_x, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10001F, vidcomic_hud_token_body_width - (vidcomic_hud_token_end_width + vidcomic_hud_token_end_width) + vidcomic_hud_token_middle_extra_width, vidcomic_hud_token_end_height);
    gui_element_set_position(0x100020, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x100020, vidcomic_hud_token_body_width - (vidcomic_hud_token_end_width + vidcomic_hud_token_end_width) + vidcomic_hud_token_middle_extra_width, vidcomic_hud_token_end_height);
    gui_element_set_position(0x100021, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f - vidcomic_hud_token_line_spacing * vidcomic_hud_token_end_height + slide_offset);
    gui_element_set_size(0x100021, vidcomic_hud_token_scale_x, vidcomic_hud_token_scale_y);
    gui_element_set_position(0x100022, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_token_body_offset_x - vidcomic_hud_token_body_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_token_cap_height * 0.5f + vidcomic_hud_token_line_spacing * vidcomic_hud_token_end_height + slide_offset);
    gui_element_set_size(0x100022, vidcomic_hud_token_scale_x, vidcomic_hud_token_scale_y);

    gui_element_set_position(0x100024, 1.0f - vidcomic_hud_margin_x, 1.0f - vidcomic_hud_margin_y);
    gui_element_set_size(0x100024, vidcomic_hud_bars_cap_width, vidcomic_hud_bars_cap_height);
    gui_element_set_position(0x100025, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_bars_cap_width * 0.5f, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_bars_cap_height * 0.5f);
    gui_element_set_size(0x100025, vidcomic_hud_bars_icon_scale * vidcomic_hud_bars_cap_width, vidcomic_hud_bars_icon_scale * vidcomic_hud_bars_cap_height);
    gui_element_set_position(0x100026, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_bars_body_offset_x - vidcomic_hud_bar_offset_x, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_bars_cap_height * 0.5f);
    gui_element_set_size(0x100026, vidcomic_hud_bar_width, vidcomic_hud_bar_height);
    gui_element_set_corner_colours(0x100026, vidcomic_hud_bar1_color_start, vidcomic_hud_bar1_color_end, vidcomic_hud_bar1_color_start, vidcomic_hud_bar1_color_end);
    gui_element_set_position(0x100027, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_bars_body_offset_x - vidcomic_hud_bar_offset_x, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_bars_cap_height * 0.5f);
    gui_element_set_size(0x100027, vidcomic_hud_bar_width, vidcomic_hud_bar_height);
    gui_element_set_corner_colours(0x100027, vidcomic_hud_bar2_color_start, vidcomic_hud_bar2_color_end, vidcomic_hud_bar2_color_start, vidcomic_hud_bar2_color_end);
    gui_element_set_position(0x100028, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_bars_body_offset_x - vidcomic_hud_bar_offset_x, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_bars_cap_height * 0.5f);
    gui_element_set_size(0x100028, vidcomic_hud_bar_width, vidcomic_hud_bar_height);
    gui_element_set_corner_colours(0x100028, vidcomic_hud_bar3_color_start, vidcomic_hud_bar3_color_end, vidcomic_hud_bar3_color_start, vidcomic_hud_bar3_color_end);
    gui_element_set_position(0x100029, 1.0f - vidcomic_hud_margin_x - vidcomic_hud_bars_body_offset_x, 1.0f - vidcomic_hud_margin_y);
    gui_element_set_size(0x100029, vidcomic_hud_bars_body_width, vidcomic_hud_bars_cap_height);

    gui_element_set_position(0x10002B, vidcomic_hud_margin_x, vidcomic_hud_margin_y + slide_offset);
    gui_element_set_size(0x10002B, vidcomic_hud_health_cap_width, vidcomic_hud_health_cap_height);
    gui_element_set_position(0x10002C, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width - vidcomic_hud_health_back_overlap, vidcomic_hud_margin_y + slide_offset);
    gui_element_set_size(0x10002C, vidcomic_hud_health_back_width + vidcomic_hud_health_back_overlap, vidcomic_hud_health_cap_height);
    gui_element_set_position(0x10002D, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10002D, vidcomic_hud_health_segment_step * 10.0f, vidcomic_hud_health_bar_height);
    gui_element_set_corner_colours(0x10002D, vidcomic_hud_health_color_full, vidcomic_hud_health_color_low, vidcomic_hud_health_color_full, vidcomic_hud_health_color_low);
    for (i = 0; i < 10; i++) {
        gui_element_set_position(0x10002E + i, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x + (f32)i * vidcomic_hud_health_segment_step, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
        gui_element_set_size(0x10002E + i, vidcomic_hud_health_segment_width, vidcomic_hud_health_segment_height);
    }
    gui_element_set_position(0x100038, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x + vidcomic_hud_health_segment_step * 10.0f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x100038, vidcomic_hud_health_end_width, vidcomic_hud_health_segment_height);

    gui_element_set_position(0x10003A, 0.5f - vidcomic_hud_timer_width * 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10003A, vidcomic_hud_timer_end_width, vidcomic_hud_timer_end_height);
    gui_element_set_position(0x10003B, vidcomic_hud_timer_width * 0.5f + 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10003B, -vidcomic_hud_timer_end_width, vidcomic_hud_timer_end_height);
    gui_element_set_position(0x10003C, vidcomic_hud_timer_middle_offset_x + 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10003C, vidcomic_hud_timer_width - (vidcomic_hud_timer_end_width + vidcomic_hud_timer_end_width) + vidcomic_hud_timer_middle_extra_width, vidcomic_hud_timer_end_height);
    gui_element_set_position(0x10003D, 0.5f, vidcomic_hud_margin_y + vidcomic_hud_health_cap_height * 0.5f + slide_offset);
    gui_element_set_size(0x10003D, vidcomic_hud_time_scale_x, vidcomic_hud_time_scale_y);
}
/* localdecomp:end func_L30_0035ADB8 */

/* localdecomp:start func_L30_0035B758 */
extern s32 gui_element_set_flags(s32, s32, s32);

/* Hides the vid-comic HUD by clearing flag 1 on its root element. */
void vidcomic_hud_hide(void) {
    gui_element_set_flags(0x100012, 1, 0);
}
/* localdecomp:end func_L30_0035B758 */
