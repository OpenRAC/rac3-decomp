#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"

extern OverlayDrawMpDialogOverlay mp_dialog_overlay_us;

/* localdecomp:start func_L39_005975E0 */
extern char D_L39_00242A40[];
extern char mp_card_dialog_format_us[];
extern u8 D_L39_00242B2C;
__asm__(".extern D_L39_00242B2C, 16");
extern u8 D_L39_00242B2D;
__asm__(".extern D_L39_00242B2D, 16");
extern u8 D_L39_00243B34;
__asm__(".extern D_L39_00243B34, 16");
extern u8 memcard_load_requested_mp_us;
__asm__(".extern D_L39_0024BF70, 16");
extern s32 D_L39_00240578;
__asm__(".extern D_L39_00240578, 16");
extern s32 D_L39_00240484;
__asm__(".extern D_L39_00240484, 16");
extern s32 D_L39_0024CCD0;
__asm__(".extern D_L39_0024CCD0, 16");
extern f32 D_L39_0024CCD4;
__asm__(".extern D_L39_0024CCD4, 16");
extern s32 D_001D7200_sda_005975E0;
__asm__(".extern D_001D7200_sda_005975E0, 4");
extern char *D_001D717C_sda_005975E0;
__asm__(".extern D_001D717C_sda_005975E0, 4");
extern char *D_001D7180_sda_005975E0;
__asm__(".extern D_001D7180_sda_005975E0, 4");
extern char *D_001D7184_sda_005975E0;
__asm__(".extern D_001D7184_sda_005975E0, 4");
extern u8 D_001D7188_sda_005975E0;
__asm__(".extern D_001D7188_sda_005975E0, 1");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern u8 D_L39_0024BF70_005975E0 __attribute__((section(".sdata")));
extern u8 D_001D729D_sda_005975E0;
__asm__(".extern D_001D729D_sda_005975E0, 1");
extern void screen_fill_rgba_mp_us(s32, s32, s32, s32);
extern void texture_paging_begin_mp(s32);
extern void random_point_near_us(s32, unsigned long);
extern void func_L01_003B6CE8_005975E0(void);
extern char *text_get_us(s32);
extern char *pause_menu_open_gadgets(s32);
extern void font_set_window_forward_us(u16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_00389920(s32);
extern void gui_draw_framed_message_us(void *, s32, char *, s32, s32, s32, s32, char *, char *, s32);
extern void dma_close_draw_section_us(void);
extern void *mp_memset_us(void *, s32, s32);
extern s32 mp_sprintf_us(char *, char *, ...);

/* Draws the overlay: dims the screen, then for a message state picks the text and button labels
   from the current prompt step (`card_dialog_state_mp`), and for states 9 and 10 draws a
   confirmation box with default labels where none were supplied. */
void overlay_draw_mp_us(void) {
    char buf[0x200];
    MpDialogTextBox box;
    char *text;
    char *a;
    char *b;
    s32 id1;
    s32 id2;
    s32 flag;
    u8 v;
    f32 z0, z1;

    if (!mp_dialog_overlay_us.no_dim) {
        screen_fill_rgba_mp_us(0, 0, 0, 0x30);
    }
    if (mp_dialog_overlay_us.hide_frames) {
        return;
    }
    texture_paging_begin_mp(0);
    random_point_near_us(0x42, 0x8000000044UL);
    random_point_near_us(0x47, 0x5360B);
    switch (mp_dialog_overlay_us.state) {
    case 1:
        if (D_001D7200_sda_005975E0 == -2) {
            flag = 1;
            if (mp_dialog_overlay_us.unk_5C[0] <= 0) {
                break;
            }
            id1 = 0;
            text = D_L39_00242A40;
            id2 = 0;
            func_L01_003B6CE8_005975E0();
            switch (D_L39_00240578) {
            case 8:
                id1 = 0x8E3;
                id2 = 0x8DF;
                text = pause_menu_open_gadgets(0x1A3);
                break;
            case 14:
                if (memcard_load_requested_mp_us) {
                    break;
                }
            case 15:
                id1 = 0x8E3;
                id2 = 0x8DF;
                text = pause_menu_open_gadgets(0x19F);
                break;
            case ASIA_OR(31, 33):
                id1 = 0x8E3;
                id2 = 0x8DF;
                text = pause_menu_open_gadgets(0x11E9);
                break;
            case 12:
            case 13:
#ifndef VERSION_ASIA
            case 31:
            case 32:
#endif
                text = pause_menu_open_gadgets(0x1AF);
                break;
            case 9:
            case 10:
                text = pause_menu_open_gadgets(0x1AD);
                break;
            case 16:
            case 17:
                text = pause_menu_open_gadgets(0x1AE);
                break;
            case 25:
#ifndef VERSION_ASIA
            case 29:
#endif
                if (D_L39_00243B34) {
                    text = text_get_us(0x1EBB);
                } else {
                    text = pause_menu_open_gadgets(0x1AB);
                }
                break;
            case 23:
            case 30:
                text = pause_menu_open_gadgets(0x1AC);
                break;
            case 19:
                id1 = ASIA_OR(0x8DD, 0x8DE);
                text = pause_menu_open_gadgets(0x1B0);
                break;
            case 20:
                id1 = ASIA_OR(0x8DD, 0x8DE);
                text = pause_menu_open_gadgets(0x1B2);
                break;
            case 3:
#ifdef VERSION_ASIA
                if (card_dialog_flags_mp_us & 0x400) {
                    text = pause_menu_open_gadgets(0x1B3);
                } else {
                    text = pause_menu_open_gadgets(0x194);
                }
                id1 = ((OverlayDrawMpDialogOverlay *)&mp_dialog_overlay_us)->input_delay ? 0 : 0x8DD;
#else
                id1 = 0x8DE;
                text = pause_menu_open_gadgets(0x194);
                if (((OverlayDrawMpDialogOverlay *)&mp_dialog_overlay_us)->input_delay) {
                    id1 = 0;
                }
#endif
                break;
            case 21:
                if (memcard_load_requested_mp_us) {
                    id1 = 0x11E8;
                    text = pause_menu_open_gadgets(0x195);
                } else if (D_L39_00242B2C) {
                    char *fmt = mp_card_dialog_format_us;
                    id1 = ASIA_OR(0x8E3, 0x8E2);
                    id2 = 0x8DF;
                    b = pause_menu_open_gadgets(0x198);
                    mp_sprintf_us(buf, fmt, b, 1, 1, pause_menu_open_gadgets(0x19A));
                    text = buf;
                } else {
                    id1 = 0x11E8;
                    text = pause_menu_open_gadgets(0x198);
                }
                break;
            case 24:
                id1 = ASIA_OR(0x8DD, 0x8DE);
                text = pause_menu_open_gadgets(0x1B2);
                break;
            case 22:
                id1 = ASIA_OR(0x8DD, 0x8DE);
                text = pause_menu_open_gadgets(0x1B1);
                break;
            case 27: {
                char *fmt = mp_card_dialog_format_us;
                id1 = ASIA_OR(0x8E3, 0x8E2);
                id2 = 0x8DF;
                b = pause_menu_open_gadgets(0x1A1);
                mp_sprintf_us(buf, fmt, b, 1, 1, pause_menu_open_gadgets(0x11E8));
                text = buf;
                break;
            }
            case 26:
                id1 = ASIA_OR(0x8E3, 0x8E2);
                id2 = 0x8DF;
                text = pause_menu_open_gadgets(0x1A5);
                break;
            case 4:
            case 5:
            case 6:
                if (D_L39_00242B2C && !D_L39_0024BF70_005975E0) {
                    id1 = ASIA_OR(0x8E3, 0x8E2);
                    id2 = 0x8DF;
                    text = pause_menu_open_gadgets(0x19B);
                } else {
                    v = D_L39_00242B2C ? D_001D729D_sda_005975E0 : D_L39_00242B2D;
                    if (v) {
                        id1 = ASIA_OR(0x8E3, 0x8E2);
                        text = pause_menu_open_gadgets(0x19B);
                    } else if (memcard_load_requested_mp_us) {
                        id1 = 0x11E8;
                        text = pause_menu_open_gadgets(0x195);
                    } else {
                        id1 = 0x254;
                        id2 = 0x194A;
                        text = pause_menu_open_gadgets(0x19D);
                    }
                }
                break;
            case 7:
                id1 = 0x11E8;
                text = pause_menu_open_gadgets(0x195);
                break;
            default:
                flag = 0;
                break;
            }
            if (flag) {
                MpDialogTextBox t;
                mp_memset_us(&t, 0, sizeof(t));
                t.box_fields[1] = D_L39_00240484;
                t.box_fields[2] = 0x4C;
                t.box_fields[3] = 0x1B4;
                t.box_fields[4] = 0x100;
                t.box_fields[5] = 0x68;
                t.box_fields[8] = 0x10;
                t.box_fields[9] = 1;
                box = t;
                a = id1 ? pause_menu_open_gadgets(id1) : 0;
                b = id2 ? pause_menu_open_gadgets(id2) : 0;
                func_00389920(1);
                gui_draw_framed_message_us(&box, 0x8066CCFF, text, 1, 1, -1, 0, a, b, 0);
            }
        }
        break;
    case 9: {
        u16 *bp;
        s32 alpha;
        char *a;
        char *b;

        z0 = 0.0f;
        z1 = 0.0f;
        alpha = D_L39_0024CCD4 * 100.0f + 0.5f + (D_L39_0024CCD0 == 1 ? z0 : z1);
        bp = box.box_fields;
        font_set_window_forward_us(bp, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, alpha, BY_VERSION(0x10, 0x10, 0x15), 3);
        a = D_001D717C_sda_005975E0;
        if (!a) {
            a = pause_menu_open_gadgets(ASIA_OR(0x8E3, 0x8E2));
        }
        b = D_001D7180_sda_005975E0;
        if (!b) {
            b = pause_menu_open_gadgets(0x8DF);
        }
        text = D_001D7184_sda_005975E0;
        if (!text) {
            text = pause_menu_open_gadgets(0x17C);
        }
        func_00389920(1);
        gui_draw_framed_message_us(bp, ASIA_OR(0x8066CCFF, 0x80F0F0F0), text, 1, 1, -1, 0, a, b, D_001D7188_sda_005975E0);
        break;
    }
    case 10: {
        u16 *bp;
        s32 alpha;
        char *a;

        z0 = 0.0f;
        z1 = 0.0f;
        alpha = D_L39_0024CCD4 * 100.0f + 0.5f + (D_L39_0024CCD0 == 1 ? z0 : z1);
        bp = box.box_fields;
        font_set_window_forward_us(bp, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, alpha, BY_VERSION(0x10, 0x10, 0x15), 3);
        a = D_001D717C_sda_005975E0;
        if (!a) {
            a = pause_menu_open_gadgets(ASIA_OR(0x8E3, 0x8E2));
        }
        text = D_001D7184_sda_005975E0;
        if (!text) {
            text = pause_menu_open_gadgets(0x17C);
        }
        func_00389920(1);
        gui_draw_framed_message_us(bp, ASIA_OR(0x8066CCFF, 0x80F0F0F0), text, 1, 1, -1, 0, a, 0, D_001D7188_sda_005975E0);
        break;
    }
    }
    dma_close_draw_section_us();
}
/* localdecomp:end func_L39_005975E0 */
