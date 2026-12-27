#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_main_menu_input.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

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
extern MainMenuOnlineData mp_network_state;
extern MainMenuBytesRef mp_master_server_address;
extern s32 D_001A5E44[];
extern u8 mp_menu_transition_pending;
__asm__(".extern D_L39_00247A34, 16");
extern f32 mp_menu_transition_time;
__asm__(".extern D_L39_00247A30, 16");
extern s32 mp_pending_game_mode;
__asm__(".extern D_L39_00242910, 16");
extern u8 mp_menu_transition_pending_sda;
extern struct MpMenuManager *mp_menu_manager;
__asm__(".extern D_L39_00247914, 16");
extern void mp_menu_elements_free(void);
extern void game_mode_push_mp(int, int, int, int, int);
extern void sce_cd_read_clock(void *);
extern void mp_srand(u32);
extern void mp_entry(s32, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct MainMenuWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
    u8 pad34[0xF0 - 0x34];
    void (*close)(void *);
} MainMenuWidgetMethods;


/*
 * Queue the selected play mode, profile editor or exit. Complete the transition once the fade
 * finishes. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_main_menu_input(struct MpMainMenuInputItem *screen, s32 event)
{
    u8 address[8];
    f32 position[2];
    MpMainMenuInputItemView *item;
    u8 **items;
    s32 j;
    s32 selection;
    s32 action;
    MainMenuBytesRef *networkAddress;
    s32 first;
    s32 last;
    s32 flags;

    if (mp_menu_transition_pending) {
        if (mp_menu_transition_time <= 0.0f) {
            selection = screen->unk_290;
            if (selection == 0) {
                D_001A5E44[0] = 0;
                (*(MainMenuWidgetMethods **)&screen->unk_60)->close(screen);
                mp_menu_elements_free();
                game_mode_push_mp(0xB, 2, 0, 0, 0);
            } else if (selection == 1) {
                D_001A5E44[0] = selection;
                sce_cd_read_clock(address);
                mp_srand(((address[1] << 24) | (address[2] << 16) | (address[3] << 8) | address[5]) ^ *(volatile u32 *)0x10000800);
                mp_menu_manager->goto_id = 0x15;
            } else if (selection == 2) {
                D_001A5E44[0] = 1;
                mp_menu_manager->goto_id = 0;
            } else if (selection == 3) {
                mp_entry(0, 0);
            } else {
                mp_menu_transition_pending_sda = 0;
            }
        }
        return 1;
    }
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        return 1;
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        action = screen->unk_290;
        /* Online play seeds the connection settings before the transition. */
        if (action == 0) {
            networkAddress = &mp_network_state.address;
            *networkAddress = mp_master_server_address;
            mp_network_state.port = 0x275B;
            mp_network_state.state = 0;
            mp_network_state.flag = 0;
            mp_network_state.online = 1;
            mp_network_state.connectMode = 1;
            mp_pending_game_mode = -2;
            mp_menu_transition_pending = 1;
            return 1;
        }
        if (action == 1) {
            mp_menu_transition_pending_sda = 1;
            return 1;
        }
        if (action == 2) {
            mp_menu_transition_pending_sda = 1;
            return 1;
        }
        if (action == 3) {
            mp_menu_transition_pending_sda = 1;
            return 1;
        }
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    selection = screen->unk_290;
    if (selection == -1) {
        return 0;
    }
    items = (u8 **)(screen->unk_110);
    item = *(u8 **)((u8 *)items + (selection << 2));
    (((MainMenuWidgetMethods *)item->unk_60))->getPosition(item, &position[0], &position[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 4; j++) {
        if (((struct MpWidget *)items[j])->state == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = screen->unk_290 != first;
    if (screen->unk_290 != last) {
        flags |= 2;
    }
    mp_menu_highlight_move(screen, flags, 3, 3, position[0], position[1]);
    return 0;
}
/* localdecomp:end func_L39_006B0C90 */
