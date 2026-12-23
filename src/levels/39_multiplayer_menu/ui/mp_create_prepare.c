#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_create_prepare.h"

typedef struct CreateWidgetMethods CreateWidgetMethods;
typedef struct CreateWidget CreateWidget;
typedef struct CreateScreen CreateScreen;
struct CreateWidgetMethods {
    u8 pad0[0x78];
    s32 (*choiceCount)(void *);
    u8 pad1[0x10];
    s32 (*getSelection)(void *);
};
struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *methods;
};
struct CreateScreen {
    u8 pad0[0x118];
    CreateWidget *item2;
    u8 pad1[0x2A8 - 0x11C];
    s32 source;
    s32 mode;
    u8 pad2[0x2B8 - 0x2B0];
    s32 teams;
    u8 pad3[0x2C4 - 0x2BC];
    s32 option25;
    u8 pad4[0x2E8 - 0x2C8];
    u8 nodes;
};

/* localdecomp:start func_L39_0069B960 */
extern u8 mp_current_game_name[];
extern u8 mp_rematch_count_scan_format[];
extern void mp_game_settings_unpack_words(void *, void *);
extern void mp_strcpy(void *, void *);
extern void mp_sscanf(void *, void *, void *);

typedef struct CreateScreen4 {
    u8 pad0[0x2A8];
    s32 source;
    u8 pad1[0x2B8 - 0x2AC];
    s32 teams;
    u8 pad2[0x2EC - 0x2BC];
    s32 challenge;
    s32 otherClanId;
    s32 opponent;
    u8 pad3[0x2FC - 0x2F8];
    s32 previousValue;
    s32 rematch;
    u8 pad4[0x344 - 0x304];
    u8 previousName[0x18];
    u8 pad5[0x35E - 0x35C];
    u8 rematchText[0x384 - 0x35E];
    u8 settings[1];
} CreateScreen4;

/* mp_create_prepare: (screen, source, challenge, clanId, opponent) Remember how creation was
 * opened. For a rematch, recover the last settings and strip the clan prefix from the name. */
void mp_create_prepare(CreateScreen4 *screen, s32 source, s32 challenge, s32 clanId, s32 opponent)
{
    s32 i;
    u8 *letter;

    screen->source = source;
    screen->rematch = 0;
    screen->teams = (source == 3) ? 1 : screen->teams;
    if (source == 3) {
        screen->challenge = challenge;
        screen->otherClanId = clanId;
        screen->opponent = opponent;
    } else if (source == 4) {
        mp_game_settings_unpack_words(screen->settings, &mp_current_game_name[0x3CE]);
        screen->previousValue = *(s32 *)&mp_current_game_name[0x3CE + 0x14];
        mp_strcpy(screen->previousName, mp_current_game_name);
        mp_sscanf(screen->rematchText, mp_rematch_count_scan_format, &screen->rematch);
        screen->rematch++;
        if (screen->previousName[0] == '#' || screen->previousName[0] == '@') {
            letter = &screen->previousName[1];
            for (i = 15; i >= 0; i--) {
                letter[-1] = letter[0];
                letter++;
            }
            screen->previousName[0x11] = ' ';
        }
        screen->previousName[0x12] = 0;
    }
}
/* localdecomp:end func_L39_0069B960 */

/* localdecomp:start func_L39_0069BA50 */
__asm__(".extern D_00241648, 16");
__asm__(".extern D_00241654, 16");
__asm__(".extern D_00241656, 16");
__asm__(".extern D_00241657, 16");
__asm__(".extern D_00241658, 16");
__asm__(".extern D_00241659, 16");
__asm__(".extern D_0024165A, 16");
__asm__(".extern D_0024165B, 16");
__asm__(".extern D_0024165C, 16");
__asm__(".extern D_0024165D, 16");
extern void net_set_mode_defaults(s32);
extern s32 mp_game_settings_get(s32 *, s32);
extern void mp_create_update_mode(CreateScreen *);
extern void mp_create_update_map(void *);
extern s32 mp_strlen(char *);
extern void mp_sprintf(char *, char *);
extern u8 mp_network_state[];
typedef struct {
    u8 pad0[0xC];
    s32 localPlayers;
    u8 pad10[0xEE];
    u8 password[1];
    u8 pad_FF[0x140 - 0xFF];
    s32 reservedA;
    s32 reservedB;
} CreateNetwork;
extern char D_00248138[];
extern s8 net_game_options;
extern s8 net_game_option_12;
extern s8 D_00241656;
extern s8 net_game_option_kill_limit;
extern s8 net_game_option_capture_limit;
extern s8 net_game_option_weapon_mask;
extern s8 D_0024165A;
extern s8 D_0024165B;
extern s8 D_0024165C;
extern s8 net_game_option_team_play;

