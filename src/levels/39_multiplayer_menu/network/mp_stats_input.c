#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_stats_input.h"

/* declared by functions of L39_006C5B30.c, which this file was cut from */
typedef struct {
    s32 f0;
    s32 f4;
    s32 pad[2];
} MpStatDefinition;
extern MpStatDefinition mp_stats_definitions[][25];
extern u8 mp_stats_empty_text[];
extern void *text_get(s32);
extern s32 mp_sprintf(char *, char *, ...);

/* localdecomp:start func_L39_006C5CC8 */
typedef struct StatsWidget StatsWidget;
typedef struct StatsWidgetMethods {
    u8 pad0[0x1C];
    s32 (*setState)(StatsWidget *, s32, s32);
    u8 pad20[0x30 - 0x20];
    void (*getPosition)(StatsWidget *, f32 *, f32 *);
    u8 pad34[0x50 - 0x34];
    void (*setColor)(StatsWidget *, u32);
    u8 pad54[0x78 - 0x54];
    s32 (*choiceCount)(StatsWidget *);
    u8 pad7C[0x88 - 0x7C];
    void (*setSelection)(StatsWidget *, s32);
    s32 (*getSelection)(StatsWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*getRowPosition)(StatsWidget *, f32 *, f32 *);
    s32 (*getRowSize)(StatsWidget *, f32 *, f32 *);
    u8 padA4[0xC4 - 0xA4];
    s32 (*getEditText)(StatsWidget *);
} StatsWidgetMethods;
struct StatsWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x60 - 8];
    StatsWidgetMethods *methods;
};
typedef struct StatsScreen {
    u8 pad0[0x110];
    StatsWidget *items[35];
    u8 pad19C[0x290 - 0x19C];
    s32 focus;
    u8 pad294[0x2AC - 0x294];
    u8 requestPlayers;
    u8 pad2AD[0x2BC - 0x2AD];
    s32 accountIds[10];
    u8 pad2E4[0xB2C - 0x2E4];
    u8 requestClans;
    u8 padB2D[0xB38 - 0xB2D];
    s32 clanIds[10];
    u8 hasRows;
    u8 showScores;
    u8 padB62[0xB64 - 0xB62];
    s32 statIndex;
    u8 padB68[0xBA4 - 0xB68];
    s32 statId;
    s32 firstRank;
    s32 lastRank;
    u8 clanMode;
    u8 padBB1[0xD4C - 0xBB1];
    s32 tab;
    s32 lastTab;
} StatsScreen;
typedef struct { s32 sequence[6]; } StatsSequenceRef;
typedef struct {
    s32 clanId;
    u8 clanName[0x34 - 4];
    u8 isLeader;
} StatsClanIdData;
typedef struct {
    u8 pad0[0x1C];
    s32 clanId;
    s32 leaderId;
} StatsClanIdData7;
typedef struct {
    u8 pad0[0x40];
    s32 online;
} StatsOnlineData;
typedef struct {
    u8 pad0[0xE0];
    void *challengeScreen;
    u8 padE4[0x284 - 0xE4];
    s32 nextScreen;
} StatsMenuStack;
typedef struct {
    u8 pad0[0xD0];
    void *playerDetails;
} StatsPlayerDetailsData;
/* a one-byte truth value, kept in a byte register (not widened like a u8 local) */
typedef struct {
    u8 on;
} StatsData;
typedef struct {
    u8 pad0[0x38];
    StatsClanIdData *clans;
    u8 pad3C[0x48 - 0x3C];
    void *players;
    void *challenges;
} StatsClansData;

