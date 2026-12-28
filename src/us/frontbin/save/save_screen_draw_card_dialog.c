#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `save_screen_draw_card_dialog`: text ids one lower, case 21's else arm reads
 * 0x198 through `text_get`.
 */
/* localdecomp:start func_U_003B2AF8 */
extern s32 save_card_step;
extern u8 save_card_is_load_us;
extern u8 front_end_active_us;
extern u8 D_U_001D5BDD;
extern u16 screen_height_us;
extern char save_dialog_empty_message_us[];
extern char save_dialog_format_us[];
extern char save_dialog_text_buffer_us[];
extern char *text_get_alternate(s32);
#ifdef VERSION_ASIA
extern s32 overlay_message_flags;
#endif
extern s32 mem_set_us(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern void func_11B2E8();
extern s32 text_get(s32);
extern void font_select(s32);

/* Draws the message box for the current step of the memory card save screen (`save_card_step`):
   picks the body text and the confirm and cancel labels for that step and draws them in a box.
   Steps without a message draw nothing. */
void save_screen_draw_card_dialog_us(void) {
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
#ifndef VERSION_ASIA
    case 31: case 32:
#endif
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
            func_11B2E8(dst,fmt,ASIA_OR(text_get_alternate, text_get)(0x198),1,1,text_get(0x19a));
            text=dst;
            left=text_get(ASIA_OR(0x8e3, 0x8e2)); right=text_get(0x8df);
        } else {
            char *dst=save_dialog_text_buffer_us, *fmt=save_dialog_format_us;
            func_11B2E8(dst,fmt,ASIA_OR(text_get_alternate, text_get)(0x198),1,1,text_get_alternate(0x19a));
            text=dst;
            left=text_get(ASIA_OR(0x8e3, 0x8e2));
        }
        break;
    }
    case 24:
        if (front_end_active_us) text=text_get_alternate(0x1b2);
#ifdef VERSION_ASIA
        else if ((overlay_message_flags & 0x400) == 0) text=text_get_alternate(0x1b2);
#endif
        else text=text_get_alternate(0x1b3);
        left=text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 22: text=text_get_alternate(0x1b1); left=text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 27: {
        char *dst, *fmt;
        left=text_get(ASIA_OR(0x8e3, 0x8e2)); right=text_get(0x8df);
        dst=save_dialog_text_buffer_us; fmt=save_dialog_format_us;
        func_11B2E8(dst,fmt,text_get_alternate(0x1a1),1,1,text_get_alternate(0x19a));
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
/* localdecomp:end func_U_003B2AF8 */