typedef struct CreateWidgetMethods6 {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
    u8 pad1[0x24 - 0x20];
    void (*setText)(void *, char *);
    u8 pad2[0x60 - 0x28];
    void (*setChecked)(void *, s32);
    u8 pad3[0x88 - 0x64];
    void (*setSelection)(void *, s32);
    u8 pad4[0xA8 - 0x8C];
    void (*setNumber)(void *, s32);
    u8 pad5[0xB8 - 0xAC];
    void (*setEditText)(void *, char *);
} CreateWidgetMethods6;
typedef struct CreateWidget7 {
    u8 pad0[0x60];
    CreateWidgetMethods6 *methods;
} CreateWidget7;
typedef struct CreateScreen8 {
    u8 pad0[0x110];
    CreateWidget7 *firstItem;
    CreateWidget7 *item1;
    CreateWidget7 *item2;
    CreateWidget7 *item3;
    CreateWidget7 *item4;
    CreateWidget7 *item5;
    CreateWidget7 *item6;
    CreateWidget7 *item7;
    CreateWidget7 *item8;
    CreateWidget7 *item9;
    u8 pad1[0x2A8 - 0x138];
    s32 source;
    s32 mode;
    s32 savedMode;
    s32 noVehicles;
    s32 teams;
    s32 option22;
    s32 style;
    s32 option25;
    s32 option28;
    s32 option27;
    s32 names;
    u8 weapons[8];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    u8 pad2[0x304 - 0x2E8];
    char gameName[0x40];
    char previousName[0x40];
    s32 settings[1];
} CreateScreen8;

/* mp_create_restore: (page) Set editable rows for the entry mode. Restore the old map, weapons,
 * password and limits for a rematch. */
