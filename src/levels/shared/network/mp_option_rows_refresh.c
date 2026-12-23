#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E7248 */
extern s32 pause_help_messages_row;
extern s32 D_L40_00243B7C;
extern u8 pause_help_messages_row_format[];
extern u8 D_L40_00243BF0[];
extern u8 mp_help_messages_enabled[];
extern u8 D_001A5816[];
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);
extern s32 gui_text_table_cell(void *, s32, s32);
extern s32 text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);

/* Rewrites the labels of the two on/off option rows of the current screen's menu, when they are
   shown (row index not negative): the first follows the help message setting `mp_help_messages_enabled`, the
   second D_001A5816. */
void mp_option_rows_refresh(void) {
    s32 context = 0;

    switch (gui_context_index()) {
    case 0:
        break;
    case 1:
        context = 1;
        break;
    case 2:
        context = 2;
        break;
    case 3:
        context = 3;
        break;
    }
    if (pause_help_messages_row >= 0) {
        u8 *cell_text = (u8 *)gui_text_table_cell((void *)list_widget_get(context), 0, pause_help_messages_row);
        u8 *format = pause_help_messages_row_format;
        s32 label_text = text_get(0x142);
        s32 option_text = text_get(0x18E);
        s32 state_text;
        if (mp_help_messages_enabled[0] != 0) {
            state_text = text_get(0x175);
        } else {
            state_text = text_get(0x176);
        }
        mp_sprintf(cell_text, format, label_text, option_text, state_text);
    }
    if (D_L40_00243B7C >= 0) {
        u8 *cell_text = (u8 *)gui_text_table_cell((void *)list_widget_get(context), 0, D_L40_00243B7C);
        u8 *format = D_L40_00243BF0;
        s32 label_text = text_get(0x148);
        s32 state_text;
        if (D_001A5816[0] != 0) {
            state_text = text_get(0x175);
        } else {
            state_text = text_get(0x176);
        }
        mp_sprintf(cell_text, format, label_text, state_text);
    }
}
/* localdecomp:end func_L39_005E7248 */
