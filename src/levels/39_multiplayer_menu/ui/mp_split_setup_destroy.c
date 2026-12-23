#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006AFF48 */
extern u8 mp_split_setup_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_split_setup_destroy: (screen, flags) Restore the split screen staging method table and
 * call the base destructor with the supplied flags. */
void mp_split_setup_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_split_setup_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006AFF48 */

/* localdecomp:start func_L39_006AFF70 */
extern f32 D_001DD62C_sda;
extern f32 D_001DD630_sda;
extern f32 D_001DD634_sda;
extern f32 D_001DD638_sda;
extern f32 D_001DD63C_sda;
extern f32 D_001DD640_sda;
extern f32 D_001DD644_sda;
extern f32 D_001DD648_sda;
extern f32 D_001DD64C_sda;
extern f32 D_001DD650_sda;
extern f32 D_001DD654_sda;
extern f32 D_001DD658_sda;
extern f32 D_001DD65C_sda;
extern f32 D_001DD660_sda;
extern f32 D_001DD664_sda;
extern f32 D_001DD668_sda;
extern f32 D_001DD66C_sda;
extern f32 D_001DD670_sda;
extern f32 D_001DD674_sda;
extern f32 D_001DD678_sda;
extern f32 D_001DD67C_sda;
extern f32 D_001DD680_sda;
extern f32 D_001DD684_sda;
extern f32 D_001DD688_sda;
extern f32 D_001DD68C_sda;
extern f32 D_001DD690_sda;
extern f32 D_001DD694_sda;
extern f32 D_001DD698_sda;
extern f32 D_001DD69C_sda;
extern f32 D_001DD6A0_sda;
extern f32 D_001DD584_sda;
extern f32 D_001DD588_sda;
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 mp_match_rules;
__asm__(".extern D_L39_00240628, 16");
extern u8 mp_split_setup_prompt_format[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void mp_menu_overlay_arrow_set(s32, s32, f32, f32, f32, f32, f32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_enter(void *);
extern s32 mp_sprintf(u8 *, u8 *, ...);

typedef struct SplitSetupLabelsRef {
    s32 labels[8];
} SplitSetupLabelsRef;

typedef struct SplitSetupWidget {
    u8 pad[0x60];
    void **methods;
} SplitSetupWidget;

typedef struct SplitSetupHeadingData {
    u8 pad[0x110];
    SplitSetupWidget *heading;
    u8 pad114[0x11C - 0x114];
    SplitSetupWidget *items[12];
} SplitSetupHeadingData;

/* mp_split_setup_open: (screen) Screen 22 (split screen staging). Lay out the local player
 * columns and activate the selectors for the current party size. */
void mp_split_setup_open(SplitSetupHeadingData *screen) {
    u8 caption[0x20];
    s32 playerCount;
    s32 i;

    mp_menu_slot_push(0x370000);
    mp_menu_frame_reset(0);
    if (*mp_local_player_count < 3) {
        mp_menu_overlay_arrow_set(0, 0x332299DE, D_001DD62C_sda, D_001DD630_sda, D_001DD634_sda, D_001DD638_sda, D_001DD63C_sda);
        mp_menu_overlay_arrow_set(1, 0x332299DE, D_001DD640_sda, D_001DD644_sda, D_001DD648_sda, D_001DD64C_sda, D_001DD650_sda);
    } else {
        mp_menu_overlay_arrow_set(0, 0x332299DE, D_001DD654_sda, D_001DD658_sda, D_001DD65C_sda, D_001DD660_sda, D_001DD664_sda);
        mp_menu_overlay_arrow_set(1, 0x332299DE, D_001DD668_sda, D_001DD66C_sda, D_001DD670_sda, D_001DD674_sda, D_001DD678_sda);
        mp_menu_overlay_arrow_set(2, 0x332299DE, D_001DD67C_sda, D_001DD680_sda, D_001DD684_sda, D_001DD688_sda, D_001DD68C_sda);
        mp_menu_overlay_arrow_set(3, 0x332299DE, D_001DD690_sda, D_001DD694_sda, D_001DD698_sda, D_001DD69C_sda, D_001DD6A0_sda);
    }
    mp_menu_set_title(screen, text_get(0xFF4));
    mp_sprintf(caption, mp_split_setup_prompt_format, text_get(0x1102));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_footer_centre_set(screen, (s32)caption, 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    {
        SplitSetupLabelsRef labels = { { text_get(0xF1A), text_get(0xF1B), text_get(0xF1C), text_get(0xF1D),
                                text_get(0xF1E), text_get(0xF1F), text_get(0xF20), text_get(0xF21) } };

        playerCount = 2;
        if (mp_match_rules == 2) {
            playerCount = 8;
        }
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[0]->methods[0x6C / 4])(screen->items[0], playerCount, &labels);
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[1]->methods[0x6C / 4])(screen->items[1], playerCount, &labels);
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[2]->methods[0x6C / 4])(screen->items[2], playerCount, &labels);
        ((s32 (*)(void *, s32, SplitSetupLabelsRef *))screen->items[3]->methods[0x6C / 4])(screen->items[3], playerCount, &labels);
    }
    mp_menu_enter(screen);
    for (i = 0; i < 4; i++) {
        ((s64 (*)(void *, s32, s32))screen->items[i]->methods[0x1C / 4])(screen->items[i], i < *mp_local_player_count ? 3 : 0, 0);
        ((s64 (*)(void *, s32, s32))screen->items[i + 4]->methods[0x1C / 4])(screen->items[i + 4], i < *mp_local_player_count ? 3 : 0, 0);
        ((s64 (*)(void *, s32, s32))screen->items[i + 8]->methods[0x1C / 4])(screen->items[i + 8], i < *mp_local_player_count ? 3 : 0, 0);
        ((void (*)(void *, s32, s32))screen->items[i]->methods[0x48 / 4])(screen->items[i], 1, 3);
        ((void (*)(void *, s32, s32))screen->items[i + 4]->methods[0x48 / 4])(screen->items[i + 4], 1, 3);
        ((void (*)(void *, s32, s32))screen->items[i + 8]->methods[0x48 / 4])(screen->items[i + 8], 1, 3);
        ((void (*)(void *, f32, f32))screen->items[i]->methods[0x38 / 4])(screen->items[i], 1.0f, D_001DD588_sda);
        ((void (*)(void *, f32, f32))screen->items[i + 4]->methods[0x38 / 4])(screen->items[i + 4], D_001DD584_sda, D_001DD588_sda);
        ((void (*)(void *, f32, f32))screen->items[i + 8]->methods[0x38 / 4])(screen->items[i + 8], D_001DD584_sda, D_001DD588_sda);
    }
    ((s64 (*)(void *, s32, s32))screen->heading->methods[0x1C / 4])(screen->heading, 1, 0);
}
/* localdecomp:end func_L39_006AFF70 */

