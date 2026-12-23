#include "common.h"

/* localdecomp:start func_L39_006B0C90 */
typedef struct MainMenuBytesRef {
    u8 bytes[0x1E];
} __attribute__((aligned(2))) MainMenuBytesRef;
typedef struct MainMenuOnlineData {
    u8 pad0[0x17C];
    s32 state;
    u8 online;
    u8 flag;
    u8 pad182[0x1A2 - 0x182];
    MainMenuBytesRef address;
    u8 pad1C0[0x2C4 - 0x1C0];
    s32 port;
    u8 connectMode;
} MainMenuOnlineData;
extern MainMenuOnlineData D_001A5CD0;
extern MainMenuBytesRef D_L39_00248E20;
extern s32 D_001A5E44[];
extern u8 D_L39_00247A34;
__asm__(".extern D_L39_00247A34, 16");
extern f32 D_L39_00247A30;
__asm__(".extern D_L39_00247A30, 16");
extern s32 D_L39_00242910;
__asm__(".extern D_L39_00242910, 16");
extern u8 D_001DC324_sda;
extern u8 *D_L39_00247914;
__asm__(".extern D_L39_00247914, 16");
extern void func_L39_00689A70(void);
extern void func_L39_005BF798(int, int, int, int, int);
extern void func_00139328(void *);
extern void func_0019D500(u32);
extern void func_L39_0059DAD0(s32, s32);
extern s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_0068AEF8(void *, s32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);

typedef struct MainMenuWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
    u8 pad34[0xF0 - 0x34];
    void (*close)(void *);
} MainMenuWidgetMethods;

/* mp_main_menu_input: (screen, event) Queue the selected play mode, profile editor or exit.
 * Complete the transition once the fade finishes. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_006B0C90(u8 *screen, s32 event)
{
    u8 address[8];
    f32 position[2];
    u8 *item;
    u8 **items;
    s32 j;
    s32 selection;
    s32 action;
    MainMenuBytesRef *networkAddress;
    s32 first;
    s32 last;
    s32 flags;

    if (D_L39_00247A34) {
        if (D_L39_00247A30 <= 0.0f) {
            selection = *(s32 *)(screen + 0x290);
            if (selection == 0) {
                D_001A5E44[0] = 0;
                (*(MainMenuWidgetMethods **)(screen + 0x60))->close(screen);
                func_L39_00689A70();
                func_L39_005BF798(0xB, 2, 0, 0, 0);
            } else if (selection == 1) {
                D_001A5E44[0] = selection;
                func_00139328(address);
                func_0019D500(((address[1] << 24) | (address[2] << 16) | (address[3] << 8) | address[5]) ^ *(volatile u32 *)0x10000800);
                *(s32 *)(D_L39_00247914 + 0x284) = 0x15;
            } else if (selection == 2) {
                D_001A5E44[0] = 1;
                *(s32 *)(D_L39_00247914 + 0x284) = 0;
            } else if (selection == 3) {
                func_L39_0059DAD0(0, 0);
            } else {
                D_001DC324_sda = 0;
            }
        }
        return 1;
    }
    if (event == 5) {
        func_L39_00688340(0x17, 0, 0);
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        action = *(s32 *)(screen + 0x290);
        /* Online play seeds the connection settings before the transition. */
        if (action == 0) {
            networkAddress = &D_001A5CD0.address;
            *networkAddress = D_L39_00248E20;
            D_001A5CD0.port = 0x275B;
            D_001A5CD0.state = 0;
            D_001A5CD0.flag = 0;
            D_001A5CD0.online = 1;
            D_001A5CD0.connectMode = 1;
            D_L39_00242910 = -2;
            D_L39_00247A34 = 1;
            return 1;
        }
        if (action == 1) {
            D_001DC324_sda = 1;
            return 1;
        }
        if (action == 2) {
            D_001DC324_sda = 1;
            return 1;
        }
        if (action == 3) {
            D_001DC324_sda = 1;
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
    (*(MainMenuWidgetMethods **)(item + 0x60))->getPosition(item, &position[0], &position[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 4; j++) {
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
    func_L39_0068A2D0(screen, flags, 3, 3, position[0], position[1]);
    return 0;
}
/* localdecomp:end func_L39_006B0C90 */