extern StatsSequenceRef mp_stats_unlock_sequence;
extern u8 mp_stats_button_prompt_format[];
extern u8 mp_stats_blank_prompt[];
extern u8 mp_stats_challenge_message_format[];
extern StatsMenuStack *mp_menu_manager;
__asm__(".extern D_L39_00247914, 16");
extern StatsClansData *mp_lobby_context;
__asm__(".extern D_L39_0024D760, 16");
extern s32 mp_stats_unlock_progress;
__asm__(".extern D_001DE0A0_sda, 4");
extern StatsPlayerDetailsData *mp_menu_manager_sda;
extern StatsClansData *mp_lobby_context_sda;
extern u8 D_001E1B90_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1B90_sda, 8");
extern u8 D_001E1BD0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1BD0_sda, 8");
extern u8 D_001E1C10_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001E1C10_sda, 8");
extern f32 D_001DDF58_sda;
__asm__(".extern D_001DDF58_sda, 4");
extern f32 D_001DDF60_sda;
__asm__(".extern D_001DDF60_sda, 4");
extern f32 D_001DDF68_sda;
__asm__(".extern D_001DDF68_sda, 4");
extern f32 D_001DDF78_sda;
__asm__(".extern D_001DDF78_sda, 4");
extern f32 D_001DDF7C_sda;
__asm__(".extern D_001DDF7C_sda, 4");
extern f32 D_001DDF80_sda;
__asm__(".extern D_001DDF80_sda, 4");
extern f32 D_001DDF84_sda;
__asm__(".extern D_001DDF84_sda, 4");
extern f32 D_001DDF88_sda;
__asm__(".extern D_001DDF88_sda, 4");
extern f32 D_001DDF8C_sda;
__asm__(".extern D_001DDF8C_sda, 4");
extern f32 D_001DE04C_sda;
__asm__(".extern D_001DE04C_sda, 4");
extern f32 D_001DE050_sda;
__asm__(".extern D_001DE050_sda, 4");

