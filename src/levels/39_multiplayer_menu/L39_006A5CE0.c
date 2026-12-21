#include "common.h"

/* localdecomp:start func_L39_006A5CE0 */
typedef struct InviteSP {
    u8 pad[0xE0];
    s16 id[8];
    s16 state[8];
} InviteSP;
extern InviteSP *D_L39_00241640;
extern u8 *D_L39_00247914;
typedef struct InviteConnectionData {
    s32 state;
    s32 connection;
    s32 clientId;
} InviteConnectionData;
extern InviteConnectionData D_001A5CD0;
extern void func_L39_006A5F30(void *);
extern void func_L39_006A65B8(void *);
extern void func_L39_006A6778(void *);
extern void func_L39_006A6470(void *);
extern void func_L39_006A5FE0(void *);
extern void func_L39_006A6108(void *);
extern void func_L39_006A6078(void *);
extern void func_L39_006A61A0(void *);
extern s32 func_L39_0068AEF8(void *, s32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

typedef struct InviteWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
} InviteWidgetMethods;

/* mp_invite_input: (screen, event) Check for removal from the game and refresh the three lists
 * before routing Cross to the selected player source. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006A5CE0(u8 *screen, s32 event)
{
    u8 *item;
    s32 i;
    s32 j;
    s32 localSlot;
    s32 selection;
    s32 first;
    s32 last;
    s32 flags;
    u8 **items;
    f32 position[2];
    f32 y;

    func_L39_006A5F30(screen);
    localSlot = -1;
    for (i = 0; i < 8; i++) {
        if (D_L39_00241640->id[i] == D_001A5CD0.clientId) {
            localSlot = i;
            break;
        }
    }
    if (D_L39_00241640 != 0 && localSlot >= 0 && D_L39_00241640->state[localSlot] == 5) {
        *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
        return 1;
    }
    func_L39_006A65B8(screen);
    func_L39_006A6778(screen);
    func_L39_006A6470(screen);
    if (event == 7) {
        switch (*(u32 *)(screen + 0x290)) {
        case 0:
            func_L39_006A5FE0(screen);
            return 1;
        case 1:
            func_L39_006A6108(screen);
            return 1;
        case 2:
            func_L39_006A6078(screen);
            return 1;
        case 3:
            func_L39_006A61A0(screen);
            return 1;
        case 4:
            *(s32 *)(D_L39_00247914 + 0x284) = 0x2C;
            return 1;
        }
    }
    if (func_L39_0068AEF8(screen, event)) {
        return 1;
    }
    selection = *(s32 *)(screen + 0x290);
    if (selection == -1) {
        return 0;
    }
    items = (u8 **)(screen + 0x110);
    item = *(u8 **)((u8 *)items + (selection << 2));
    (*(InviteWidgetMethods **)(item + 0x60))->getPosition(item, &position[0], &position[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 5; j++) {
        if (*(s32 *)(items[j] + 4) == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (*(s32 *)(items[j] + 4) == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (*(s32 *)(items[j] + 4) == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = *(s32 *)(screen + 0x290) != first;
    if (*(s32 *)(screen + 0x290) != last) {
        flags |= 2;
    }
    y = position[1];
    func_L39_0068A2D0(screen, flags, 3, 3, position[0], y);
    return 0;
}
/* localdecomp:end func_L39_006A5CE0 */