void mp_create_restore(void *page)
{
    CreateScreen8 *self = (CreateScreen8 *)page;
    u32 mode;
    s32 i;
    s32 len;
    s32 optionValue;
    u8 *letter;
    u8 *end;

    mode = self->source;
    if (mode < 2) {
        self->item8->methods->setState(self->item8, 3, 0);
        self->item9->methods->setState(self->item9, 0, 0);
        self->item4->methods->setState(self->item4, 3, 0);
        self->item5->methods->setState(self->item5, 3, 0);
        net_set_mode_defaults(self->mode);
    } else {
        if (mode == 2) {
            self->item8->methods->setState(self->item8, 2, 0);
            self->item9->methods->setState(self->item9, 0, 0);
            self->item4->methods->setState(self->item4, 2, 0);
            self->item5->methods->setState(self->item5, 2, 0);
            self->item4->methods->setNumber(self->item4, 0);
            self->item5->methods->setNumber(self->item5, 0);
            net_set_mode_defaults(self->mode);
        } else if (mode == 3) {
            self->item8->methods->setState(self->item8, 2, 0);
            self->item9->methods->setState(self->item9, 0, 0);
            self->item4->methods->setState(self->item4, 2, 0);
            self->item5->methods->setState(self->item5, 2, 0);
            self->item4->methods->setNumber(self->item4, 0);
            self->item5->methods->setNumber(self->item5, 0);
            net_set_mode_defaults(self->mode);
        } else if (mode == 4) {
            self->noVehicles = net_game_options == 0;
            self->style = D_00241656 != 0;
            self->killLimit = net_game_option_kill_limit;
            self->captureLimit = net_game_option_capture_limit;
            self->option25 = net_game_option_12 != 0;
            self->names = D_0024165A != 0;
            self->option28 = D_0024165B != 0;
            self->option27 = D_0024165C != 0;
            self->teams = net_game_option_team_play != 0;
            for (i = 0; i < 8; i++) {
                self->weapons[i] = (net_game_option_weapon_mask & (1 << i)) > 0;
        }
            self->mode = mp_game_settings_get(self->settings, 0x11);
            self->item2->methods->setSelection(self->item2, self->mode);
            mp_create_update_mode((CreateScreen *)self);
            self->option22 = mp_game_settings_get(self->settings, 0x16);
            optionValue = mp_game_settings_get(self->settings, 1);
            self->item3->methods->setNumber(self->item3, optionValue);
            self->timeLimit = mp_game_settings_get(self->settings, 0xF) * 5;
            self->item7->methods->setNumber(self->item7, self->timeLimit);
            optionValue = mp_game_settings_get(self->settings, 0x10) - 1;
            self->item1->methods->setSelection(self->item1, optionValue);
            mp_create_update_map(self);
            len = mp_strlen(self->previousName);
            end = (u8 *)&self->previousName[len];
            for (letter = end - 1; (u8 *)self->previousName < letter && *letter == ' '; letter--) {
                *letter = 0;
        }
            self->firstItem->methods->setEditText(self->firstItem, self->previousName);
            mp_sprintf(self->gameName, self->previousName);
            if (mp_game_settings_get(self->settings, 0xC) == 0) {
                self->item4->methods->setNumber(self->item4, ((CreateNetwork *)mp_network_state)->reservedA);
                self->item5->methods->setNumber(self->item5, ((CreateNetwork *)mp_network_state)->reservedB);
        } else {
                self->item4->methods->setNumber(self->item4, 0);
                self->item5->methods->setNumber(self->item5, 0);
        }
            if (((CreateNetwork *)mp_network_state)->password[0] != 0) {
                self->item8->methods->setChecked(self->item8, 1);
                self->item9->methods->setText(self->item9, (char *)((CreateNetwork *)mp_network_state)->password);
        } else {
                self->item8->methods->setChecked(self->item8, 0);
                self->item9->methods->setText(self->item9, D_00248138);
        }
            self->item6->methods->setNumber(self->item6, ((CreateNetwork *)mp_network_state)->localPlayers);
            self->item8->methods->setState(self->item8, 2, 0);
            self->item9->methods->setState(self->item9, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_0069BA50 */

/* localdecomp:start func_L39_0069BED8 */
extern s32 mp_create_last_map;
extern s32 text_get(s32);
extern void mp_create_update_mode(CreateScreen *);

typedef struct CreateWidgetMethods9 {
    u8 pad0[0x6C];
    s32 (*setChoices)(void *, s32, s32 *);
    u8 pad1[0x88 - 0x70];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
    u8 pad2[0xDC - 0x90];
    void (*setImage)(void *, s32);
} CreateWidgetMethods9;
typedef struct CreateWidget10 {
    u8 pad0[0x60];
    CreateWidgetMethods9 *methods;
} CreateWidget10;
typedef struct CreateScreen11 {
    u8 pad0[0x114];
    CreateWidget10 *item1;
    CreateWidget10 *item2;
    u8 pad1[0x140 - 0x11C];
    CreateWidget10 *reservedA;
    CreateWidget10 *reservedB;
    u8 pad2[0x2AC - 0x148];
    s32 mode;
    s32 savedMode;
} CreateScreen11;

/* from `mp_local_create_update_map` (L39_006AC860.c) */
/* mp_create_update_map: (page) Update both map images. Remove Siege on maps from index six and
 * restore the saved choice on earlier maps. */
void mp_create_update_map(void *page)
{
    CreateScreen11 *self = (CreateScreen11 *)page;
    CreateWidget10 *modeItem;
    s32 changed = 0;
    s32 mapIndex = self->item1->methods->getSelection(self->item1);

    if ((u32)mapIndex < 10) {
        self->reservedA->methods->setImage(self->reservedA, mapIndex + 7);
        self->reservedB->methods->setImage(self->reservedB, mapIndex + 17);
    }
    /* The last four maps have no Siege entry. Their mode indices start at CTF. */
    if (mapIndex >= 6 && mp_create_last_map < 6) {
        self->savedMode = self->mode;
        {
            s32 modeNames[2] = { text_get(0x10E2), text_get(0x1026) };
            modeItem = self->item2;
            modeItem->methods->setChoices(modeItem, 2, modeNames);
            if (self->savedMode == 0) {
                self->item2->methods->setSelection(self->item2, 2);
            } else {
                self->item2->methods->setSelection(self->item2, self->savedMode - 1);
            }
            changed = 1;
        }
    } else if (mp_create_last_map >= 6 && mapIndex < 6) {
        s32 modeNames[3] = { text_get(0x1024), text_get(0x10E2), text_get(0x1026) };
        changed = 1;
        modeItem = self->item2;
        modeItem->methods->setChoices(modeItem, 3, modeNames);
        self->item2->methods->setSelection(self->item2, self->savedMode);
    }
    if (changed) {
        mp_create_update_mode((CreateScreen *)self);
    }
    mp_create_last_map = mapIndex;
}
/* localdecomp:end func_L39_0069BED8 */

/* localdecomp:start func_L39_0069C088 */
extern void net_set_mode_defaults_short(s32);

/* mp_create_update_mode: (screen) Translate the shortened mode list to the full mode number and
 * reset the team and map rules. */
void mp_create_update_mode(CreateScreen *screen)
{
    CreateWidget *modeItem;
    s32 countOrDefault;
    s32 gameMode;

    modeItem = screen->item2;
    screen->mode = modeItem->methods->getSelection(modeItem);
    modeItem = screen->item2;
    countOrDefault = modeItem->methods->choiceCount(modeItem);
    if (countOrDefault - 1 != 2) {
        screen->mode++;
    }
    gameMode = screen->mode;
    if (gameMode == 2) {
        screen->nodes = 0;
        countOrDefault = screen->source == 3;
    } else {
        countOrDefault = 1;
        screen->nodes = countOrDefault;
    }
    do {
        screen->teams = countOrDefault;
    } while (0);
    if (screen->mode == 1) {
        screen->option25 = 0;
    } else {
        screen->option25 = 1;
    }
    net_set_mode_defaults_short(screen->mode);
}
/* localdecomp:end func_L39_0069C088 */
