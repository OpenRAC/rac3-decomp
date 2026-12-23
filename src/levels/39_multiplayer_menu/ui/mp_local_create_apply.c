#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_local_create_apply.h"

/* localdecomp:start func_L39_006AC860 */
typedef struct LocalCreateWidgetMethods {
    u8 pad[0x8C];
    s32 (*getSelection)(void *);
    u8 pad90[0x1C];
    s32 (*getNumber)(void *);
} LocalCreateWidgetMethods;
typedef struct LocalCreateWidget {
    u8 pad[0x60];
    LocalCreateWidgetMethods *methods;
} LocalCreateWidget;
typedef struct LocalCreateScreen {
    u8 pad[0x110];
    LocalCreateWidget *firstItem;
    LocalCreateWidget *item1;
    LocalCreateWidget *item2;
    u8 pad11C[0x18C];
    s32 mode;
    s32 savedMode;
    s32 noVehicles;
    s32 teams;
    s32 toggle;
    s32 style;
    s32 nodeRule;
    s32 option27;
    s32 option28;
    s32 names;
    u8 weapons[8];
    s32 timeLimit;
    s32 killLimit;
    s32 captureLimit;
    u8 nodes;
} LocalCreateScreen;
typedef struct LocalCreateLevelData {
    u8 pad[0x14];
    s32 level;
    u8 pad18[0x114];
    s32 ready;
    u8 pad130[0x18];
    s32 state;
    u8 pad14C[0x24];
    s32 offline;
    s32 localMode;
    u8 pad178[0x535];
    u8 flag;
} LocalCreateLevelData;
extern LocalCreateLevelData mp_network_state;
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
typedef struct LocalCreateBytesRef {
    u8 bytes[0x16];
} LocalCreateBytesRef;
typedef struct LocalCreateWordsRef {
    s32 words[4];
} LocalCreateWordsRef;
extern LocalCreateBytesRef mp_match_option_bytes __attribute__((section(".sdata")));
extern LocalCreateWordsRef mp_match_rules __attribute__((section(".sdata")));
extern u8 mp_match_option_bytes_sda;
extern void *mp_game_settings_create(void *);
extern void mp_game_settings_set(s32 *, s32, s32);
extern void mp_game_settings_dispose(void *, s32);
extern s32 net_connect_target(s32);
extern s32 net_join_session(void);

/* mp_local_create_apply: (screen) Copy the options and weapon mask into local match state,
 * initialize offline play and return 1. */
s32 mp_local_create_apply(LocalCreateScreen *screen) {
    s32 settings[120];
    s32 mapNumber;
    s32 i;
    u8 mask;
    s32 enabled = 1;
    LocalCreateLevelData *network;

    mapNumber = screen->firstItem->methods->getSelection(screen->firstItem) + 1;
    mp_game_settings_create(settings);
    mp_game_settings_set(settings, 1, 4);
    mp_game_settings_set(settings, 16, mapNumber);
    mp_game_settings_set(settings, 15, screen->timeLimit / 5);
    mp_game_settings_set(settings, 17, screen->mode);
    mp_game_settings_set(settings, 20, screen->teams);
    mp_game_settings_set(settings, 21, screen->killLimit / 5);
    mp_game_settings_set(settings, 22, screen->toggle);
    mp_game_settings_set(settings, 24, screen->style);
    mp_game_settings_set(settings, 23, screen->captureLimit);
    mp_game_settings_set(settings, 25, screen->nodeRule);
    mp_game_settings_set(settings, 26, screen->names);
    mp_game_settings_set(settings, 27, screen->option28);
    mp_game_settings_set(settings, 28, screen->option27);
    mp_game_settings_set(settings, 19, screen->noVehicles);
    mp_game_settings_set(settings, 4, screen->weapons[0] ? 0 : enabled);
    mp_game_settings_set(settings, 5, screen->weapons[1] ? 0 : enabled);
    mp_game_settings_set(settings, 6, screen->weapons[2] ? 0 : enabled);
    mp_game_settings_set(settings, 7, screen->weapons[3] ? 0 : enabled);
    mp_game_settings_set(settings, 8, screen->weapons[4] ? 0 : enabled);
    mp_game_settings_set(settings, 9, screen->weapons[5] ? 0 : enabled);
    mp_game_settings_set(settings, 10, screen->weapons[6] ? 0 : enabled);
    mp_game_settings_set(settings, 11, screen->weapons[7] ? 0 : enabled);
    if (mapNumber >= 7) {
        mp_match_option_bytes.bytes[8] = 0;
    }
    mp_match_option_bytes.bytes[7] = screen->nodes;
    if (screen->noVehicles == 0) {
        mp_match_option_bytes.bytes[0] = enabled;
        mp_match_option_bytes.bytes[1] = enabled;
        mp_match_option_bytes.bytes[2] = enabled;
        mp_match_option_bytes.bytes[3] = enabled;
    } else {
        mp_match_option_bytes_sda = 0;
        mp_match_option_bytes.bytes[1] = 0;
        mp_match_option_bytes.bytes[2] = 0;
        mp_match_option_bytes.bytes[3] = 0;
    }
    mp_match_option_bytes.bytes[14] = 0;
    if (screen->style == 1) {
        mp_match_option_bytes.bytes[14] = 1;
    }
    mp_match_option_bytes.bytes[15] = screen->killLimit;
    mp_match_option_bytes.bytes[16] = screen->captureLimit;
    if (screen->mode == 2) {
        mp_match_option_bytes.bytes[12] = 0;
    } else {
        mp_match_option_bytes.bytes[12] = screen->nodeRule;
    }
    mp_match_option_bytes.bytes[18] = screen->names;
    mp_match_option_bytes.bytes[19] = screen->option27;
    mp_match_option_bytes.bytes[20] = screen->option28;
    mp_match_option_bytes.bytes[21] = screen->teams;
    /* The local player screen reads the mode from the first word. */
    mp_match_rules.words[0] = screen->mode;
    mp_match_rules.words[1] = 0;
    mp_match_rules.words[3] = 0;
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (screen->weapons[i]) {
            mask |= 1 << i;
        }
    }
    mp_match_option_bytes.bytes[17] = mask;
    *mp_local_player_count = 4;
    network = &mp_network_state;
    network->level = screen->firstItem->methods->getSelection(screen->firstItem) + 40;
    mp_match_rules.words[2] = screen->item2->methods->getNumber(screen->item2);
    mp_match_rules.words[3] = screen->toggle == 1;
    network->offline = 1;
    network->localMode = 1;
    network->state = 0;
    network->flag = 0;
    network->ready = 1;
    net_connect_target(0);
    net_join_session();
    mp_game_settings_dispose(settings, 2);
    return 1;
}
/* localdecomp:end func_L39_006AC860 */

