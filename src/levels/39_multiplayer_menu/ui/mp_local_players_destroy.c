#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006AD978 */
extern u8 mp_local_players_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_local_players_destroy: (screen, flags) Restore the local staging method table and call the
 * base destructor with the supplied flags. */
void mp_local_players_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_local_players_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006AD978 */

/* localdecomp:start func_L39_006AD9A0 */
typedef struct LocalPlayersWidget LocalPlayersWidget;
typedef struct LocalPlayersWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(LocalPlayersWidget *, s32, s32);
    u8 pad20[4];
    void (*setText)(LocalPlayersWidget *, s32);
    u8 pad28[0x18];
    void (*setFont)(LocalPlayersWidget *, s32);
    void (*setTextOffset)(LocalPlayersWidget *, s32, f32, f32);
    void (*setAlignment)(LocalPlayersWidget *, s32, s32);
    u8 pad4C[0x90];
    s32 (*setImage)(LocalPlayersWidget *, s32);
} LocalPlayersWidgetMethods;
struct LocalPlayersWidget {
    u8 pad[0x60];
    LocalPlayersWidgetMethods *methods;
};
typedef struct LocalPlayersScreen {
    u8 pad0[0x110];
    LocalPlayersWidget *firstItem;
    LocalPlayersWidget *item1;
    LocalPlayersWidget *item2;
    u8 pad11C[4];
    LocalPlayersWidget *item4;
    LocalPlayersWidget *item5;
    LocalPlayersWidget *item6;
    LocalPlayersWidget *item7;
    LocalPlayersWidget *grid[4][4];
    u8 pad170[0x138];
    s32 padPorts[4];
    s32 playersByPort[8];
    u8 active[4];
    char playerNames[4][32];
    s32 skins[4];
    s32 teams[4];
    s32 profiles[4];
    u8 pad38C_[0];
    s32 skinCount;
    s32 teamCount;
} LocalPlayersScreen;
typedef struct LocalPlayersLevelData {
    u8 pad[0x17C];
    s16 level;
    u8 pad17E[2];
    s32 mode;
    u8 pad184[0x19];
    s8 teamPlay;
} LocalPlayersLevelData;
typedef struct LocalPlayersLabelsRef { s32 labels[10]; } LocalPlayersLabelsRef;
typedef union LocalPlayersNamesData { char buf[0x50]; LocalPlayersLabelsRef names; } LocalPlayersNamesData;

