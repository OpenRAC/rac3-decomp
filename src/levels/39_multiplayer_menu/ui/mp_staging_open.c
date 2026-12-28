#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_staging_open.h"
#include "structs/globals_network.h"
#include "structs/mp_widgets.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_menu_destroy(void *, s32);
void mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* localdecomp:start func_L39_006C0F38 */
typedef struct StagingScreen {
    u8 pad0[0x110];
    struct MpWidget *firstItem;
    struct MpWidget *map;
    struct MpWidget *mode;
    u8 pad11C[0x120 - 0x11C];
    struct MpWidget *start;
    u8 pad124[0x12C - 0x124];
    struct MpWidget *playerCountItem;
    struct MpWidget *columnTitle;
    u8 pad134[0x138 - 0x134];
    struct MpWidget *headerLeft;
    struct MpWidget *headerRight;
    struct MpWidget *headerEnd;
    struct MpWidget *upArrow;
    struct MpWidget *downArrow;
    struct MpWidget *grid[10][8];
    u8 pad28C[0x2A8 - 0x28C];
    u8 canStart;
    u8 pad2A9[0x2B5 - 0x2A9];
    u8 refreshInfo;
    u8 firstUpdate;
    u8 pad2B7;
    s32 pendingAction;
    u8 pad2BC[0x2C4 - 0x2BC];
    s32 clanTimer;
    u8 highlightLocal;
    u8 highlightGuest;
    u8 pad2CA[0x2F8 - 0x2CA];
    s32 maxPlayers;
    s32 playerCount;
} StagingScreen;

