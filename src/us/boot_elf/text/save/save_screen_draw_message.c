#include "names/us/boot_elf.h"
#include "structs/render_types.h"
/* Adapted from the NTSC decomp. */
#include "common.h"
#include "version.h"

/* localdecomp:start func_U_003B82B8 */
#ifdef VERSION_ASIA
extern s32 save_card_step;
extern u8 save_card_is_load_us;
extern u8 front_end_active_us;
extern u8 D_U_001D5BDD;
extern u16 screen_height_us;
extern char save_dialog_empty_message_us[];
extern char save_dialog_format_us[];
extern char save_dialog_text_buffer_us[];
extern char *text_get_alternate(s32);
extern s32 overlay_message_flags;
extern s32 mem_set_us(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern void libc_sprintf();
extern s32 text_get(s32);
extern void font_select(s32);

void save_screen_draw_message_us(void) {
    char *text;
    s32 left = 0, right = 0, show = 1;
    OverlayBoxLayout copy, box;
    
    s32 a, b;
    font_select(0);
    text = save_dialog_empty_message_us;
    switch (save_card_step) {
    case 8:
        left = text_get(0x8e3); right = text_get(0x8df);
        text = ASIA_OR(text_get_alternate(0x1a3), (char *)text_get(0x1a3)); break;
    case 14:
        if (!save_card_is_load_us) break;
        goto msg196;
    case 15:
        left = text_get(0x8e3); right = text_get(0x8df);
        text = text_get_alternate(0x19f); break;
    case ASIA_OR(31, 33):
        left = text_get(0x8e3); right = text_get(0x8df);
        text = text_get_alternate(0x1a8); break;
    case 12: case 13:
        text = text_get_alternate(0x1af); break;
    case 9: case 10: text = text_get_alternate(0x1ad); break;
    case 16: case 17: text = text_get_alternate(0x1ae); break;
    case 25:
#ifndef VERSION_ASIA
    case 29:
#endif
        text = text_get_alternate(0x1ab); break;
    case 23: case 30: text = text_get_alternate(0x1ac); break;
    case 19: text = text_get_alternate(0x1b0); left=text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 20: text = text_get_alternate(0x1b2); left=text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 3: text = text_get_alternate(0x194); break;
    case 21: {
        if (save_card_is_load_us) goto msg196;
        if (front_end_active_us) {
            char *dst=save_dialog_text_buffer_us, *fmt=save_dialog_format_us;
            libc_sprintf(dst,fmt,ASIA_OR(text_get_alternate, text_get)(0x198),1,1,text_get(0x19a));
            text=dst;
            left=text_get(ASIA_OR(0x8e3, 0x8e2)); right=text_get(0x8df);
        } else {
            char *dst=save_dialog_text_buffer_us, *fmt=save_dialog_format_us;
            libc_sprintf(dst,fmt,ASIA_OR(text_get_alternate, text_get)(0x198),1,1,text_get_alternate(0x19a));
            text=dst;
            left=text_get(ASIA_OR(0x8e3, 0x8e2));
        }
        break;
    }
    case 24:
        if (front_end_active_us) text=text_get_alternate(0x1b2);
        else if ((overlay_message_flags & 0x400) == 0) text=text_get_alternate(0x1b2);
        else text=text_get_alternate(0x1b3);
        left=text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 22: text=text_get_alternate(0x1b1); left=text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 27: {
        char *dst, *fmt;
        left=text_get(ASIA_OR(0x8e3, 0x8e2)); right=text_get(0x8df);
        dst=save_dialog_text_buffer_us; fmt=save_dialog_format_us;
        libc_sprintf(dst,fmt,text_get_alternate(0x1a1),1,1,text_get_alternate(0x19a));
            text=dst; break;
    }
    case 26:
        left=text_get(ASIA_OR(0x8e3, 0x8e2)); right=text_get(0x8df);
        text=text_get_alternate(0x1a5); break;
    case 4: case 5: case 6:
        if (front_end_active_us && !save_card_is_load_us) {
            left=text_get(ASIA_OR(0x8e3, 0x8e2)); right=text_get(0x8df);
            text=text_get_alternate(0x19b);
        } else if (D_U_001D5BDD) {
            left=text_get(0x8e3); text=text_get_alternate(0x19b);
        } else {
            if (save_card_is_load_us) text=text_get_alternate(0x195);
            else text=text_get_alternate(0x19d);
            left=text_get(0x197);
        }
        break;
    case 7:
    msg196: text=text_get_alternate(0x195); left=text_get(0x197); break;
    default: show=0; break;
    }
    if (show) {
        mem_set_us(&box,0,0x1c);
        box.unk_02=screen_height_us; box.unk_04=0x60; box.unk_06=0x1a0; box.unk_08=0x100;
        box.unk_0A=0x68; box.unk_10=0x10; box.unk_12=1;
        copy=box;
        font_select(1);
        gui_draw_framed_message(&copy,0x8066ccff,text,1,1,-1,0,(void *)left,(void *)right,0);
    }
}
#else
typedef struct {
    s16 unk_00;
    u16 unk_02;
    s16 unk_04, unk_06, unk_08, unk_0A, unk_0C, unk_0E, unk_10;
    u16 unk_12;
    s16 unk_14, unk_16, unk_18, unk_1A;
} SaveMessageBoxLayout;
extern s32 save_card_step;
extern u8 save_card_is_load_us;
extern u8 front_end_active_us;
extern u8 D_U_001D5BDD;
extern u16 screen_height_us;
extern char save_dialog_empty_message_us[];
extern char save_message_format_us[];
extern char save_message_buffer_us[];
extern char *text_get(s32);
extern char *text_get_alternate(s32);
extern void font_select(s32);
extern s32 mem_set_us(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 libc_sprintf(char *, const char *, ...);

/*
 * Draws the message box of the save screen for the memory card's current step with the texts of
 * its one or two buttons.
 */
void save_screen_draw_message_us(void) {
    SaveMessageBoxLayout dialog;
    SaveMessageBoxLayout template;
    char *first = 0;
    char *second = 0;
    char *caption;
    s32 draw = 1;
    font_select(0);
    caption = save_dialog_empty_message_us;
    switch (save_card_step) {
    case 8:
        first = text_get(0x8E3);
        second = text_get(0x8DF);
        caption = text_get(0x1A3);
        break;
    case 14:
        if (save_card_is_load_us == 0) break;
        caption = text_get_alternate(0x195);
        first = text_get(0x197);
        break;
    case 15:
        first = text_get(0x8E3);
        second = text_get(0x8DF);
        caption = text_get_alternate(0x19F);
        break;
    case 33:
        first = text_get(0x8E3);
        second = text_get(0x8DF);
        caption = text_get_alternate(0x1A8);
        break;
    case 12: case 13: case 31: case 32:
        caption = text_get_alternate(0x1AF);
        break;
    case 9: case 10:
        caption = text_get_alternate(0x1AD);
        break;
    case 16: case 17:
        caption = text_get_alternate(0x1AE);
        break;
    case 25:
#ifndef VERSION_ASIA
    case 29:
#endif
        caption = text_get_alternate(0x1AB);
        break;
    case 23: case 30:
        caption = text_get_alternate(0x1AC);
        break;
    case 19:
        caption = text_get_alternate(0x1B0);
        first = text_get(0x8DE);
        break;
    case 20:
        caption = text_get_alternate(0x1B2);
        first = text_get(0x8DE);
        break;
    case 3:
        caption = text_get_alternate(0x194);
        break;
    case 21:
        if (save_card_is_load_us != 0) {
            caption = text_get_alternate(0x195);
            first = text_get(0x197);
        } else if (front_end_active_us != 0) {
            char *buffer = save_message_buffer_us;
            char *format = save_message_format_us;
            char *text = text_get(0x198);
            libc_sprintf(buffer, format, text, 1, 1, text_get(0x19A));
            caption = buffer;
            first = text_get(0x8E2);
            second = text_get(0x8DF);
        } else {
            char *buffer = save_message_buffer_us;
            char *format = save_message_format_us;
            char *text = text_get(0x198);
            libc_sprintf(buffer, format, text, 1, 1, text_get_alternate(0x19A));
            caption = buffer;
            first = text_get(0x8E2);
        }
        break;
    case 24:
        if (front_end_active_us) caption = text_get_alternate(0x1B2);
        else caption = text_get_alternate(0x1B3);
        first = text_get(0x8DE);
        break;
    case 22:
        caption = text_get_alternate(0x1B1);
        first = text_get(0x8DE);
        break;
    case 27: {
        char *buffer;
        char *format;
        char *text;
        first = text_get(0x8E2);
        second = text_get(0x8DF);
        buffer = save_message_buffer_us;
        format = save_message_format_us;
        text = text_get_alternate(0x1A1);
        libc_sprintf(buffer, format, text, 1, 1, text_get_alternate(0x19A));
        caption = buffer;
        break;
    }
    case 26:
        first = text_get(0x8E2);
        second = text_get(0x8DF);
        caption = text_get_alternate(0x1A5);
        break;
    case 4: case 5: case 6:
        if (front_end_active_us != 0 && save_card_is_load_us == 0) {
            first = text_get(0x8E2);
            second = text_get(0x8DF);
            caption = text_get_alternate(0x19B);
        } else if (D_U_001D5BDD != 0) {
            first = text_get(0x8E3);
            caption = text_get_alternate(0x19B);
        } else if (save_card_is_load_us == 0) {
            caption = text_get_alternate(0x19D);
            first = text_get(0x197);
        } else {
    case 7:
            caption = text_get_alternate(0x195);
            first = text_get(0x197);
        }
        break;
    case 11: case 18: case 28:
    default:
        draw = 0;
        break;
    }
    if (draw) {
        mem_set_us(&template, 0, 0x1C);
        template.unk_02 = screen_height_us;
        template.unk_04 = 0x60;
        template.unk_06 = 0x1A0;
        template.unk_08 = 0x100;
        template.unk_0A = 0x68;
        template.unk_10 = 0x10;
        template.unk_12 = 1;
        dialog = template;
        font_select(1);
        gui_draw_framed_message(&dialog, 0x8066CCFF, caption, 1, 1, -1, 0, first, second, 0);
    }
}
#endif
/* localdecomp:end func_U_003B82B8 */