typedef struct LocalPlayersWordsRef { s32 words[4]; } LocalPlayersWordsRef;
extern LocalPlayersWordsRef mp_match_rules __attribute__((section(".sdata")));
__asm__(".extern D_L39_00241640, 16");
extern LocalPlayersLevelData *mp_match_settings_ptr;
extern f32 D_001DD3F4_sda;
extern f32 D_001DD3F8_sda;
extern f32 D_001DD3FC_sda;
extern f32 D_001DD400_sda;
extern f32 D_001DD404_sda;
extern f32 D_001DD408_sda;
extern f32 D_001DD40C_sda;
extern f32 D_001DD410_sda;
extern f32 D_001DD414_sda;
extern f32 D_001DD418_sda;
extern f32 D_001DD41C_sda;
extern f32 D_001DD420_sda;
extern f32 D_001DD424_sda;
extern f32 D_001DD428_sda;
extern f32 D_001DD42C_sda;
extern f32 D_001DD430_sda;
extern f32 D_001DD434_sda;
extern f32 D_001DD438_sda;
extern f32 D_001DD43C_sda;
extern f32 D_001DD440_sda;
extern f32 D_001DD444_sda;
extern f32 D_001DD44C_sda;
extern f32 D_L39_00248B74[] __attribute__((section(".sdata")));
extern f32 D_L39_00248B78[] __attribute__((section(".sdata")));
extern f32 D_001DD460_sda;
extern char mp_local_players_footer_text[];
extern char D_L39_00248B98[];
extern char D_L39_00248BA0[];
extern char D_L39_00248BA8[];
extern char mp_local_player_name_format[];
extern char mp_current_game_name[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(LocalPlayersScreen *, s32);
extern void mp_menu_set_footer_left(LocalPlayersScreen *, s32);
extern void mp_menu_footer_centre_set(LocalPlayersScreen *, char *, u32, f32, f32);
extern void mp_menu_set_footer_right(LocalPlayersScreen *, s32);
extern void mp_menu_scroll_arrow_set(LocalPlayersScreen *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(LocalPlayersScreen *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(LocalPlayersScreen *);
extern s32 mp_sprintf(char *, const char *, ...);
extern void fast_mem_zero(char *, s32);
extern void mp_strncpy(char *, s32, s32);
extern void mp_local_players_load_profiles(LocalPlayersScreen *, s32, s32);
extern void mp_local_players_enable_start(u8 *);
extern void music_play_random_mp(s32, s32, s32);

/* label_006AD9A0: (slot, fmt, id) Format a localized label in the buffer and install it on the
 * widget. */
static __inline__ void label_006AD9A0(LocalPlayersWidget **slot, char *fmt, s32 id) {
    char buffer[0x50];
    mp_sprintf(buffer, fmt, text_get(id));
    (*slot)->methods->setText(*slot, (s32)buffer);
}

/* mp_local_players_open: (screen) Screen 23 (local staging). Show the map and mode and prepare
 * the four local slots. Allow eight team choices for Deathmatch, two otherwise. */
void mp_local_players_open(LocalPlayersScreen *screen) {
    s32 caption;
    f32 spacing;
    s32 i;
    s32 j;
    s32 slot;
    LocalPlayersWidget **column;

    mp_menu_slot_push(0x410000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xFF4));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_footer_centre_set(screen, mp_local_players_footer_text, 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0x332299DE, D_001DD3F4_sda, D_001DD3F8_sda, D_001DD3FC_sda, D_001DD400_sda);
    mp_menu_scroll_arrow_set(screen, 1, 0x332299DE, D_001DD404_sda, D_001DD408_sda, D_001DD40C_sda, D_001DD410_sda);
    mp_menu_scroll_arrow_set(screen, 2, 0x332299DE, D_001DD414_sda, D_001DD418_sda, D_001DD41C_sda, D_001DD420_sda);
    mp_menu_scroll_arrow_set(screen, 3, 0x332299DE, D_001DD424_sda, D_001DD428_sda, D_001DD42C_sda, D_001DD430_sda);
    mp_menu_scroll_arrow_set(screen, 4, 0x332299DE, D_001DD434_sda, D_001DD438_sda, D_001DD43C_sda, D_001DD440_sda);
    spacing = D_001DD440_sda - D_001DD444_sda;
    mp_menu_row_bars_set(screen, 1, 4, 0x332299DE, D_001DD434_sda,
                      D_001DD438_sda + spacing * -1.5f / 5.0f + D_001DD44C_sda,
                      (D_001DD438_sda + -spacing / 5.0f) - (D_001DD438_sda + spacing * -2.0f / 5.0f),
                      D_001DD43C_sda - (D_001DD444_sda + D_001DD444_sda));
    mp_menu_enter(screen);

    label_006AD9A0(&screen->item5, D_L39_00248B98, 0x1332);
    label_006AD9A0(&screen->item6, D_L39_00248BA0, 0x1631);
    label_006AD9A0(&screen->item7, D_L39_00248BA8, 0x1632);

    for (column = screen->grid[3], j = 0; j < 4; j++, column++) {
        column[-12]->methods->setState(column[-12], 0, 0);
        column[-4]->methods->setState(column[-4], 0, 0);
        column[-8]->methods->setState(column[-8], 0, 0);
        column[0]->methods->setState(column[0], 0, 0);
        column[-12]->methods->setAlignment(column[-12], 1, 3);
        column[0]->methods->setAlignment(column[0], 3, 3);
        column[-12]->methods->setTextOffset(column[-12], 1, D_001DD460_sda, 0.0f);
        column[0]->methods->setTextOffset(column[0], 1, D_L39_00248B78[0], 0.0f);
        column[-12]->methods->setFont(column[-12], 1);
        column[0]->methods->setFont(column[0], 1);
    }

    screen->item4->methods->setImage(screen->item4, mp_match_settings_ptr->level % 10 + 0x25);
    screen->firstItem->methods->setState(screen->firstItem, 1, 0);
    screen->item1->methods->setState(screen->item1, 1, 0);
    screen->item1->methods->setFont(screen->item1, 1);
    screen->item2->methods->setState(screen->item2, 1, 0);
    screen->item2->methods->setFont(screen->item2, 1);
    screen->item5->methods->setAlignment(screen->item5, 1, 3);
    screen->item5->methods->setState(screen->item5, 1, 0);
    screen->item5->methods->setFont(screen->item5, 1);
    screen->item5->methods->setTextOffset(screen->item5, 1, D_001DD460_sda, 0.0f);
    screen->item6->methods->setState(screen->item6, 1, 0);
    screen->item6->methods->setFont(screen->item6, 1);
    screen->item6->methods->setTextOffset(screen->item6, 1, D_L39_00248B74[0], 0.0f);
    screen->item7->methods->setState(screen->item7, 1, 0);
    screen->item7->methods->setFont(screen->item7, 1);
    screen->item7->methods->setTextOffset(screen->item7, 1, D_L39_00248B78[0], 0.0f);

    {
    LocalPlayersLabelsRef names = {{
        text_get(0xBB1), text_get(0xBB2), text_get(0xDA),
        text_get(0xBB4), text_get(0xD8), text_get(0xD4),
        text_get(0x18C4), text_get(0x18C5), text_get(0x18C6),
        text_get(0x18C7)
    }};
    caption = names.labels[mp_match_settings_ptr->level % 10];
    screen->item1->methods->setText(screen->item1, caption);
    }

    caption = text_get(0x1328);
    switch (mp_match_rules.words[0]) {
    case 0: caption = text_get(0x1024); break;
    case 1: caption = text_get(0x10E2); break;
    case 2: caption = text_get(0x1026); break;
    }
    screen->item2->methods->setText(screen->item2, caption);
    screen->firstItem->methods->setText(screen->firstItem, text_get(0xF58));
    fast_mem_zero(mp_current_game_name, 0x40);
    mp_strncpy(mp_current_game_name, text_get(0xF58), 0x10);

    for (i = 0; i < 4; i++) {
        screen->active[i] = 0;
        mp_sprintf(screen->playerNames[i], mp_local_player_name_format, text_get(0x1424), i + 1);
        screen->skins[i] = 0;
        if (mp_match_settings_ptr->mode == 2 && mp_match_settings_ptr->teamPlay == 0) {
            screen->teams[i] = i;
        } else {
            screen->teams[i] = i % 2;
        }
        screen->padPorts[i] = -1;
        screen->profiles[i] = -1;
    }
    for (slot = 7; slot >= 0; slot--) {
        screen->playersByPort[slot] = -1;
    }
    screen->padPorts[0] = 0;
    screen->active[0] = 1;
    screen->playersByPort[0] = 0;
    if (mp_match_settings_ptr->mode == 2) {
        screen->teamCount = 8;
    } else {
        screen->teamCount = 2;
    }
    screen->skinCount = 0x16;
    mp_local_players_load_profiles(screen, 1, -1);
    mp_local_players_enable_start((u8 *)screen);
    music_play_random_mp(1, 1, 0x400);
}
/* localdecomp:end func_L39_006AD9A0 */

/* localdecomp:start func_L39_006AE208 */
extern void mp_menu_close(void *);
extern void mp_local_players_close(void *);

extern void mp_menu_slot_pop();
/* mp_local_players_close: (screen) Pop the GUI slot and close the local staging widgets. */
void mp_local_players_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006AE208 */

/* localdecomp:start func_L39_006AE238 */
typedef struct LocalPlayersWidgetMethods8 {
    u8 pad[0x30];
    void (*getPosition)(void *, s32 *, f32 *);
} LocalPlayersWidgetMethods8;
typedef struct LocalPlayersKindData {
    s32 kind;
    s32 type;
} LocalPlayersKindData;
typedef struct LocalPlayersWidget10 {
    u8 pad[0x60];
    LocalPlayersWidgetMethods8 *methods;
} LocalPlayersWidget10;
typedef struct LocalPlayersScreen11 {
    u8 pad[0x110];
    LocalPlayersWidget10 *items[4];
    u8 pad120[0x170];
    s32 focus;
} LocalPlayersScreen11;
extern void mp_local_players_enable_start(u8 *);
extern void mp_local_players_refresh_rows(void *);
extern void mp_local_players_start(void *);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_local_players_leave(void *, s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_local_players_poll_pads(void *);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern f32 D_001DD414_sda;
extern f32 D_001DD41C_sda;
extern f32 D_001DD444_sda;
extern f32 D_001DD474_sda;
extern f32 D_001DD478_sda;

/* mp_local_players_input: (screen, event) Refresh the slots, start the local game or ask to
 * leave. Poll individual controllers between commands. Return 1 for a handled event, 0
 * otherwise. */
s32 mp_local_players_input(LocalPlayersScreen11 *screen, s32 event) {
    s32 x;
    f32 y;
    s32 first;
    s32 last;
    s32 i;
    s32 type;
    s32 arrows;
    LocalPlayersWidget10 *focus;

    mp_local_players_enable_start((u8 *)screen);
    mp_local_players_refresh_rows(screen);
    if (event == 7 && screen->focus == 3) {
        mp_local_players_start(screen);
        return 1;
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        mp_local_players_leave(screen, 0, 1, -1);
        return 1;
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    mp_local_players_poll_pads(screen);
    focus = screen->items[screen->focus];
    focus->methods->getPosition(focus, &x, &y);
    first = -1;
    last = -1;
    for (i = 3; i < 4; i++) {
        if ((type = ((LocalPlayersKindData *)screen->items[i])->type) == 3 || type == 4 || type == 5) {
            if (first == -1) {
                first = i;
            }
            last = i;
        }
    }
    arrows = screen->focus != first;
    if (screen->focus != last) {
        arrows |= 2;
    }
    mp_menu_highlight_set(screen, arrows, 3, 3, D_001DD414_sda, y, D_001DD41C_sda - D_001DD444_sda, D_001DD474_sda, D_001DD478_sda, 1.0f);
    return 0;
}
/* localdecomp:end func_L39_006AE238 */
