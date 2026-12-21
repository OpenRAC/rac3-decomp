#include "common.h"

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
extern LocalCreateLevelData D_001A5CD0;
__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
typedef struct LocalCreateBytesRef {
    u8 bytes[0x16];
} LocalCreateBytesRef;
typedef struct LocalCreateWordsRef {
    s32 words[4];
} LocalCreateWordsRef;
extern LocalCreateBytesRef D_L39_00241648 __attribute__((section(".sdata")));
extern LocalCreateWordsRef D_L39_00240628 __attribute__((section(".sdata")));
extern u8 D_001D5F38_sda;
extern void *func_L39_006CC120(void *);
extern void func_L39_006CC340(s32 *, s32, s32);
extern void func_L39_006CC158(void *, s32);
extern s32 func_00195530(s32);
extern s32 func_00195810(void);

/* mp_local_create_apply: (screen) Copy the options and weapon mask into local match state,
 * initialize offline play and return 1. */
s32 func_L39_006AC860(LocalCreateScreen *screen) {
    s32 settings[120];
    s32 mapNumber;
    s32 i;
    u8 mask;
    s32 enabled = 1;
    LocalCreateLevelData *network;

    mapNumber = screen->firstItem->methods->getSelection(screen->firstItem) + 1;
    func_L39_006CC120(settings);
    func_L39_006CC340(settings, 1, 4);
    func_L39_006CC340(settings, 16, mapNumber);
    func_L39_006CC340(settings, 15, screen->timeLimit / 5);
    func_L39_006CC340(settings, 17, screen->mode);
    func_L39_006CC340(settings, 20, screen->teams);
    func_L39_006CC340(settings, 21, screen->killLimit / 5);
    func_L39_006CC340(settings, 22, screen->toggle);
    func_L39_006CC340(settings, 24, screen->style);
    func_L39_006CC340(settings, 23, screen->captureLimit);
    func_L39_006CC340(settings, 25, screen->nodeRule);
    func_L39_006CC340(settings, 26, screen->names);
    func_L39_006CC340(settings, 27, screen->option28);
    func_L39_006CC340(settings, 28, screen->option27);
    func_L39_006CC340(settings, 19, screen->noVehicles);
    func_L39_006CC340(settings, 4, screen->weapons[0] ? 0 : enabled);
    func_L39_006CC340(settings, 5, screen->weapons[1] ? 0 : enabled);
    func_L39_006CC340(settings, 6, screen->weapons[2] ? 0 : enabled);
    func_L39_006CC340(settings, 7, screen->weapons[3] ? 0 : enabled);
    func_L39_006CC340(settings, 8, screen->weapons[4] ? 0 : enabled);
    func_L39_006CC340(settings, 9, screen->weapons[5] ? 0 : enabled);
    func_L39_006CC340(settings, 10, screen->weapons[6] ? 0 : enabled);
    func_L39_006CC340(settings, 11, screen->weapons[7] ? 0 : enabled);
    if (mapNumber >= 7) {
        D_L39_00241648.bytes[8] = 0;
    }
    D_L39_00241648.bytes[7] = screen->nodes;
    if (screen->noVehicles == 0) {
        D_L39_00241648.bytes[0] = enabled;
        D_L39_00241648.bytes[1] = enabled;
        D_L39_00241648.bytes[2] = enabled;
        D_L39_00241648.bytes[3] = enabled;
    } else {
        D_001D5F38_sda = 0;
        D_L39_00241648.bytes[1] = 0;
        D_L39_00241648.bytes[2] = 0;
        D_L39_00241648.bytes[3] = 0;
    }
    D_L39_00241648.bytes[14] = 0;
    if (screen->style == 1) {
        D_L39_00241648.bytes[14] = 1;
    }
    D_L39_00241648.bytes[15] = screen->killLimit;
    D_L39_00241648.bytes[16] = screen->captureLimit;
    if (screen->mode == 2) {
        D_L39_00241648.bytes[12] = 0;
    } else {
        D_L39_00241648.bytes[12] = screen->nodeRule;
    }
    D_L39_00241648.bytes[18] = screen->names;
    D_L39_00241648.bytes[19] = screen->option27;
    D_L39_00241648.bytes[20] = screen->option28;
    D_L39_00241648.bytes[21] = screen->teams;
    /* The local player screen reads the mode from the first word. */
    D_L39_00240628.words[0] = screen->mode;
    D_L39_00240628.words[1] = 0;
    D_L39_00240628.words[3] = 0;
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (screen->weapons[i]) {
            mask |= 1 << i;
        }
    }
    D_L39_00241648.bytes[17] = mask;
    *D_L39_00241120 = 4;
    network = &D_001A5CD0;
    network->level = screen->firstItem->methods->getSelection(screen->firstItem) + 40;
    D_L39_00240628.words[2] = screen->item2->methods->getNumber(screen->item2);
    D_L39_00240628.words[3] = screen->toggle == 1;
    network->offline = 1;
    network->localMode = 1;
    network->state = 0;
    network->flag = 0;
    network->ready = 1;
    func_00195530(0);
    func_00195810();
    func_L39_006CC158(settings, 2);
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
extern s32 func_00381FF0(s32);
struct LocalCreateModeData;
extern void func_L39_006ACE10(struct LocalCreateModeData *);
extern s32 D_001DD39C_sda;

/* mp_local_create_update_map: (screen) Select the preview images and remove Siege on maps six
 * through nine. Restore the saved mode when possible. */
void func_L39_006ACC60(LocalCreateScreen9 *screen) {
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
            s32 modeNames[2] = { func_00381FF0(0x10E2), func_00381FF0(0x1026) };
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
        s32 modeNames[3] = { func_00381FF0(0x1024), func_00381FF0(0x10E2), func_00381FF0(0x1026) };
        changed = 1;
        modeItem = screen->item1;
        modeItem->methods->setChoices(modeItem, 3, modeNames);
        screen->item1->methods->setSelection(screen->item1, screen->savedMode);
    }
    if (changed) {
        func_L39_006ACE10((struct LocalCreateModeData *)screen);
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
extern void func_0019AE90(s32);

/* mp_local_create_update_mode: (screen) Recover the mode from the available choices and reset
 * dependent team and node options. */
void func_L39_006ACE10(LocalCreateModeData *screen) {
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
    func_0019AE90(screen->mode);
}
/* localdecomp:end func_L39_006ACE10 */

LINKER_REMNANT("asm/levels", func_L39_006ACEA0);
