#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00495A98 (src/levels/shared/L01_00495A98.c). */
#include "common.h"

/* localdecomp:start func_L01_004922A0 */
typedef struct {
    u8 b[5];
} VidcomicMenuIssueItems;
typedef struct {
    void (*f0)(s32);
    s32 (*f1)(s32);
    void (*f2)(s32);
} VidcomicMenuMethods;
extern s32 hero_pad_us;
extern s32 vidcomic_menu_selection_us;
extern s32 vidcomic_menu_popup_state_us;
extern u8 D_L01_001D9104;
extern s32 D_L01_001D90F0_004922A0[2];
extern char D_L01_001E0BB0_004922A0[8];
extern char vidcomic_menu_time_text_us[8];
extern u8 vidcomic_menu_issue_items_us[];
extern u8 story_flags_us[];
extern u8 rt_client_static_data_us[];
extern u16 vidcomic_best_times[4];
extern char vidcomic_menu_time_format[];
extern char D_L01_001D9198_004922A0[];
extern char D_L01_001D91A0_004922A0[];
extern char D_L01_001D91B0_004922A0[];
__asm__(".extern D_L01_001D9058, 4");
__asm__(".extern D_L01_001D9170, 4");
__asm__(".extern D_L01_001D9104, 4");
__asm__(".extern D_L01_001D90F0_004922A0, 4");
__asm__(".extern D_L01_001E0BB0_004922A0, 8");
__asm__(".extern D_L01_001E0BC0, 8");
extern VidcomicMenuMethods *class_vtable_get_kind0(s32, s32);
extern char *func_0037DF98(s32);
extern s32 func_003B4220(s32, s32, s32, char *, s32);
extern s32 func_003B42D0(void);
extern s32 popup_answer_get(void);
extern void func_00399F90(void);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_text(s32, char *);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_sprite(s32, s32);
extern void func_0039FF28(s32, s32, s32);
extern s32 func_0037E368(u32, u32, s32, s32, s32, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 challenge_mode_active(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void func_L01_005120B8_004922A0(s32);

void vidcomic_menu_update_us(s32 a0) {
    VidcomicMenuMethods *ops = class_vtable_get_kind0(0x18E2, 0xC);
    VidcomicMenuIssueItems buf = *(VidcomicMenuIssueItems *)vidcomic_menu_issue_items_us;
    s32 st;
    s32 k;
    s32 ok;
    s32 s5;
    s32 old;
    s32 t;
    s32 buttons;
    s32 b2;

    st = vidcomic_menu_popup_state_us;
    switch (st) {
    case 1:
        func_003B4220(0, func_0037DF98(0x8E2), func_0037DF98(0x177), vidcomic_menu_time_format, 0);
        vidcomic_menu_popup_state_us = 2;
        return;
    case 2:
        if (func_003B42D0() != 0) {
            return;
        }
        vidcomic_menu_popup_state_us = 0;
        if (popup_answer_get() == st) {
            ops->f0(vidcomic_menu_selection_us);
            gui_screen_set_next(pause_menu_exit_screen());
            func_L01_005120B8_004922A0(a0);
            return;
        }
        if ((u8)(buf.b[vidcomic_menu_selection_us] - 0x1E) < 8) {
            story_flags_us[0x54] |= 1 << (buf.b[vidcomic_menu_selection_us] - 0x1E);
        }
        func_00399F90();
        ops->f2(buf.b[vidcomic_menu_selection_us]);
        if (buf.b[vidcomic_menu_selection_us] == 0x1F) {
            story_flags_us[0xB] = 1;
            func_00399F90();
        }
        return;
    case 0:
    default:
        buttons = *(s32 *)(hero_pad_us + 0x1C4);
        old = vidcomic_menu_selection_us;
        if (buttons & 0x1000) {
            func_0039FF28(3, 0, 0);
            func_0037E368(0x332299DE, 0x8066CCFF, 0x28, 0, 1, 1);
            gui_element_set_colour(vidcomic_menu_selection_us + 0x11000C, 0x332299DE);
            do {
                vidcomic_menu_selection_us = vidcomic_menu_selection_us - 1;
                if (vidcomic_menu_selection_us < 0) {
                    vidcomic_menu_selection_us = 5;
                }
            } while (ops->f1(vidcomic_menu_selection_us) == 0 && vidcomic_menu_selection_us != old);
            gui_element_set_sprite(0x110022, vidcomic_menu_selection_us + 1);
        } else if (buttons & 0x4000) {
            func_0039FF28(3, 0, 0);
            func_0037E368(0x332299DE, 0x8066CCFF, 0x28, 0, 1, 1);
            gui_element_set_colour(vidcomic_menu_selection_us + 0x11000C, 0x332299DE);
            do {
                vidcomic_menu_selection_us = vidcomic_menu_selection_us + 1;
                if (vidcomic_menu_selection_us >= 6) {
                    vidcomic_menu_selection_us = 0;
                }
            } while (ops->f1(vidcomic_menu_selection_us) == 0 && vidcomic_menu_selection_us != old);
            gui_element_set_sprite(0x110022, vidcomic_menu_selection_us + 1);
        }
        t = func_0037E368(0x332299DE, 0x8066CCFF, 0x28, 0, 0, 1);
        s5 = 1;
        gui_element_set_colour(vidcomic_menu_selection_us + 0x11000C, t);
        gui_element_set_text(0x110023, func_0037DF98(D_L01_001D90F0_004922A0[vidcomic_menu_selection_us]));
        k = buf.b[vidcomic_menu_selection_us] - 0x1E;
        if (buf.b[vidcomic_menu_selection_us] != 0x1F
            && ((u8)(buf.b[vidcomic_menu_selection_us - 1] - 0x1E) >= 8 || (((story_flags_us[0x54] >> (buf.b[vidcomic_menu_selection_us - 1] - 0x1E)) ^ 1) & 1))) {
            s5 = 0;
            gui_element_set_text(0x11002C, func_0037DF98(0x1873));
            gui_element_set_size(0x11002C, 0.8f, 1.0f);
            gui_element_set_visible(0x11002C, 1);
            gui_element_set_visible(0x110024, 0);
            gui_element_set_visible(0x110025, 0);
            gui_element_set_visible(0x110026, 0);
            gui_element_set_visible(0x110027, 0);
            gui_element_set_visible(0x110028, 0);
            gui_element_set_visible(0x110029, 0);
            gui_element_set_visible(0x11002A, 0);
            gui_element_set_visible(0x11002B, 0);
        } else {
            ok = (u32)k < 8;
            if (ok && ((story_flags_us[0x54] >> k) & 1)) {
                if (rt_client_static_data_us[buf.b[vidcomic_menu_selection_us] - 5] != 0) {
                    gui_element_set_text(0x11002B, func_0037DF98(0x14F0));
                } else {
                    gui_element_set_text(0x11002B, func_0037DF98(0x14F1));
                }
                if (ok && ((story_flags_us[0x51] >> k) & 1)) {
                    gui_element_set_text(0x110029, func_0037DF98(0x14F0));
                } else {
                    gui_element_set_text(0x110029, func_0037DF98(0x14F1));
                }
                libc_sprintf(D_L01_001E0BB0_004922A0, D_L01_001D9198_004922A0, story_flags_us[0x4A + k]);
                gui_element_set_text(0x110027, D_L01_001E0BB0_004922A0);
                t = vidcomic_best_times[k];
                if (t / 60 % 60 < 10) {
                    libc_sprintf(vidcomic_menu_time_text_us, D_L01_001D91A0_004922A0, t / 3600 % 60, t / 60 % 60, t / 6 % 10);
                } else {
                    libc_sprintf(vidcomic_menu_time_text_us, D_L01_001D91B0_004922A0, t / 3600 % 60, t / 60 % 60, t / 6 % 10);
                }
                gui_element_set_text(0x110025, vidcomic_menu_time_text_us);
                gui_element_set_visible(0x11002C, 0);
                gui_element_set_visible(0x110024, 1);
                gui_element_set_visible(0x110025, 1);
                gui_element_set_visible(0x110026, 1);
                gui_element_set_visible(0x110027, 1);
                gui_element_set_visible(0x110028, 1);
                gui_element_set_visible(0x110029, 1);
                gui_element_set_visible(0x11002A, 1);
                gui_element_set_visible(0x11002B, 1);
            } else {
                gui_element_set_text(0x11002C, func_0037DF98(0x14F7));
                gui_element_set_size(0x11002C, 1.0f, 1.0f);
                gui_element_set_visible(0x11002C, 1);
                gui_element_set_visible(0x110024, 0);
                gui_element_set_visible(0x110025, 0);
                gui_element_set_visible(0x110026, 0);
                gui_element_set_visible(0x110027, 0);
                gui_element_set_visible(0x110028, 0);
                gui_element_set_visible(0x110029, 0);
                gui_element_set_visible(0x11002A, 0);
                gui_element_set_visible(0x11002B, 0);
            }
        }
        if (*(s32 *)(hero_pad_us + 0x1C4) & 0x80) {
            D_L01_001D9104 = 1;
            func_0039FF28(4, 0, 0);
            gui_screen_set_next(pause_menu_exit_screen());
            func_L01_005120B8_004922A0(a0);
        }
        b2 = *(s32 *)(hero_pad_us + 0x1C4);
        if (b2 & 0x10) {
            func_0039FF28(4, 0, 0);
            gui_screen_set_next(pause_menu_exit_screen());
            func_L01_005120B8_004922A0(a0);
            return;
        }
        if (s5 != 0 && (b2 & 0x40)) {
            func_0039FF28(4, 0, 0);
            if (challenge_mode_active() != 0) {
                vidcomic_menu_popup_state_us = 1;
                return;
            }
            ops->f0(vidcomic_menu_selection_us);
            gui_screen_set_next(pause_menu_exit_screen());
            func_L01_005120B8_004922A0(a0);
            return;
        }
        gui_element_set_visible(0x11002D, 1);
        break;
    }
}
/* localdecomp:end func_L01_004922A0 */