/* localdecomp:start func_L39_006ACC60 */
typedef struct LocalCreateWidgetMethods7 {
    u8 pad[0x6C];
    s32 (*setChoices)(void *, s32, s32 *);
    u8 pad70[0x18];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
    u8 pad90[0x4C];
    void (*setImage)(void *, s32);
} LocalCreateWidgetMethods7;
typedef struct LocalCreateWidget8 {
    u8 pad[0x60];
    LocalCreateWidgetMethods7 *methods;
} LocalCreateWidget8;
typedef struct LocalCreateScreen9 {
    u8 pad[0x110];
    LocalCreateWidget8 *firstItem;
    LocalCreateWidget8 *item1;
    u8 pad118[0xC];
    LocalCreateWidget8 *mapPreview;
    LocalCreateWidget8 *mapDetail;
    u8 pad12C[0x17C];
    s32 mode;
    s32 savedMode;
} LocalCreateScreen9;
extern s32 text_get(s32);
struct LocalCreateModeData;
extern void mp_local_create_update_mode(struct LocalCreateModeData *);
extern s32 D_001DD39C_sda;

/* mp_local_create_update_map: (screen) Select the preview images and remove Siege on maps six
 * through nine. Restore the saved mode when possible. */
void mp_local_create_update_map(LocalCreateScreen9 *screen) {
    LocalCreateWidget8 *modeItem;
    s32 changed = 0;
    s32 mapIndex = screen->firstItem->methods->getSelection(screen->firstItem);

    if ((u32)mapIndex < 10) {
        screen->mapPreview->methods->setImage(screen->mapPreview, mapIndex + 7);
        screen->mapDetail->methods->setImage(screen->mapDetail, mapIndex + 17);
    }
    if (mapIndex >= 6 && D_001DD39C_sda < 6) {
        screen->savedMode = screen->mode;
        {
            s32 modeNames[2] = { text_get(0x10E2), text_get(0x1026) };
            modeItem = screen->item1;
            modeItem->methods->setChoices(modeItem, 2, modeNames);
            if (screen->savedMode == 0) {
                screen->item1->methods->setSelection(screen->item1, 2);
            } else {
                screen->item1->methods->setSelection(screen->item1, screen->savedMode - 1);
            }
            changed = 1;
        }
    } else if (D_001DD39C_sda >= 6 && mapIndex < 6) {
        s32 modeNames[3] = { text_get(0x1024), text_get(0x10E2), text_get(0x1026) };
        changed = 1;
        modeItem = screen->item1;
        modeItem->methods->setChoices(modeItem, 3, modeNames);
        screen->item1->methods->setSelection(screen->item1, screen->savedMode);
    }
    if (changed) {
        mp_local_create_update_mode((struct LocalCreateModeData *)screen);
    }
    D_001DD39C_sda = mapIndex;
}
/* localdecomp:end func_L39_006ACC60 */

/* localdecomp:start func_L39_006ACE10 */
typedef struct LocalCreateWidgetMethods10 {
    u8 pad[0x78];
    s32 (*choiceCount)(void *);
    u8 pad7C[0x10];
    s32 (*getSelection)(void *);
} LocalCreateWidgetMethods10;
typedef struct LocalCreateWidget11 {
    u8 pad[0x60];
    LocalCreateWidgetMethods10 *methods;
} LocalCreateWidget11;
typedef struct LocalCreateModeData {
    u8 pad[0x114];
    LocalCreateWidget11 *obj;
    u8 pad118[0x190];
    s32 mode;
    u8 pad2AC[8];
    s32 teams;
    u8 pad2B8[0x2C];
    u8 nodes;
} LocalCreateModeData;
extern void net_set_mode_defaults(s32);

/* mp_local_create_update_mode: (screen) Recover the mode from the available choices and reset
 * dependent team and node options. */
void mp_local_create_update_mode(LocalCreateModeData *screen) {
    screen->mode = screen->obj->methods->getSelection(screen->obj);
    if (screen->obj->methods->choiceCount(screen->obj) - 1 != 2) {
        screen->mode++;
    }
    if (screen->mode == 2) {
        screen->teams = 0;
        screen->nodes = 0;
    } else {
        screen->nodes = screen->teams = 1;
    }
    net_set_mode_defaults(screen->mode);
}
/* localdecomp:end func_L39_006ACE10 */

LINKER_REMNANT("asm/levels", func_L39_006ACEA0);