extern s32 mp_strlen(void *);
extern void mp_memset(void *, s32, s32);
extern void text_to_utf8_n(void *, void *, s32);
extern void mp_stats_refresh_clans(void *);
extern void mp_stats_refresh_players(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_stats_has_row_focus(void *);
extern void mp_menu_footer_centre_set(void *, u8 *, u32, f32, f32);
extern s32 mp_stats_current_row(void *);
extern s32 mp_menu_input(void *, s32);
extern void mp_player_details_select(void *, s32, s32);
extern s32 mp_menu_message_box(void *, void *, u8 *, s32, f32, s32);
extern StatsClanIdData7 *mp_clan_find_by_name(void *, s32);
extern StatsOnlineData *mp_player_lookup_account_info(void *, s32);
extern s32 mp_player_lookup_send_private(void *, s32, u8 *, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern void mp_clan_set_opponent(void *, s32, s32);
extern void mp_city_set_channel(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_stats_enable_rows(void *);
extern void mp_stats_set_layout(void *, s32, s32);
extern void mp_stats_fill_choices(void *, s32);
extern void mp_stats_fill_column(void *, s32, s32, u8 **);
extern void mp_stats_clear_column(void *, s32);
extern void mp_stats_select_row(void *, s32);
extern void mp_menu_select_item(void *, s32, s32);
extern void mp_stats_restore_focus(void *);

/* the child widget at index i */
/* item_006C5CC8: (screen, index) Return the child at the supplied index. */
static __inline__ StatsWidget *item_006C5CC8(StatsScreen *screen, s32 index)
{
    return screen->items[index];
}

/* the cheat-code check: input against the sequence `mp_stats_unlock_sequence`, ended by -1 */
/* cheat_006C5CC8: (screen, event) Advance the hidden input sequence and unlock the extra tab on
 * completion. */
static __inline__ void cheat_006C5CC8(StatsScreen *screen, s32 event)
{
    StatsSequenceRef code = mp_stats_unlock_sequence;
    StatsWidget *extraTab;

    if (event == code.sequence[mp_stats_unlock_progress]) {
        mp_stats_unlock_progress++;
        if (code.sequence[mp_stats_unlock_progress] == -1) {
            mp_stats_unlock_progress = 0;
            extraTab = item_006C5CC8(screen, 6);
            extraTab->methods->setState(extraTab, 3, 0);
            screen->lastTab = 6;
        }
    } else {
        mp_stats_unlock_progress = 0;
    }
}

/* mp_stats_input: (screen, event) Poll both leaderboards. Switch between categories, stats and
 * ranked rows, page by ten or a hundred and handle player details and challenges. Return 1 for
 * a handled event, 0 otherwise. */
s32 mp_stats_input(StatsScreen *screen, s32 event)
{
    StatsWidget *item;

    mp_stats_refresh_clans(screen);
    mp_stats_refresh_players(screen);

    if (event != 0 && item_006C5CC8(screen, 6)->state == 0) {
        if (item_006C5CC8(screen, 5)->state != 0) {
            cheat_006C5CC8(screen, event);
        }
    }

    if (event == 3 || event == 4 || event == 1 || event == 2) {
        if (screen->focus >= 0 && screen->focus <= screen->lastTab) {
            if (screen->focus == screen->lastTab && event == 2) {
                level_sound_play_now(3, 0, 0);
                mp_menu_select_item(screen, 0, 0);
                return 1;
            }
            if (screen->focus == 0 && event == 1) {
                level_sound_play_now(3, 0, 0);
                mp_menu_select_item(screen, screen->lastTab, 0);
                return 1;
            }
        }
    }

    {
        u8 empty[32];

        if (mp_stats_has_row_focus(screen)) {
            u8 prompt[32];

            mp_sprintf(prompt, mp_stats_button_prompt_format, text_get(0x1340));
            mp_menu_footer_centre_set(screen, prompt, 0x706EC8FF, 0.8f, 0.9f);
        } else {
            empty[0] = mp_stats_blank_prompt[0];
            mp_memset(empty + 1, 0, 31);
            mp_menu_footer_centre_set(screen, empty, 0x706EC8FF, 1.0f, 1.0f);
        }
    }

    if (event == 7 && screen->focus >= 0 && screen->focus <= screen->lastTab) {
        level_sound_play_now(4, 0, 0);
        level_sound_play_now(0x15, 0, 0);
        screen->tab = screen->focus;
        mp_stats_set_layout(screen, 1, 0);
        screen->showScores = 1;
        mp_stats_fill_choices(screen, -1);
        mp_stats_set_heading((u8 *)screen);
        item = item_006C5CC8(screen, 7);
        item->methods->setSelection(item, 0);
        mp_menu_select_item(screen, 7, 0);
        return 1;
    }

    if (event == 5 && screen->focus == 7) {
        level_sound_play_now(0x17, 0, 0);
        level_sound_play_now(0x14, 0, 0);
        mp_stats_set_layout(screen, 0, 0);
        screen->statIndex = 0;
        screen->showScores = 0;
        mp_menu_select_item(screen, screen->tab, 0);
        return 1;
    }

    if ((event == 3 || event == 4 || event == 1 || event == 2) && screen->focus == 7) {
        s32 selection;
        s32 count;

        item = item_006C5CC8(screen, 7);
        selection = item->methods->getSelection(item);
        item = item_006C5CC8(screen, screen->focus);
        count = item->methods->choiceCount(item);

        if (event == 1 && selection == 0) {
            return 1;
        }
        if (event == 2 && selection == count - 1) {
            return 1;
        }
        level_sound_play_now(3, 0, 0);
    }

    if ((event == 7 || event == 4) && screen->focus == 7) {
        u8 *loading;
        s32 selection;
        s32 statId;
        s32 i;

        level_sound_play_now(0x15, 0, 0);
        level_sound_play_now(4, 0, 0);
        item = item_006C5CC8(screen, screen->focus);
        selection = item->methods->getSelection(item);
        screen->statIndex = selection;
        mp_stats_set_layout(screen, 1, 1);
        /* The displayed row selects a server stat id within the active tab. */
        statId = mp_stats_definitions[screen->tab][selection].f0;
        screen->lastRank = 0x7FFFFFFF;
        screen->statId = statId;
        screen->firstRank = 1;
        if (statId != -1) {
            if (screen->clanMode) {
                screen->requestClans = 1;
            } else {
                screen->requestPlayers = 1;
            }
        }
        loading = text_get(0x1341);
        text_to_utf8_n(D_001E1B90_sda, text_get(0x1341), mp_strlen(text_get(0x1341)));
        loading = D_001E1B90_sda;
        mp_stats_set_heading((u8 *)screen);
        for (i = 0; i < 10; i++) {
            item = item_006C5CC8(screen, i + 15);
            item->methods->setColor(item, 0x8066CCFF);
            item = item_006C5CC8(screen, i + 25);
            item->methods->setColor(item, 0x8066CCFF);
        }
        mp_stats_fill_column(screen, 0, 1, &loading);
        mp_stats_clear_column(screen, 1);
        mp_stats_select_row(screen, 0);
        mp_stats_enable_rows(screen);
        if (screen->hasRows) {
            mp_stats_restore_focus(screen);
        }
        return 1;
    }

    if ((event == 3 || event == 4 || (event == 5 && mp_stats_has_row_focus(screen))) && mp_stats_has_row_focus(screen)) {
        if (screen->showScores) {
            level_sound_play_now(0x17, 0, 0);
            level_sound_play_now(0x14, 0, 0);
            mp_stats_set_layout(screen, 1, 0);
            item = item_006C5CC8(screen, 7);
            item->methods->setSelection(item, screen->statIndex);
            mp_menu_select_item(screen, 7, 0);
        }
        return 1;
    }

    if (mp_stats_has_row_focus(screen)) {
        if (event == 1) {
            level_sound_play_now(3, 0, 0);
            mp_stats_select_row(screen, (mp_stats_current_row(screen) + 9) % 10);
            return 1;
        }
        if (event == 2) {
            level_sound_play_now(3, 0, 0);
            mp_stats_select_row(screen, (mp_stats_current_row(screen) + 1) % 10);
            return 1;
        }
        /* Events 14 and 15 move forward by one or ten pages. */
        if (event == 14 || event == 15) {
            u8 *loading;
            s32 step;

            loading = text_get(0x1341);
            text_to_utf8_n(D_001E1BD0_sda, text_get(0x1341), mp_strlen(text_get(0x1341)));
            loading = D_001E1BD0_sda;
            level_sound_play_now(3, 0, 0);
            mp_stats_fill_column(screen, 0, 1, &loading);
            mp_stats_clear_column(screen, 1);
            if (event == 15) {
                step = 100;
            } else {
                step = 10;
            }
            screen->firstRank += step;
            if (screen->firstRank > screen->lastRank - 10) {
                screen->firstRank = screen->lastRank - 10;
            }
            if (screen->firstRank <= 0) {
                screen->firstRank = 1;
            }
            if (screen->clanMode == 1) {
                screen->requestClans = 1;
            } else {
                screen->requestPlayers = 1;
            }
            return 1;
        }
        /* Events 11 and 12 move back. Ranks start at one. */
        if (event == 11 || event == 12) {
            u8 *loading;
            s32 step;

            level_sound_play_now(3, 0, 0);
            if (screen->firstRank < 2) {
                return 1;
            }
            loading = text_get(0x1341);
            text_to_utf8_n(D_001E1C10_sda, text_get(0x1341), mp_strlen(text_get(0x1341)));
            loading = D_001E1C10_sda;
            if (event == 12) {
                step = -100;
            } else {
                step = -10;
            }
            screen->firstRank += step;
            if (screen->firstRank <= 0) {
                screen->firstRank = 1;
            }
            mp_stats_fill_column(screen, 0, 1, &loading);
            mp_stats_clear_column(screen, 1);
            if (screen->clanMode == 1) {
                screen->requestClans = 1;
            } else {
                screen->requestPlayers = 1;
            }
            return 1;
        }
    }

    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }

    if (event == 7 && mp_stats_has_row_focus(screen)) {
        level_sound_play_now(4, 0, 0);
        if (!screen->clanMode) {
            s32 row = mp_stats_current_row(screen);

            if (row != -1) {
                void *playerDetails = mp_menu_manager_sda->playerDetails;

                if (playerDetails != 0) {
                    mp_player_details_select(playerDetails, screen->accountIds[row], 1);
                    mp_menu_manager->nextScreen = 0x1B;
                }
                return 1;
            } else {
                StatsClanIdData *clan = mp_lobby_context->clans;
                s32 name;
                s32 clanId;

                item = item_006C5CC8(screen, mp_stats_current_row(screen) + 15);
                name = item->methods->getEditText(item);
                clanId = screen->clanIds[mp_stats_current_row(screen)];

                if (clanId >= 0 && name != 0 && clan->isLeader) {
                    u8 message[80];
                    u8 prompt[128];
                    StatsClanIdData7 *entry;
                    StatsOnlineData *player;
                    s32 leaderId;
                    s32 challengeId;
                    StatsData online;
                    StatsMenuStack *manager;

                    if (clanId == clan->clanId) {
                        manager = mp_menu_manager;
                        mp_menu_message_box(manager, text_get(0x1693), mp_stats_empty_text, 4, 0.6f, 0);
                        return 1;
                    }
                    mp_sprintf(message, text_get(0x1735), name);
                    if (mp_menu_message_box(mp_menu_manager, message, mp_stats_empty_text, 3, 0.6f, 0) != 1) {
                        return 1;
                    }
                    entry = mp_clan_find_by_name(mp_lobby_context->clans, name);
                    if (entry == 0) {
                        mp_sprintf(prompt, text_get(0x1694), name);
                        mp_menu_message_box(mp_menu_manager, prompt, mp_stats_empty_text, 4, 0.6f, 0);
                        return 1;
                    }
                    leaderId = entry->leaderId;
                    player = mp_player_lookup_account_info(mp_lobby_context_sda->players, leaderId);
                    online.on = 0;
                    if (player != 0) {
                        online.on = player->online != 0;
                    }
                    if (!online.on) {
                        mp_sprintf(prompt, text_get(0x1695), name);
                        mp_menu_message_box(mp_menu_manager, prompt, mp_stats_empty_text, 4, 0.6f, 0);
                        return 1;
                    }
                    mp_sprintf(prompt, mp_stats_challenge_message_format, 0x43, clan->clanId, clan->clanName);
                    if (mp_player_lookup_send_private(mp_lobby_context->players, leaderId, prompt, 0)) {
                        if (mp_channel_join_challenge(mp_lobby_context_sda->challenges, clan->clanId, entry->clanId, &challengeId)) {
                            mp_clan_set_opponent(clan, entry->clanId, leaderId);
                            manager = mp_menu_manager;
                            mp_menu_message_box(manager, text_get(0x1698), mp_stats_empty_text, 4, 0.6f, 0);
                            mp_city_set_channel(mp_menu_manager->challengeScreen, challengeId);
                            mp_menu_manager->nextScreen = 0x1F;
                        }
                    }
                    return 1;
                }
            }
        }
    }

    if (mp_stats_has_row_focus(screen) && event != 0) {
        return 1;
    }

    {
        f32 x, y, width, height;

        if (mp_stats_has_row_focus(screen)) {
            item = item_006C5CC8(screen, screen->focus);
            item->methods->getPosition(item, &x, &y);
            mp_menu_highlight_set(screen, 0, 3, 3, D_001DDF68_sda, y, D_001DDF60_sda - 0.025f, 0.0483f,
                              D_001DE04C_sda, D_001DE050_sda);
        } else if (screen->focus == 7 && (item = item_006C5CC8(screen, 7))->methods->getRowPosition(item, &x, &y) &&
                   (item = item_006C5CC8(screen, screen->focus))->methods->getRowSize(item, &width, &height)) {
            mp_menu_highlight_set(screen, 0, 3, 3, D_001DDF58_sda, y + 0.003f, D_001DDF60_sda - 0.025f, height,
                              D_001DE04C_sda, D_001DE050_sda);
        } else {
            item = item_006C5CC8(screen, screen->focus);
            item->methods->getPosition(item, &x, &y);
            mp_menu_highlight_set(screen, 0, 3, 3, D_001DDF78_sda + x, D_001DDF7C_sda + y, D_001DDF80_sda, D_001DDF84_sda,
                              D_001DDF88_sda, D_001DDF8C_sda);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C5CC8 */
