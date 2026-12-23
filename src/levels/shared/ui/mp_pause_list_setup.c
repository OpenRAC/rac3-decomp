#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_pause_list_setup.h"

/* declared by functions of L39_005E6B08.c, which this file was cut from */
typedef struct { s32 f0; u8 f4; u8 pad5[3]; void (*f8)(void); s32 fC; } PauseListOption;
extern PauseListOption D_001D8478_sda[] __attribute__((section(".sdata")));
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);

/* localdecomp:start func_L39_005E6D80 */
typedef struct {
    s32 f0;
    void *cells;
    s32 f8;
    s32 fC;
    s32 visible_rows;
    s32 column_count;
    f32 f18;
    f32 top_y;
    f32 row_height;
    f32 a24[4];
    f32 a34[4];
    f32 a44[4];
} PauseListParams;

__asm__(".extern D_001D8478_sda, 4");
__asm__(".extern D_001D846C_sda, 4");
__asm__(".extern D_001D8468_sda, 4");
__asm__(".extern D_001D84BC_sda, 4");
__asm__(".extern D_001D84C0_sda, 4");
extern s32 D_001D846C_sda;
extern s32 pause_help_messages_row;
extern f32 D_001D84BC_sda;
extern f32 D_001D84C0_sda;
extern s32 *mp_local_player_count;
extern char mp_pause_option_format[];

/* Sets up the option list of the menu for one to four players: lays out the list and its
   highlight according to the number of local players and writes each option's text and enabled
   state into its row. */
void mp_pause_list_setup(void) {
    extern void *mp_text_buffer_get(s32);
    extern s32 list_widget_init(void *, void *);
    extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
    extern void list_widget_set_rect(void *, f32, f32, f32, f32);
    extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
    extern void list_widget_set_column_font(void *, s32, s32);
    extern char *gui_text_table_cell(void *, s32, s32);
    extern s32 text_get(s32);
    extern s32 mp_sprintf(char *, char *, ...);
    extern void list_l39_widget_set_row_state(void *, s32, s32);
    extern void list_widget_set_text_size(void *, s32, s32, f32, f32);
    PauseListParams params;
    s32 context = 0;
    s32 option_count = 0;
    s32 row = 0;
    s32 player;
    s32 option;
    s32 disabled;
    f32 list_x;
    f32 list_y;
    f32 list_width;
    f32 list_height;
    char *cell_text;

    switch (gui_context_index()) {
    case 0:
        context = 0;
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
    pause_help_messages_row = -1;
    D_001D846C_sda = -1;
    while (D_001D8478_sda[option_count].f0 > 0) {
        switch (D_001D8478_sda[option_count].f0) {
        case 0x18E:
            pause_help_messages_row = option_count;
            break;
        case 0x148:
            D_001D846C_sda = option_count;
            break;
        }
        option_count++;
    }
    player = gui_context_index();
    list_x = 0.500369f;
    list_y = 0.499706f;
    list_width = 0.814818f;
    list_height = 0.709469f;
    if (*mp_local_player_count >= 3) {
        list_y = 0.0f;
        list_width = 0.804818f;
        list_height = 10.0f;
        switch (player) {
        case 0:
        case 2:
            list_x = 0.5f;
            break;
        case 1:
        case 3:
            list_x = 1.5f;
            break;
        }
    } else if (*mp_local_player_count >= 2) {
        list_y = 0.0f;
        list_width = 0.804818f;
        list_height = 10.0f;
        switch (player) {
        case 0:
            list_x = 0.5f;
            break;
        case 1:
            list_x = 1.0f;
            break;
        }
    }
    D_001D84C0_sda = 0.139494f;
    params.f0 = 0x200;
    D_001D84BC_sda = 0.5f - (f32)(option_count - 1) * D_001D84C0_sda * 0.5f;
    params.cells = mp_text_buffer_get(player);
    params.visible_rows = option_count > 6 ? 6 : option_count;
    params.top_y = D_001D84BC_sda;
    params.row_height = D_001D84C0_sda;
    params.f8 = 0x14;
    params.fC = option_count;
    params.column_count = 1;
    params.f18 = 1.0f;
    params.a24[0] = 0.5f;
    params.a24[1] = 1.0f;
    params.a24[2] = 1.0f;
    params.a24[3] = 1.0f;
    params.a34[0] = 0.795206f;
    params.a34[1] = 0.0f;
    params.a34[2] = 0.0f;
    params.a34[3] = 0.0f;
    params.a44[0] = 0.0f;
    params.a44[1] = 0.0f;
    params.a44[2] = 0.0f;
    params.a44[3] = 0.0f;
    list_widget_init((void *)list_widget_get(context), &params);
    list_widget_set_highlight((void *)list_widget_get(context), list_x, list_width, 0.045f, 0.0425f, 0.35f, 0);
    list_widget_set_rect((void *)list_widget_get(context), list_x, list_y, list_width, list_height);
    list_widget_set_panel_style((void *)list_widget_get(context), 1, 0.033f, 0.00666f, 0.03f);
    list_widget_set_column_font((void *)list_widget_get(context), 0, 1);
    for (option = 0; option < option_count; option++) {
        cell_text = gui_text_table_cell((void *)list_widget_get(context), 0, row);
        mp_sprintf(cell_text, mp_pause_option_format, text_get(D_001D8478_sda[option].f0));
        disabled = D_001D8478_sda[option].f4 == 0;
        list_l39_widget_set_row_state((void *)list_widget_get(0), option, disabled);
        if (*mp_local_player_count >= 2) {
            list_widget_set_text_size((void *)list_widget_get(context), 0, row + 1, 1.0f, 2.0f);
        }
        list_widget_set_highlight((void *)list_widget_get(context), 0.5f, list_width, 0.09f, 0.0425f, 0.35f, 0);
        row++;
    }
}
/* localdecomp:end func_L39_005E6D80 */
