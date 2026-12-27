#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_widgets.h"

/* NTSC-U version of `mp_text_field_update`. Constants changed from PAL to NTSC-U: 37 -> 45. */
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
void mp_memset_us(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
void mp_strncpy_us(s32, s32, s32);
extern void mp_strncpy_us(s32, s32, s32);
extern void *mp_strcpy_us(void *, void *);

/* localdecomp:start func_L39_00682878 */
extern void mp_memset_us(s32, s32, s32);
extern s32 mp_strlen_us(s32);
extern void mp_strcat_us(s32, void *);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 color_pulse_blend_us(u32, u32, s32, s32, s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern void gui_element_get_rect_mp(s32, s32 *);
extern u8 mp_text_field_mask_char_us[];
extern u8 mp_text_field_char_format_us[];
extern u8 mp_text_field_blink_dash_us[];
extern u8 mp_text_field_blink_space_us[];


/* Updates a text-entry widget: rebuilds a masked copy of the name text and sets the visibility and
 * colour of its five text elements (`gui_element_set_flags`) by the widget's state. */
void mp_text_field_update_us(struct MpTextField *o) {
    f32 buf[4];
    f32 pos[4];
    s32 color;
    s32 n;
    s32 i;

    if (o->masked != 0) {
        mp_memset_us((s32)o->masked_text, 0, 0xC8);
        n = mp_strlen_us((s32)o->text);
        for (i = 0; i < n; i++) {
            mp_strcat_us((s32)o->masked_text, mp_text_field_mask_char_us);
        }
    }
    if (o->label_id == -1) {
        return;
    }
    if (o->state == 0) {
        gui_element_set_flags(o->label_id, 1, 0);
        gui_element_set_flags(o->label_shadow_id, 1, 0);
        gui_element_set_flags(o->before_id, 1, 0);
        gui_element_set_flags(o->cursor_id, 1, 0);
        gui_element_set_flags(o->after_id, 1, 0);
        return;
    }
    gui_element_set_flags(o->label_id, 1, 1);
    gui_element_set_flags(o->label_shadow_id, 1, 1);
    if (o->state == 2) {
        color = 0x80808080;
    } else if (o->state == 3) {
        color = 0x8066CCFF;
    } else if (o->state == 4) {
        color = color_pulse_blend_us(0x8066CCFF, 0x66D6EEFA, 0x2D, 1, 0, 1);
    } else if (o->state == 5) {
        color = 0x66D6EEFA;
    } else {
        color = 0x8066CCFF;
    }
    o->vtable->get_position(o, &pos[0], &pos[1]);
    o->vtable->get_size(o, &pos[2], &pos[3]);
    if (o->editing != 0) {
        gui_element_set_text(o->label_id, (s32)o->name);
        gui_element_set_position(o->label_id, pos[0], pos[1]);
        gui_element_set_colour(o->label_id, color);
        gui_element_get_rect_mp(o->label_id, (s32 *)buf);
        pos[0] = buf[2] + 0.005f;
        gui_element_set_position(o->label_shadow_id, pos[0], pos[1]);
        gui_element_get_rect_mp(o->label_shadow_id, (s32 *)buf);
        pos[0] = buf[2] + 0.005f;
        if (o->cursor > 0) {
            ((char *(*)(s32, s32, s32))mp_strncpy_us)((s32)o->before, (s32)o->edited_text, o->cursor);
            o->before[o->cursor] = 0;
            o->vtable->get_position(o, &pos[0], &pos[1]);
            gui_element_set_text(o->before_id, (s32)o->before);
            gui_element_set_position(o->before_id, pos[0] + o->width, pos[1]);
            gui_element_set_colour(o->before_id, color);
            gui_element_set_flags(o->before_id, 1, 1);
            gui_element_get_rect_mp(o->before_id, (s32 *)buf);
            pos[0] = buf[2];
        } else {
            gui_element_set_flags(o->before_id, 1, 0);
        }
        if (o->cursor >= 0) {
            if (o->edited_text[o->cursor] != ' ') {
                mp_sprintf_us((u8 *)o->cursor_text, mp_text_field_char_format_us, o->edited_text[o->cursor]);
            } else {
                o->blink = (o->blink + 1) % 20;
                if (o->blink >= 10) {
                    mp_sprintf_us((u8 *)o->cursor_text, mp_text_field_blink_dash_us);
                } else {
                    mp_sprintf_us((u8 *)o->cursor_text, mp_text_field_blink_space_us);
                }
            }
            gui_element_set_text(o->cursor_id, (s32)o->cursor_text);
            gui_element_set_position(o->cursor_id, pos[0], pos[1]);
            gui_element_set_colour(o->cursor_id, 0x80FFFFFF);
            gui_element_set_flags(o->cursor_id, 1, 1);
            gui_element_get_rect_mp(o->cursor_id, (s32 *)buf);
            pos[0] = buf[2];
        } else {
            gui_element_set_flags(o->cursor_id, 1, 0);
        }
        if (o->cursor < o->length - 1) {
            if (o->cursor >= 0) {
                ((char *(*)(s32, s32, s32))mp_strncpy_us)((s32)o->after, (s32)&o->edited_text[o->cursor + 1], o->length - o->cursor - 1);
                o->after[o->length - o->cursor - 1] = 0;
            } else {
                mp_strcpy_us(o->after, o->edited_text);
            }
            gui_element_set_text(o->after_id, (s32)o->after);
            gui_element_set_position(o->after_id, pos[0], pos[1]);
            gui_element_set_colour(o->after_id, color);
            gui_element_set_flags(o->after_id, 1, 1);
        } else {
            gui_element_set_flags(o->after_id, 1, 0);
        }
    } else {
        gui_element_set_flags(o->before_id, 1, 1);
        gui_element_set_flags(o->cursor_id, 1, 0);
        gui_element_set_flags(o->after_id, 1, 0);
        gui_element_set_text(o->label_id, (s32)o->name);
        gui_element_set_position(o->label_id, pos[0], pos[1]);
        gui_element_set_colour(o->label_id, color);
        gui_element_get_rect_mp(o->label_id, (s32 *)buf);
        pos[0] = buf[2] + 0.005f;
        gui_element_set_position(o->label_shadow_id, pos[0], pos[1]);
        gui_element_set_colour(o->label_shadow_id, color);
        if (o->value_offset_set != 0) {
            o->vtable->get_position(o, &pos[0], &pos[1]);
            gui_element_set_position(o->before_id, pos[0] + o->width, pos[1]);
        } else {
            if (o->shrink_to_fit != 0) {
                if (gui_text_set_shrink_to_fit(o->before_id, 1) != 0) {
                    gui_text_set_fit_us(o->before_id, o->width - (pos[0] - o->x), 0.0f);
                }
            } else {
                gui_text_set_shrink_to_fit(o->before_id, 0);
            }
            gui_l01_element_set_alignment(o->before_id, 2, 3);
            gui_element_set_position(o->before_id, o->x + o->width, pos[1]);
        }
        if (o->masked != 0) {
            gui_element_set_text(o->before_id, (s32)o->masked_text);
        } else {
            gui_element_set_text(o->before_id, (s32)o->text);
        }
        gui_element_set_colour(o->before_id, color);
    }
}
/* localdecomp:end func_L39_00682878 */
