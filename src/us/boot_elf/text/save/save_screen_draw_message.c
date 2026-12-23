#include "names/us/boot_elf.h"
/* Adapted from nonmatching/boot_elf/func_003B8390.c, NTSC decomp
 * commit 13cf5c5 draft. Native globals, call addresses and switch table
 * checked against owned NTSC retail. All callees have explicit prototypes. */
#include "common.h"

/* localdecomp:start func_U_003B82B8 */
typedef struct {
    s16 field0;
    u16 field2;
    s16 field4, field6, field8, fieldA, fieldC, fieldE, field10;
    u16 field12;
    s16 field14, field16, field18, field1A;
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
extern s32 func_0011A264(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 libc_sprintf(char *, const char *, ...);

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
    case 25: case 29:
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
        func_0011A264(&template, 0, 0x1C);
        template.field2 = screen_height_us;
        template.field4 = 0x60;
        template.field6 = 0x1A0;
        template.field8 = 0x100;
        template.fieldA = 0x68;
        template.field10 = 0x10;
        template.field12 = 1;
        dialog = template;
        font_select(1);
        gui_draw_framed_message(&dialog, 0x8066CCFF, caption, 1, 1, -1, 0, first, second, 0);
    }
}
/* localdecomp:end func_U_003B82B8 */
