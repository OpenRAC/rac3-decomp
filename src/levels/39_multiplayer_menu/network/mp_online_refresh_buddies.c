#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_online_refresh_buddies.h"

/* localdecomp:start func_L39_006B29A8 */
typedef struct OnlineWidget OnlineWidget;
typedef struct {
    u8 pad0[0x20];
    s32 (*changeState)(OnlineWidget *, s32, s32);
    u8 pad24[0x6C - 0x24];
    void (*setChoices)(OnlineWidget *, s32, u8 **);
    u8 pad70[0x88 - 0x70];
    void (*setSelection)(OnlineWidget *, s32);
    s32 (*getSelection)(OnlineWidget *);
} OnlineWidgetMethods;
struct OnlineWidget {
    u8 pad0[0x60];
    OnlineWidgetMethods *methods;
};
typedef struct {
    s32 text[0x8C / 4];
} OnlineTextRef;
typedef struct {
    u8 pad0[0x1C];
    s32 accountId;
    u8 name[0x20];
    OnlineTextRef presence;
} OnlineAccountIdData;
typedef struct {
    s32 active;
    s32 count;
    OnlineAccountIdData **records;
} OnlineActiveData;
typedef struct {
    u8 active;
    s32 currentGroup;
    u8 pending;
    s32 page;
    s32 revision;
    u8 pad14[0x28 - 0x14];
    OnlineActiveData groups[1];
} OnlineActiveData6;
typedef struct {
    u8 pad0[0x34];
    OnlineActiveData6 *buddies;
} OnlineBuddiesData;
typedef struct {
    u8 pad0[0x138];
    OnlineWidget *buddyList;
    u8 pad13C[0x48C - 0x13C];
    u8 requestBuddies;
    s32 buddyRevision;
    s32 buddyCount;
    s32 buddyIds[0x40];
    OnlineTextRef names[0x40];
} OnlineBuddyListData;

__asm__(".extern D_L39_0024D760_006B29A8, 16");
extern OnlineBuddiesData *mp_lobby_context;
extern u8 mp_online_empty_text[];
extern s32 mp_buddies_request(OnlineActiveData6 *);
extern u8 *text_get(s32);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);

/* mp_online_refresh_buddies: (screen) Refresh the buddy pane when the list revision changes.
 * Preserve the account selection across updates. */
void mp_online_refresh_buddies(OnlineBuddyListData *screen) {
    u8 *names[0x40];
    OnlineActiveData6 *buddies = mp_lobby_context->buddies;
    OnlineActiveData *group = 0;

    if (buddies->active != 0 && buddies->currentGroup >= 0) {
        group = &buddies->groups[buddies->currentGroup];
    }
    if (screen->requestBuddies == 1 && buddies->pending == 0) {
        mp_buddies_request(buddies);
        screen->buddyRevision = buddies->revision;
        screen->requestBuddies = 0;
    }
    if (group != 0 && buddies->revision != screen->buddyRevision) {
        s32 currentRow;
        s32 selectedId;
        s32 count;
        s32 i;
        s32 index;

        screen->buddyRevision = buddies->revision;
        screen->buddyCount = group->count;
        if (screen->buddyCount > 0x40) {
            screen->buddyCount = 0x40;
        }
        currentRow = screen->buddyList->methods->getSelection(screen->buddyList);
        selectedId = -1;
        if (currentRow != -1) {
            selectedId = screen->buddyIds[currentRow];
        }
        count = 0;
        index = 0;
        for (i = 0; i < screen->buddyCount; i++) {
            OnlineAccountIdData *record = group->records[i];
            if (record->presence.text[0] != 0) {
                names[count] = record->name;
                screen->buddyIds[count] = record->accountId;
                screen->names[count] = record->presence;
                if (selectedId == record->accountId) {
                    index = count;
                }
                count++;
            }
        }
        screen->buddyCount = count;
        if (count > 0) {
            screen->buddyList->methods->setChoices(screen->buddyList, count, names);
            screen->buddyList->methods->setSelection(screen->buddyList, index);
            screen->buddyList->methods->changeState(screen->buddyList, 3, 0);
        } else {
            u8 *second[2] = { mp_online_empty_text, text_get(0x101A) };
            screen->buddyList->methods->changeState(screen->buddyList, 2, 0);
            screen->buddyList->methods->setChoices(screen->buddyList, 2, second);
        }
    }
    mp_menu_row_bars_set(screen, 1, (screen->buddyCount > 5 ? 5 : screen->buddyCount) + 1, 0.728f, 0.6093333f, 0.048f, 0.32700002f, 0x332299DE);
}
/* localdecomp:end func_L39_006B29A8 */
