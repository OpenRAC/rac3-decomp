#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C7C40 */
void mp_menu_select_item(s32, s32, s32);
typedef struct StatsWidget StatsWidget;
typedef struct StatsWidgetMethods {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ void (*setState)(StatsWidget *, s32, s32);
} StatsWidgetMethods;
struct StatsWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ StatsWidgetMethods *methods;
};
typedef struct StatsScreen {
    /* 0x000 */ u8 pad[0x110];
    /* 0x110 */ StatsWidget *items[0x296];
    /* 0xB68 */ s32 selectedRow;
} StatsScreen;

/* Save the selected row and highlight its name and value together. */
void mp_stats_select_row(StatsScreen *screen, s32 row) {
    s32 i;

    screen->selectedRow = row;
    mp_menu_select_item((s32)screen, row + 0xF, 0);
    screen->items[row + 0x19]->methods->setState(screen->items[row + 0x19], 4, 0);
    for (i = 0; i < 10; i++) {
        if (i != row) {
            screen->items[i + 0x19]->methods->setState(screen->items[i + 0x19], 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006C7C40 */

/* localdecomp:start func_L39_006C7CE8 */
s32 mp_stats_has_row_focus(struct MpStatsScreen *arg0);

/* Return the focused name row or the saved selection when focus is elsewhere. */
s32 mp_stats_current_row(struct MpStatsScreen *screen) {
    if (mp_stats_has_row_focus(screen) != 0) {
        screen->unk_B68 = screen->unk_290 - 0xF;
    }
    return screen->unk_B68;
}
/* localdecomp:end func_L39_006C7CE8 */

/* localdecomp:start func_L39_006C7D28 */
typedef struct {
    u8 pad[0x14C];
    s32 *names[10];
    s32 *scores[10];
} StatsNamesData;
typedef void (*FnVt_006C7D28)(void *, void *);
extern u8 mp_stats_blank_cell[];
s32 mp_strlen(s32);
void text_from_utf8_n(s32 *, s32, s32);

/*
 * Fill ten cells and clear spare rows. Column 0 decodes player or clan names. Other columns use
 * formatted scores.
 */
void mp_stats_fill_column(struct MpStatsScreen *screen, s32 column, s32 count, s32 *strings) {
    StatsNamesData *grid = (StatsNamesData *)screen;
    s32 decoded[16];
    s32 i;
    s32 *cell;

    for (i = 0; i < 10; i++) {
        if (i < count) {
            if (column == 0) {
                text_from_utf8_n(decoded, strings[i], mp_strlen(strings[i]));
                cell = grid->names[i];
                ((FnVt_006C7D28)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_24))(cell, decoded);
            } else {
                cell = grid->scores[i];
                ((FnVt_006C7D28)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_24))(cell, (void *)strings[i]);
            }
        } else if (column == 0) {
            cell = grid->names[i];
            ((FnVt_006C7D28)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_24))(cell, mp_stats_blank_cell);
        } else {
            cell = grid->scores[i];
            ((FnVt_006C7D28)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_24))(cell, mp_stats_blank_cell);
        }
    }
}
/* localdecomp:end func_L39_006C7D28 */

/* localdecomp:start func_L39_006C7E10 */
typedef struct StatsWidget6 StatsWidget6;
typedef struct StatsWidgetMethods5 {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 (*setText)(StatsWidget6 *, u8 *);
} StatsWidgetMethods5;
struct StatsWidget6 {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ StatsWidgetMethods5 *methods;
};
typedef struct StatsTable {
    /* 0x000 */ u8 pad[0x110];
    /* 0x110 */ StatsWidget6 *items[0x296];
} StatsTable;

/* Clear all ten names for column 0 or all ten scores otherwise. */
void mp_stats_clear_column(StatsTable *screen, s32 column) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (column == 0) {
            screen->items[i + 0xF]->methods->setText(screen->items[i + 0xF], mp_stats_blank_cell);
        } else {
            screen->items[i + 0x19]->methods->setText(screen->items[i + 0x19], mp_stats_blank_cell);
        }
    }
}
/* localdecomp:end func_L39_006C7E10 */

/* localdecomp:start func_L39_006C7E98 */
/* Hide both columns while choosing a category or stat. */
void mp_stats_hide_rows(u8 *screen) {
    s32 **scoreCell = (s32 **)(screen + 0x174);
    s32 i;

    for (i = 9; i >= 0; i--) {
        /* Each score widget follows its name widget by ten slots. */
        s32 *cell = scoreCell[-10];
        ((FnVt_006C7F08)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_1C))(cell, 0, 0);
        cell = *scoreCell;
        ((FnVt_006C7F08)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_1C))(cell, 0, 0);
        scoreCell++;
    }
}
/* localdecomp:end func_L39_006C7E98 */

/* localdecomp:start func_L39_006C7F08 */
/* Enable both columns for browsing results. */
void mp_stats_enable_rows(u8 *screen) {
    s32 **scoreCell = (s32 **)(screen + 0x174);
    s32 i;

    for (i = 9; i >= 0; i--) {
        s32 *cell = scoreCell[-10];
        ((FnVt_006C7F08)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_1C))(cell, 3, 0);
        cell = *scoreCell;
        ((FnVt_006C7F08)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_1C))(cell, 3, 0);
        scoreCell++;
    }
}
/* localdecomp:end func_L39_006C7F08 */

/* localdecomp:start func_L39_006C7F78 */
void mp_menu_select_item(s32, s32, s32);
/* Move focus to the saved name row. The first name is widget 15. */
void mp_stats_restore_focus(struct MpStatsScreen *screen) {
    mp_menu_select_item((s32) screen, (screen->unk_B68) + 0xF, 0);
}
/* localdecomp:end func_L39_006C7F78 */

/* localdecomp:start func_L39_006C7FA0 */
/* Set the widget state on every name and its paired score. */
void mp_stats_set_row_state(struct MpStatsScreen *screen, s32 state) {
    s32 **scoreCell = (s32 **)&screen->unk_14C[40];
    s32 i;

    for (i = 9; i >= 0; i--) {
        s32 *cell = scoreCell[-10];
        ((FnVt_006C7F08)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_1C))(cell, state, 0);
        cell = *scoreCell;
        ((FnVt_006C7F08)(((struct MpStatsEnableRowsVtable *)(s32)((struct MpWidget *)cell)->vtable)->unk_1C))(cell, state, 0);
        scoreCell++;
    }
}
/* localdecomp:end func_L39_006C7FA0 */

/* localdecomp:start func_L39_006C8020 */
/* Return 1 when focus is on a name widget (15 through 24), otherwise 0. */
s32 mp_stats_has_row_focus(struct MpStatsScreen *screen) {
    return (u32) ((screen->unk_290) - 0xF) < 0xAU;
}
/* localdecomp:end func_L39_006C8020 */

LINKER_REMNANT("asm/levels", func_L39_006C8030);
