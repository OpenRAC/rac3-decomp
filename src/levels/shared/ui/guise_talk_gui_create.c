#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/guise_talk_gui_create.h"

typedef struct {
    u8 p0[4];
    s32 n[16];
    s32 b[16];
    s32 a[16];
    u8 p1[0x188 - 0xC4];
} Rec188;

/* localdecomp:start func_L22_003B7380 */
extern s32 guise_talk_panel_color;
extern f32 guise_talk_line_center_x;
extern f32 guise_talk_line_center_y;
extern f32 guise_talk_end_marker_width;
extern f32 guise_talk_left_marker_x;
extern f32 guise_talk_right_marker_x;
extern f32 guise_talk_end_marker_y;
extern f32 guise_talk_center_marker_width;
extern f32 guise_talk_center_marker_x;
extern f32 guise_talk_center_marker_y;
extern f32 guise_talk_sprite_aspect;
extern f32 guise_talk_note_icon_size;
extern f32 guise_talk_note_bar_size;
extern s32 guise_talk_icon_shadow_color;
__asm__(".extern D_L22_001DE510, 4");
__asm__(".extern D_L22_001DE4B8, 4");
__asm__(".extern D_L22_001DE4BC, 4");
__asm__(".extern D_L22_001DE4C0, 4");
__asm__(".extern D_L22_001DE4C4, 4");
__asm__(".extern D_L22_001DE4C8, 4");
__asm__(".extern D_L22_001DE4CC, 4");
__asm__(".extern D_L22_001DE4D0, 4");
__asm__(".extern D_L22_001DE4D4, 4");
__asm__(".extern D_L22_001DE4D8, 4");
__asm__(".extern D_L22_001DE514, 4");
__asm__(".extern D_L22_001DE4A0, 4");
__asm__(".extern D_L22_001DE4A4, 4");
__asm__(".extern D_L22_001DE4FC, 4");
extern void func_L01_004D8BB0_003B7380(s32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_create_sprite(s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_slot_assign(s32, s32);

/* Creates the GUI elements of the button conversation under one root group: the text panel, two
   time-line backgrounds, the center markers and two rows of 16 note slots (the pattern to play
   and the player's own input). */
void guise_talk_gui_create(void) {
    s32 i;

    func_L01_004D8BB0_003B7380(0);
    gui_container_create(0x120094);
    gui_container_create(0x120093);
    gui_container_add(0x120094, 0x120093);
    gui_container_create(0x120076);
    gui_container_add(0x120094, 0x120076);
    gui_container_create(0x120087);
    gui_container_add(0x120094, 0x120087);
    gui_container_create(0x120065);
    gui_container_add(0x120094, 0x120065);
    gui_container_create(0x120054);
    gui_container_add(0x120094, 0x120054);
    gui_container_create(0x120032);
    gui_container_add(0x120094, 0x120032);
    gui_container_create(0x120043);
    gui_container_add(0x120094, 0x120043);
    gui_container_create(0x120021);
    gui_container_add(0x120094, 0x120021);
    gui_container_create(0x120010);
    gui_container_add(0x120094, 0x120010);
    gui_model_create(0x120091, 0x7B, guise_talk_panel_color, guise_talk_line_center_x, guise_talk_line_center_y, 1.0f, 1.0f, 0.0f);
    gui_container_add(0x120093, 0x120091);
    gui_model_create(0x120089, 0x7A, 0x331465B7, guise_talk_line_center_x, guise_talk_line_center_y, 1.0f, 1.0f, 0.0f);
    gui_container_add(0x120093, 0x120089);
    gui_model_create(0x120088, 0x78, 0x332299DE, guise_talk_line_center_x, guise_talk_line_center_y, 1.0f, 1.0f, 0.0f);
    gui_container_add(0x120093, 0x120088);
    gui_model_create(0x12008A, 0x79, 0x8066CCFF, guise_talk_line_center_x, guise_talk_line_center_y, 1.0f, 1.0f, 0.0f);
    gui_container_add(0x120093, 0x12008A);
    gui_create_sprite(0x12008B);
    gui_element_set_colour(0x12008B, 0x8066CCFF);
    gui_element_set_size(0x12008B, guise_talk_end_marker_width, guise_talk_end_marker_width * guise_talk_sprite_aspect);
    gui_element_set_position(0x12008B, guise_talk_left_marker_x, guise_talk_end_marker_y);
    gui_element_set_sprite(0x12008B, 0xED43);
    func_L01_00516B90(0x12008B, 3, 3);
    gui_container_add(0x120093, 0x12008B);
    gui_create_sprite(0x12008C);
    gui_element_set_colour(0x12008C, 0x8066CCFF);
    gui_element_set_size(0x12008C, -guise_talk_end_marker_width, guise_talk_end_marker_width * guise_talk_sprite_aspect);
    gui_element_set_position(0x12008C, guise_talk_right_marker_x, guise_talk_end_marker_y);
    gui_element_set_sprite(0x12008C, 0xED43);
    func_L01_00516B90(0x12008C, 3, 3);
    gui_container_add(0x120093, 0x12008C);
    gui_create_sprite(0x12008D);
    gui_element_set_colour(0x12008D, colour_lerp(0x8066CCFF, 0x80008000, 0.75f));
    gui_element_set_size(0x12008D, guise_talk_center_marker_width, guise_talk_center_marker_width * guise_talk_sprite_aspect);
    gui_element_set_position(0x12008D, guise_talk_center_marker_x, guise_talk_center_marker_y);
    gui_element_set_sprite(0x12008D, 0xED44);
    func_L01_00516B90(0x12008D, 3, 3);
    gui_container_add(0x120093, 0x12008D);
    gui_create_sprite(0x12008E);
    gui_element_set_colour(0x12008E, colour_lerp(0x8066CCFF, 0x80000080, 0.75f));
    gui_element_set_size(0x12008E, guise_talk_center_marker_width, guise_talk_center_marker_width * guise_talk_sprite_aspect);
    gui_element_set_position(0x12008E, guise_talk_center_marker_x, guise_talk_center_marker_y);
    gui_element_set_sprite(0x12008E, 0xED45);
    func_L01_00516B90(0x12008E, 3, 3);
    gui_container_add(0x120093, 0x12008E);
    for (i = 0; i < 16; i++) {
        gui_create_sprite(i + 0x120044);
        gui_element_set_size(i + 0x120044, guise_talk_note_icon_size, guise_talk_note_icon_size);
        gui_container_add(0x120054, i + 0x120044);
        gui_create_sprite(i + 0x120055);
        gui_element_set_size(i + 0x120055, guise_talk_note_icon_size, guise_talk_note_icon_size);
        gui_element_set_colour(i + 0x120055, guise_talk_icon_shadow_color);
        gui_container_add(0x120065, i + 0x120055);
        gui_model_create(i + 0x120066, 0x7C, 0x332299DE, -1.0f, -1.0f, guise_talk_note_bar_size, guise_talk_note_bar_size, 0.0f);
        gui_container_add(0x120076, i + 0x120066);
        gui_model_create(i + 0x120077, 0x7D, 0x332299DE, -1.0f, -1.0f, guise_talk_note_bar_size, guise_talk_note_bar_size, 0.0f);
        gui_container_add(0x120087, i + 0x120077);
        gui_create_sprite(i + 0x120000);
        gui_element_set_size(i + 0x120000, guise_talk_note_icon_size, guise_talk_note_icon_size);
        gui_container_add(0x120010, i + 0x120000);
        gui_create_sprite(i + 0x120011);
        gui_element_set_size(i + 0x120011, guise_talk_note_icon_size, guise_talk_note_icon_size);
        gui_element_set_colour(i + 0x120011, guise_talk_icon_shadow_color);
        gui_container_add(0x120021, i + 0x120011);
        gui_model_create(i + 0x120022, 0x7C, 0x332299DE, -1.0f, -1.0f, guise_talk_note_bar_size, guise_talk_note_bar_size, 0.0f);
        gui_container_add(0x120032, i + 0x120022);
        gui_model_create(i + 0x120033, 0x7D, 0x332299DE, -1.0f, -1.0f, guise_talk_note_bar_size, guise_talk_note_bar_size, 0.0f);
        gui_container_add(0x120043, i + 0x120033);
    }
    gui_slot_assign(0, 0x120094);
}
/* localdecomp:end func_L22_003B7380 */

/* localdecomp:start func_L22_003B7A70 */
extern void font_select(s32);
extern s32 font_string_width(u8 *, s32, f32);
extern u8 guise_talk_text_buffer[];
extern s32 guise_talk_line_max_width;
__asm__(".extern D_L22_001DE518, 4");

/* Copies a string into the buffer `guise_talk_text_buffer` (at most 255 bytes), breaking lines at spaces
   with byte 1 so that no line is wider than `guise_talk_line_max_width` pixels. Bytes with the top bit set
   start a two-byte character. */
void text_wrap_to_buffer(s32 text) {
    u8 *src;
    u8 *text_start;
    s32 line_width;
    u8 *dst;
    u8 *dst_end;

    font_select(1);
    src = (u8 *)text;
    text_start = src;
    line_width = 0;
    dst = guise_talk_text_buffer;
    dst_end = dst + 0xFF;
    for (; *src != 0 && dst != dst_end; dst++) {
        *dst = *src;
        if (*dst & 0x80) {
            if (dst <= dst_end) {
                dst[1] = src[1];
            }
        }
        if (*dst & 0x80) {
            if (dst < dst_end) {
                dst[2] = 0;
            }
        } else {
            if (dst <= dst_end) {
                dst[1] = 0;
            }
        }
        if (font_string_width(dst, (*dst & 0x80) ? 2 : 1, 1.0f) <= 20) {
            line_width += font_string_width(dst, (*dst & 0x80) ? 2 : 1, 1.0f);
        } else {
            line_width += 20;
        }
        if (guise_talk_line_max_width < line_width) {
            if (*src != ' ') {
                if (src == text_start) {
                    *dst = 0;
                    return;
                }
                do {
                    src--;
                    dst--;
                } while (*src != ' ' && src != text_start);
            }
            if (src == text_start) {
                break;
            }
            line_width = 0;
            *dst = 1;
        }
        if (*dst & 0x80) {
            dst++;
            src++;
        }
        src++;
    }
    *dst = 0;
}
/* localdecomp:end func_L22_003B7A70 */

/* localdecomp:start func_L22_003B7C20 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 colour_lerp_003B7C20(s32, s32, f32);
extern f32 fast_sin(f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 level_frame_count;
__asm__(".extern D_L22_001DF8C0, 16");
extern s32 guise_talk_arrow_icon_color;
__asm__(".extern D_L22_001DE490, 4");
extern f32 guise_talk_fade_width;
__asm__(".extern D_L22_001DE494, 4");
extern f32 guise_talk_line_left;
__asm__(".extern D_L22_001DE498, 4");
extern f32 guise_talk_line_right;
__asm__(".extern D_L22_001DE49C, 4");
extern f32 guise_talk_icon_offset_x;
__asm__(".extern D_L22_001DE4A8, 4");
extern f32 guise_talk_icon_offset_y;
__asm__(".extern D_L22_001DE4AC, 4");
extern f32 guise_talk_shadow_offset_x;
__asm__(".extern D_L22_001DE4B0, 4");
extern f32 guise_talk_shadow_offset_y;
__asm__(".extern D_L22_001DE4B4, 4");
extern f32 guise_talk_bar_width_scale;
__asm__(".extern D_L22_001DE4F8, 4");
extern s32 guise_talk_shadow_id_offset;
__asm__(".extern D_L22_001DE51C, 4");
extern s32 guise_talk_bar_id_offset;
__asm__(".extern D_L22_001DE520, 4");
extern s32 guise_talk_bar_top_id_offset;
__asm__(".extern D_L22_001DE524, 4");

/* Lowers *alpha to the fraction (from - to) / fade_width where that is smaller. */
static __inline__ void fade_003B7C20(f32 *alpha, f32 from, f32 to, f32 fade_width) {
    f32 fraction = (from - to) / fade_width;
    if (!(*alpha < fraction)) {
        *alpha = fraction;
    }
}

/* Draws one note of the conversation time-line as an icon and a bar from x0 to x1 (screen
   fractions), fading it near the ends of the line. kind picks the button icon (1 to 8; 0 or -1
   hides the note) and pulse makes the bar flash red. */
void guise_talk_note_draw(s32 id, s32 kind, s32 pulse, f32 x0, f32 x1, f32 y) {
    f32 alpha;
    f32 pulse_amount;
    f32 icon_angle;
    f32 icon_x;
    f32 length;
    s32 sprite;
    s32 icon_colour;
    s32 visible;
    s32 bar_colour;
    s32 bar_colour2;

    alpha = 1.0f;
    if (x0 < guise_talk_line_left + guise_talk_fade_width) {
        fade_003B7C20(&alpha, x1, guise_talk_line_left, guise_talk_fade_width);
        if (x0 < guise_talk_line_left) {
            x0 = guise_talk_line_left;
        }
    } else if (guise_talk_line_right - guise_talk_fade_width < x1) {
        fade_003B7C20(&alpha, guise_talk_line_right, x0, guise_talk_fade_width);
        if (guise_talk_line_right < x1) {
            x1 = guise_talk_line_right;
        }
    }

    sprite = 0;
    visible = 1;
    icon_angle = 0.0f;
    icon_colour = 0;
    switch (kind) {
    case -1:
    case 0:
        visible = 0;
        break;
    case 1:
        icon_colour = 0x80808080;
        sprite = 0xED29;
        break;
    case 2:
        icon_colour = 0x80808080;
        sprite = 0xED27;
        break;
    case 3:
        icon_colour = 0x80808080;
        sprite = 0xED2A;
        break;
    case 4:
        icon_colour = 0x80808080;
        sprite = 0xED28;
        break;
    case 5:
        sprite = 0xED2B;
        icon_colour = guise_talk_arrow_icon_color;
        break;
    case 6:
        sprite = 0xED2B;
        icon_angle = -1.5707964f;
        icon_colour = guise_talk_arrow_icon_color;
        break;
    case 7:
        sprite = 0xED2B;
        icon_angle = 3.1415927f;
        icon_colour = guise_talk_arrow_icon_color;
        break;
    case 8:
        icon_colour = guise_talk_arrow_icon_color;
        sprite = 0xED2B;
        icon_angle = 1.5707964f;
        break;
    }

    if (alpha <= 0.0f || !visible) {
        gui_element_set_flags(id, 1, 0);
        gui_element_set_flags(id + 0x11, 1, 0);
        gui_element_set_flags(id + 0x22, 1, 0);
        gui_element_set_flags(id + 0x33, 1, 0);
        return;
    }

    gui_element_set_flags(id, 1, 1);
    gui_element_set_flags(id + 0x11, 1, 1);
    gui_element_set_flags(id + 0x22, 1, 1);
    gui_element_set_flags(id + 0x33, 1, 1);
    bar_colour = 0x332299DE;
    bar_colour2 = colour_lerp_003B7C20(0x8066CCFF, 0x332299DE, 0.5f);
    if (pulse) {
        pulse_amount = (fast_sin((f32)(level_frame_count % 60) / 60.0f * 6.2831855f - 3.1415927f) * 0.5f + 0.5f) * 0.75f;
        bar_colour = colour_lerp_003B7C20(0x332299DE, 0x80000080, pulse_amount);
        bar_colour2 = colour_lerp_003B7C20(bar_colour2, 0x80000080, pulse_amount * 0.75f);
    }
    gui_element_set_sprite(id, sprite);
    gui_element_set_sprite(id + guise_talk_shadow_id_offset, sprite);
    gui_element_set_colour(id, colour_lerp_003B7C20(icon_colour & 0xFFFFFF, icon_colour, alpha));
    gui_element_set_colour(id + guise_talk_shadow_id_offset, colour_lerp_003B7C20(0, 0, alpha));
    gui_element_set_colour(id + guise_talk_bar_id_offset, colour_lerp_003B7C20(bar_colour & 0xFFFFFF, bar_colour, alpha));
    gui_element_set_colour(id + guise_talk_bar_top_id_offset, colour_lerp_003B7C20(bar_colour2 & 0xFFFFFF, bar_colour2, alpha));
    gui_element_set_rotation(id, icon_angle);
    gui_element_set_rotation(id + guise_talk_shadow_id_offset, icon_angle);
    if (0.5f < x0) {
        icon_x = x0;
    } else if (0.5f < x1) {
        icon_x = 0.5f;
    } else {
        icon_x = x1;
    }
    length = x1 - x0;
    gui_element_set_position(id, icon_x + guise_talk_icon_offset_x, y + guise_talk_icon_offset_y);
    gui_element_set_position(id + guise_talk_shadow_id_offset, icon_x + guise_talk_shadow_offset_x, y + guise_talk_shadow_offset_y);
    gui_element_set_position(id + guise_talk_bar_id_offset, x0, y);
    gui_element_set_position(id + guise_talk_bar_top_id_offset, x0, y);
    gui_model_set_frame(id + guise_talk_bar_id_offset, length * guise_talk_bar_width_scale);
    gui_model_set_frame(id + guise_talk_bar_top_id_offset, length * guise_talk_bar_width_scale);
}
/* localdecomp:end func_L22_003B7C20 */