extern f32 mp_staging_name_text_offset;
extern f32 mp_staging_column_title_offset;
extern f32 mp_staging_header_left_offset;
extern f32 mp_staging_header_right_offset;
extern f32 mp_staging_header_end_offset;
extern u8 mp_staging_mode_initial_text[];
extern struct MpNetworkState mp_network_state;
extern void **mp_lobby_services;
extern void net_reset_player_slots(void);
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern s32 colour_lerp(s32, s32, f32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_panel_set_float(void *, f32);
extern s32 mp_staging_local_player(void *, s32, s32 *);
extern void mp_local_profile_reapply(s32);
extern void mp_staging_update_actions(void *);
extern void mp_staging_refresh_match(void *);
extern void mp_staging_fill_rows(void *);
extern s32 mp_clan_request_members(void *);
extern s32 mp_buddies_request(u8 *);
extern void music_play_random_mp(s32, s32, s32);

/*
 * Screen 33 (staging room). Set up team colors and player rows. Populate the match summary and
 * request clan and buddy lists.
 */
void mp_staging_open(StagingScreen *screen)
{
    s32 i;
    s32 j;
    s32 label;
    struct MpWidget **manager;

    net_reset_player_slots();
    mp_menu_slot_push(0x410000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xFF4));
    mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
    mp_menu_footer_centre_set(screen, text_get(0x1102), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0.5f, 0.163f, 0.825f, 0.05f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.287f, 0.248f, 0.4f, 0.104f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, 0.287f, 0.366f, 0.4f, 0.118f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 3, 0.704f, 0.31f, 0.42f, 0.23f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 4, 0.5f, 0.648f, 0.825f, 0.432f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 1, 0x332299DE, 0.287f, 0.365f, 0.048999995f, 0.38f);
    mp_menu_enter(screen);

    manager = screen->grid[9];
    for (i = 0; i < 8; i++) {
        manager[-72]->vtable->on_state_change(manager[-72], 0, 0);
        manager[-64]->vtable->on_state_change(manager[-64], 0, 0);
        manager[-56]->vtable->on_state_change(manager[-56], 0, 0);
        manager[-48]->vtable->on_state_change(manager[-48], 0, 0);
        manager[-40]->vtable->on_state_change(manager[-40], 0, 0);
        manager[-32]->vtable->on_state_change(manager[-32], 0, 0);
        manager[-16]->vtable->on_state_change(manager[-16], 0, 0);
        manager[-24]->vtable->on_state_change(manager[-24], 0, 0);
        manager[-8]->vtable->on_state_change(manager[-8], 0, 0);
        manager[0]->vtable->on_state_change(manager[0], 0, 0);
        manager[-72]->vtable->set_anchor(manager[-72], 1, 3);
        manager[-8]->vtable->set_anchor(manager[-8], 3, 3);
        manager[-72]->vtable->set_shrink_to_fit(manager[-72], 1, mp_staging_name_text_offset, 0.0f);
        manager[-8]->vtable->set_shrink_to_fit(manager[-8], 1, mp_staging_header_right_offset, 0.0f);
        manager[-72]->vtable->set_font_mode(manager[-72], 1);
        manager[-8]->vtable->set_font_mode(manager[-8], 1);
        manager[0]->vtable->set_colour(manager[0], colour_lerp(0x8066CCFF, 0x8000FF00, 0.5f));
        manager++;
    }
    screen->upArrow->vtable->on_state_change(screen->upArrow, 0, 0);
    screen->downArrow->vtable->on_state_change(screen->downArrow, 0, 0);
    screen->firstItem->vtable->on_state_change(screen->firstItem, 1, 0);
    screen->map->vtable->on_state_change(screen->map, 1, 0);
    screen->map->vtable->set_font_mode(screen->map, 1);
    screen->mode->vtable->on_state_change(screen->mode, 1, 0);
    screen->mode->vtable->set_font_mode(screen->mode, 1);
    screen->mode->vtable->set_name(screen->mode, mp_staging_mode_initial_text);
    screen->start->vtable->set_name(screen->start, (void *)text_get(0xFF9));
    screen->start->vtable->set_font_mode(screen->start, 0);
    mp_panel_set_float(screen->upArrow, -1.5707964f);
    mp_panel_set_float(screen->downArrow, -1.5707964f);
    screen->playerCountItem->vtable->set_anchor(screen->playerCountItem, 1, 3);
    screen->playerCountItem->vtable->on_state_change(screen->playerCountItem, 1, 0);
    screen->playerCountItem->vtable->set_font_mode(screen->playerCountItem, 1);
    screen->playerCountItem->vtable->set_shrink_to_fit(screen->playerCountItem, 1, mp_staging_name_text_offset, 0.0f);
    screen->columnTitle->vtable->on_state_change(screen->columnTitle, 1, 0);
    screen->columnTitle->vtable->set_font_mode(screen->columnTitle, 1);
    screen->columnTitle->vtable->set_shrink_to_fit(screen->columnTitle, 1, mp_staging_column_title_offset * 5.0f, 0.0f);
    screen->headerLeft->vtable->on_state_change(screen->headerLeft, 1, 0);
    screen->headerLeft->vtable->set_font_mode(screen->headerLeft, 1);
    screen->headerLeft->vtable->set_shrink_to_fit(screen->headerLeft, 1, mp_staging_header_left_offset, 0.0f);
    screen->headerRight->vtable->on_state_change(screen->headerRight, 1, 0);
    screen->headerRight->vtable->set_font_mode(screen->headerRight, 1);
    screen->headerRight->vtable->set_shrink_to_fit(screen->headerRight, 1, mp_staging_header_right_offset, 0.0f);
    screen->headerEnd->vtable->on_state_change(screen->headerEnd, 1, 0);
    screen->headerEnd->vtable->set_font_mode(screen->headerEnd, 1);
    screen->headerEnd->vtable->set_shrink_to_fit(screen->headerEnd, 1, mp_staging_header_end_offset, 0.0f);

    screen->firstUpdate = 1;
    screen->refreshInfo = 1;
    screen->pendingAction = 0;
    screen->canStart = 0;
    screen->maxPlayers = mp_network_state.max_players;
    screen->highlightLocal = 0;
    screen->highlightGuest = 0;
    screen->clanTimer = 500;
    screen->playerCount = 1;

    for (j = 0; j < 8; j++) {
        if (mp_staging_local_player(screen, j, &label)) {
            mp_local_profile_reapply(label);
        }
    }
    mp_staging_update_actions(screen);
    mp_staging_refresh_match(screen);
    mp_staging_fill_rows(screen);
    if (*(s32 *)mp_lobby_services[0xE] >= 0) {
        mp_clan_request_members(mp_lobby_services[0xE]);
    }
    mp_buddies_request(mp_lobby_services[0xD]);
    music_play_random_mp(1, 1, 0x400);
}
/* localdecomp:end func_L39_006C0F38 */
