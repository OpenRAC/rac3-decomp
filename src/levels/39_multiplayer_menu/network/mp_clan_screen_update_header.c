#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_screen_update_header.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* declared by functions of L39_00694418.c, which this file was cut from */
extern void *text_get(s32);

/* localdecomp:start func_L39_00694C70 */
typedef struct MpClanHeaderWidget MpClanHeaderWidget;
typedef struct {
    u8 pad0[0x124];
    MpClanHeaderWidget *unk_124;
    MpClanHeaderWidget *unk_128;
    MpClanHeaderWidget *f12c;
    u8 pad1[4];
    MpClanHeaderWidget *unk_134;
    u8 pad2[0x3CC - 0x138];
    s32 refresh_frames;
} MpClanHeaderScreen;
extern struct MpLobbyContext *mp_lobby_context;
extern char mp_clan_stats_pair_format[];
extern s32 timer_tick(void *);
extern s32 mp_clan_refresh(void *, s32);
extern void mp_menu_set_title(MpClanHeaderScreen *, s32 *);
extern s32 mp_clan_get_opponent(s32 *, s32 *, s32 *);
extern u8 *mp_clan_find_by_id(s32 *, s32, s32);
extern s32 mp_ladder_read_stats(s32, s32, s32, s32 *);
extern int mp_sprintf(char *, char *, ...);

/* Refreshes the header of the CLAN MEMBERS and CLAN STATS screen (screen 6) every 750 frames:
   sets the title to the clan's name, shows the name of the clan being challenged (text 0x1328
   when there is none) and writes two pairs of clan statistics, probably wins and losses. */
void mp_clan_screen_update_header(MpClanHeaderScreen *menu)
{
    s32 *clan = (s32 *)mp_lobby_context->clan;
    s32 opponent_clan_id;
    s32 opponent_leader_id;
    s32 stats[100];
    char stats_text[16];

    timer_tick(&menu->refresh_frames);
    if (menu->refresh_frames > 0) {
        return;
    }
    mp_clan_refresh(clan, 0);
    menu->refresh_frames = 750;
    mp_menu_set_title(menu, clan + 1);
    if (mp_clan_get_opponent(clan, &opponent_clan_id, &opponent_leader_id)) {
        u8 *opponent = mp_clan_find_by_id(clan, opponent_leader_id, opponent_clan_id);
        if (opponent) {
            menu->f12c->vt->text(menu->f12c, (opponent + 0x20));
            menu->unk_134->vt->set(menu->unk_134, 3, 0);
        } else {
            mp_lobby_context->first_error = 0;
            menu->f12c->vt->text(menu->f12c, text_get(0x1328));
            menu->unk_134->vt->set(menu->unk_134, 2, 0);
        }
    } else {
        menu->unk_134->vt->set(menu->unk_134, 2, 0);
        menu->f12c->vt->text(menu->f12c, text_get(0x1328));
    }
    if (mp_ladder_read_stats((s32)mp_lobby_context->ladder, *clan, 1, stats)) {
        mp_sprintf(stats_text, mp_clan_stats_pair_format, stats[2], stats[3]);
        menu->unk_124->vt->text(menu->unk_124, stats_text);
        mp_sprintf(stats_text, mp_clan_stats_pair_format, stats[0], stats[1]);
        menu->unk_128->vt->text(menu->unk_128, stats_text);
    } else {
        menu->unk_124->vt->clear(menu->unk_124);
        menu->unk_128->vt->clear(menu->unk_128);
    }
}
/* localdecomp:end func_L39_00694C70 */

LINKER_REMNANT("asm/levels", func_L39_00694E60);

/* localdecomp:start func_L39_00694E78 */
/*
 * mp_clan_message_screen_init: Constructor of the CLAN MESSAGE screen (screen 7, vtable
 * `mp_clan_message_screen_vtable`). Runs the menu base constructor, sets the vtable and arena and builds its
 * items (a heading, the message text and the buttons, text 0x1010) into widgets through
 * mp_menu_build_items.
 */
typedef struct {
    s32 unk_00;
    char pad4[0x44];
    u8 unk_48;
    char pad49[3];
    s32 unk_4C;
} MpClanMessageHeadingItem;
typedef struct {
    s32 unk_00;
    char pad4[0x44];
    char unk_48[0x400];
    char pad448[8];
} MpClanMessageTextItem;
typedef struct {
    s32 unk_00;
    char pad4[0x34];
    s32 unk_38;
    s32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    MpClanMessageHeadingItem *heading;
    MpClanMessageTextItem *message_box;
    char pad58[0x1D0 - 0x58];
} MpClanMessagePageItem;

extern u8 mp_clan_message_screen_vtable[];
extern u8 D_L39_00247F58[];
extern u8 D_L39_00247F60[];
void *mp_menu_init(void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void *text_get(s32);
void mp_strncpy(char *, char *, s32);
void mp_menu_build_items(void *, MpClanMessagePageItem *);

static __inline__ void item_00694E78(struct MpMenuItemRecord *it, s32 name, f32 x, f32 y, f32 w, f32 h)
{
    it->item = 0;
    mp_menu_item_init((u8 *)it, name, x, y, w, h);
}

static __inline__ void label_00694E78(MpClanMessageHeadingItem *it, s32 name, f32 x, f32 y, f32 w, f32 h, s32 n)
{
    item_00694E78(it, name, x, y, w, h);
    it->unk_00 = 4;
    it->unk_4C = n;
    it->unk_48 = 0;
}

static __inline__ void text_00694E78(MpClanMessageTextItem *it, s32 name, f32 x, f32 y, f32 w, f32 h, char *str)
{
    item_00694E78(it, name, x, y, w, h);
    it->unk_00 = 9;
    if (str == 0) {
        it->unk_48[0] = 0;
    } else {
        mp_strncpy(it->unk_48, str, 0x3FF);
        it->unk_48[0x3FF] = 0;
    }
}

/* Builds the screen with the clan's message. */
void *mp_clan_message_screen_init(struct MpStatsScreen *menu)
{
    MpClanMessageHeadingItem heading;
    MpClanMessageTextItem message_box;
    MpClanMessagePageItem page;
    MpClanMessagePageItem *page_ptr;

    mp_menu_init(menu);
    menu->unk_60 = mp_clan_message_screen_vtable;
    menu->unk_2A4 = menu->unk_2BC;
    label_00694E78(&heading, (s32)D_L39_00247F58, 0.5f, 0.27f, 0.8f, 0.25f, 0x24);
    text_00694E78(&message_box, (s32)D_L39_00247F60, 0.5f, 0.635f, 0.78f, 0.41f, text_get(0x1010));
    page_ptr = &page;
    item_00694E78(page_ptr, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page_ptr->unk_48 = 0x2E;
    page.unk_4C = 0;
    page.unk_38 = 0;
    page.unk_3C = 0;
    page_ptr->unk_40 = 1.0f;
    page_ptr->unk_44 = 1.0f;
    page.message_box = &message_box;
    page.unk_4C = 2;
    page.heading = &heading;
    mp_menu_build_items(menu, page_ptr);
    return menu;
}
/* localdecomp:end func_L39_00694E78 */

LINKER_REMNANT("asm/levels", func_L39_00694FF8);
