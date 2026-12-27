#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/globals_movie.h"

extern MpOptionRow D_001D8390_sda_005E31F8[] __attribute__((section(".sdata")));
extern s32 gui_context_index(void);

/* localdecomp:start func_L39_005E31F8 */


extern struct MpPlayerSettings mp_player_settings_us[];
extern s32 video_mode_flag_mp_us;
extern s32 D_001D835C_sda;
__asm__(".extern D_001D835C_sda, 4");
__asm__(".extern D_001D8390_sda_005E31F8, 8");
extern char D_L39_00243C78[];
extern char D_L39_00243C80[];
extern char D_L39_00243C88[];
extern char D_L39_00243C90[];
extern void *list_widget_get_us(s32);
extern char *gui_text_table_cell(void *, s32, s32);
extern char *text_get_us(s32);
extern int mp_sprintf_us(char *, char *, ...);

/* Writes the label and current value of every option row into the current player's list widget.
   */
void mp_options_refresh_texts_us(void) {
    s32 sel = 0;
    s32 i = 0;
    char *c;
    char *p;
    char *p2;

    s32 m;
    m = gui_context_index();
    switch (m) {
    case 0:
        sel = 0;
        break;
    case 1:
        sel = 1;
        break;
    case 2:
        sel = 2;
        break;
    case 3:
        sel = 3;
        break;
    }
    for (i = 0; i < D_001D835C_sda; i++) {
        switch (D_001D8390_sda_005E31F8[i].state) {
        case 0x146: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C78, text_get_us(0x146));
            p = D_L39_00243C80;
            b = gui_text_table_cell(list_widget_get_us(sel), 1, i);
            if (mp_player_settings_us->audio_mode != 0) {
                c = text_get_us(0x237);
            } else {
                c = text_get_us(0x236);
            }
            mp_sprintf_us(b, p, c);
            break;
        }
        case 0x148: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C78, text_get_us(0x148));
            p = D_L39_00243C80;
            b = gui_text_table_cell(list_widget_get_us(sel), 1, i);
            if (mp_player_settings_us->unk_06[0] != 0) {
                c = text_get_us(0x175);
            } else {
                c = text_get_us(0x176);
            }
            mp_sprintf_us(b, p, c);
            break;
        }
        case 0x234: {
            char *a;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C78, text_get_us(0x234));
            mp_sprintf_us(gui_text_table_cell(list_widget_get_us(sel), 1, i), D_L39_00243C88);
            break;
        }
        case 0x233: {
            char *a;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C78, text_get_us(0x233));
            mp_sprintf_us(gui_text_table_cell(list_widget_get_us(sel), 1, i), D_L39_00243C88);
            break;
        }
        case 0x508: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C78, text_get_us(0x508));
            p = D_L39_00243C80;
            b = gui_text_table_cell(list_widget_get_us(sel), 1, i);
            if (mp_player_settings_us->widescreen != 0) {
                c = text_get_us(0x175);
            } else {
                c = text_get_us(0x176);
            }
            mp_sprintf_us(b, p, c);
            break;
        }
        case 0x509: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C78, text_get_us(0x509));
            p = D_L39_00243C80;
            b = gui_text_table_cell(list_widget_get_us(sel), 1, i);
            if (video_mode_flag_mp_us != 0) {
                c = text_get_us(0x175);
            } else {
                c = text_get_us(0x176);
            }
            mp_sprintf_us(b, p, c);
            break;
        }
        case 0x18E: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C90, text_get_us(0x142), text_get_us(0x18E));
            p2 = D_L39_00243C80;
            b = gui_text_table_cell(list_widget_get_us(sel), 1, i);
            if (mp_player_settings_us->flag != 0) {
                c = text_get_us(0x175);
            } else {
                c = text_get_us(0x176);
            }
            mp_sprintf_us(b, p2, c);
            break;
        }
        case 0x18D: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get_us(sel), 0, i);
            mp_sprintf_us(a, D_L39_00243C90, text_get_us(0x142), text_get_us(0x18D));
            p2 = D_L39_00243C80;
            b = gui_text_table_cell(list_widget_get_us(sel), 1, i);
            if (mp_player_settings_us->unk_04[0] != 0) {
                c = text_get_us(0x175);
            } else {
                c = text_get_us(0x176);
            }
            mp_sprintf_us(b, p2, c);
            break;
        }
        }
    }
}
/* localdecomp:end func_L39_005E31F8 */