/* localdecomp:start func_L39_006B03B8 */
extern void mp_menu_close(void *);
extern void mp_split_setup_close(void *);

extern void mp_menu_slot_pop();
/* mp_split_setup_close: (screen) Pop the GUI slot and close the split screen staging widgets. */
void mp_split_setup_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B03B8 */

/* localdecomp:start func_L39_006B03E8 */
extern f32 D_001DD5B0_sda;
extern f32 D_001DD5B4_sda;
extern f32 D_001DD5B8_sda;
extern f32 D_001DD5BC_sda;
extern f32 D_001DD5C0_sda;
extern f32 D_001DD60C_sda;
extern f32 D_001DD610_sda;
extern f32 D_001DD614_sda;
extern f32 D_001DD618_sda;
extern f32 D_001DD61C_sda;
extern f32 D_001DD620_sda;
extern f32 D_001DD62C_sda;
extern f32 D_001DD630_sda;
extern f32 D_001DD634_sda;
extern f32 D_001DD638_sda;
extern f32 D_001DD63C_sda;
extern f32 D_001DD640_sda;
extern f32 D_001DD644_sda;
extern f32 D_001DD648_sda;
extern f32 D_001DD64C_sda;
extern f32 D_001DD650_sda;
extern f32 D_001DD654_sda;
extern f32 D_001DD658_sda;
extern f32 D_001DD65C_sda;
extern f32 D_001DD660_sda;
extern f32 D_001DD664_sda;
extern f32 D_001DD668_sda;
extern f32 D_001DD66C_sda;
extern f32 D_001DD670_sda;
extern f32 D_001DD674_sda;
extern f32 D_001DD678_sda;
extern f32 D_001DD67C_sda;
extern f32 D_001DD680_sda;
extern f32 D_001DD684_sda;
extern f32 D_001DD688_sda;
extern f32 D_001DD68C_sda;
extern f32 D_001DD690_sda;
extern f32 D_001DD694_sda;
extern f32 D_001DD698_sda;
extern f32 D_001DD69C_sda;
extern f32 D_001DD6A0_sda;
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern u8 *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern void mp_menu_overlay_arrow_set(s32, s32, f32, f32, f32, f32, f32);
extern void mp_menu_row_text_set(void *, s32, s32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_elements_free(void);
extern s32 net_connect_target(s32);
extern s32 net_join_session(void);
extern void level_request_mp(s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

typedef struct SplitSetupLevelData {
    u8 pad0[0x14];
    s32 level;
    u8 pad18[0x12C - 0x18];
    s32 ready;
    u8 pad130[0x148 - 0x130];
    s32 state;
    u8 pad14C[0x170 - 0x14C];
    s32 offline;
    s32 gameType;
    u8 pad178[0x6AD - 0x178];
    u8 flag;
} SplitSetupLevelData;
extern SplitSetupLevelData mp_network_state;

typedef struct SplitSetupWidget5 {
    u8 pad[0x60];
    void **methods;
} SplitSetupWidget5;

typedef struct SplitSetupSkinsData {
    u8 pad[0xC0];
    s16 skins[8];
    s16 teams[8];
} SplitSetupSkinsData;

typedef struct SplitSetupTeamItemsData {
    u8 pad[0x11C];
    SplitSetupWidget5 *teamItems[4];
    SplitSetupWidget5 *skinItems[4];
} SplitSetupTeamItemsData;

typedef struct SplitSetupScreen {
    u8 pad[0x110];
    SplitSetupWidget5 *items[(0x290 - 0x110) / 4];
    s32 focus;
} SplitSetupScreen;

/* mp_split_setup_input: (screen, event) Copy the team and skin selections to the match slots on
 * Start and launch the local map. Return 1 for a handled event, 0 otherwise. */
s32 mp_split_setup_input(u8 *screen, s32 event) {
    f32 position[2];
    SplitSetupWidget5 *widget;
    s32 i;
    SplitSetupTeamItemsData *setup = (SplitSetupTeamItemsData *)screen;

    if (*mp_local_player_count < 3) {
    mp_menu_overlay_arrow_set(0, 0x332299DE, D_001DD62C_sda, D_001DD630_sda, D_001DD634_sda, D_001DD638_sda, D_001DD63C_sda);
    mp_menu_overlay_arrow_set(1, 0x332299DE, D_001DD640_sda, D_001DD644_sda, D_001DD648_sda, D_001DD64C_sda, D_001DD650_sda);
    } else {
    mp_menu_overlay_arrow_set(0, 0x332299DE, D_001DD654_sda, D_001DD658_sda, D_001DD65C_sda, D_001DD660_sda, D_001DD664_sda);
    mp_menu_overlay_arrow_set(1, 0x332299DE, D_001DD668_sda, D_001DD66C_sda, D_001DD670_sda, D_001DD674_sda, D_001DD678_sda);
    mp_menu_overlay_arrow_set(2, 0x332299DE, D_001DD67C_sda, D_001DD680_sda, D_001DD684_sda, D_001DD688_sda, D_001DD68C_sda);
    mp_menu_overlay_arrow_set(3, 0x332299DE, D_001DD690_sda, D_001DD694_sda, D_001DD698_sda, D_001DD69C_sda, D_001DD6A0_sda);
    }
    mp_menu_row_text_set(screen, 2, 0x331465B7, D_001DD5B0_sda, D_001DD5B4_sda, D_001DD5B8_sda, D_001DD5BC_sda);
    mp_menu_row_bars_set(screen, 0, 1, D_001DD5B0_sda, D_001DD5C0_sda, 0.0f, D_001DD5BC_sda, 0x332299DE);
    if (event == 7 && ((SplitSetupScreen *)screen)->focus == 2) {
        widget = (SplitSetupWidget5 *)screen;
        ((void (*)(void *))widget->methods[0xF0 / 4])(screen);
        mp_menu_elements_free();
        mp_network_state.offline = 1;
        mp_network_state.gameType = 1;
        mp_network_state.state = 0;
        mp_network_state.flag = 0;
        mp_network_state.ready = 1;
        net_connect_target(0);
        net_join_session();
        for (i = 0; i < *mp_local_player_count; i++) {
            widget = setup->skinItems[i];
            ((SplitSetupSkinsData *)mp_match_settings_ptr)->skins[i] = ((s32 (*)(void *))widget->methods[0x8C / 4])(widget);
            widget = setup->teamItems[i];
            ((SplitSetupSkinsData *)mp_match_settings_ptr)->teams[i] = ((s32 (*)(void *))widget->methods[0x8C / 4])(widget);
        }
        event = mp_network_state.level;
        if (*mp_local_player_count >= 2 && event <= 0x2D) {
            event += 10;
        }
        level_request_mp(event, 0);
        return 1;
    }
    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }
    widget = ((SplitSetupScreen *)screen)->items[((SplitSetupScreen *)screen)->focus];
    ((void (*)(void *, f32 *, f32 *))widget->methods[0x30 / 4])(widget, &position[0], &position[1]);
    mp_menu_highlight_set(screen, 0, 3, 3, D_001DD60C_sda + position[0], D_001DD610_sda + position[1], D_001DD614_sda, D_001DD618_sda, D_001DD61C_sda, D_001DD620_sda);
    return 0;
}
/* localdecomp:end func_L39_006B03E8 */
