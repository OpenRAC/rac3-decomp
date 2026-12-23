#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_manager_start.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* localdecomp:start func_L39_00685E30 */
/*
 * mp_menu_manager_start: Starts the lobby's screen manager. arg0 and arg1 give the arena (start
 * and size) the screens are built in; the manager takes its object (0x29C bytes) from it, and
 * the rest is left for the screens (D_001DC208_sda, D_001DC20C_sda). Then it builds the screen
 * object of every id 0 to 42 (`mp_menu_screen_create`) into the manager's table at +0x64; id 32
 * shares the object of id 31 (the city lobby). Finally it sets the capacity limits of the
 * multiplayer state record (`mp_lobby_context`: lists of 0x40, 6, 0x10, 0xE0, 0x100, 0xF, 0xA and
 * 0x32 entries), installs the chat message handler (`mp_chat_message_handle`) and clears the two state
 * bytes (`mp_chat_text_enabled` and `mp_chat_notice_enabled` starts as 1).
 */
extern s32 placement_new(s32, s32);
extern void *mp_menu_manager_init(void *);
extern s32 mp_menu_screen_create(void *, s32);
extern void mp_lobby_reserve_news(void *, s32);
extern void mp_lobby_reserve_buddies(void *, s32);
extern void mp_lobby_reserve_ignore(void *, s32);
extern void mp_lobby_reserve_clan_members(void *, s32);
extern void mp_lobby_reserve_clan_messages(void *, s32);
extern void mp_lobby_reserve_incoming_invitations(void *, s32);
extern void mp_lobby_reserve_outgoing_invitations(void *, s32);
extern void mp_lobby_reserve_challenges(void *, s32);
extern void mp_lobby_reserve_challenge_history(void *, s32);
extern s32 mp_lobby_reserve_games(void *, s32);
extern void mp_lobby_reserve_channel_players(void *, s32);
extern void mp_lobby_reserve_channels(void *, s32);
extern void mp_lobby_reserve_ranks(void *, s32);
extern void mp_lobby_reserve_clan_ranks(void *, s32);
extern s32 mp_lobby_reserve_cities(void *, s32);
extern void mp_chat_message_handle(void);

typedef struct {
    u8 pad0[0x64];
    s32 screens[0x20];
    s32 screen_32;
} MpMenuManagerScreens;

__asm__(".extern D_L39_0024D760, 16");
extern u8 *mp_lobby_context;
__asm__(".extern D_L39_0024D764, 16");
extern u8 mp_chat_text_enabled;
__asm__(".extern D_L39_0024D765, 16");
extern u8 mp_chat_notice_enabled;
__asm__(".extern D_001DC204_sda, 4");
extern MpMenuManagerScreens *mp_menu_manager;
__asm__(".extern D_001DC208_sda, 4");
extern s32 D_001DC208_sda;
__asm__(".extern D_001DC20C_sda, 4");
extern s32 D_001DC20C_sda;

void mp_menu_manager_start(s32 arena_start, s32 arena_size) {
    s32 i;

    D_001DC20C_sda = arena_size;
    D_001DC208_sda = arena_start;
    mp_menu_manager = mp_menu_manager_init((void *)placement_new(0x29C, arena_start));
    D_001DC208_sda += 0x29C;
    D_001DC20C_sda -= 0x29C;
    for (i = 0; i < 0x2B; i++) {
        if (i == 0x20) {
            mp_menu_manager->screen_32 = mp_menu_manager->screens[0x1F];
        } else {
            mp_menu_manager->screens[i] = mp_menu_screen_create(mp_menu_manager, i);
        }
    }
    mp_lobby_reserve_news(mp_lobby_context, 0x40);
    mp_lobby_reserve_buddies(mp_lobby_context, 0x40);
    mp_lobby_reserve_ignore(mp_lobby_context, 0x40);
    mp_lobby_reserve_clan_members(mp_lobby_context, 0x40);
    mp_lobby_reserve_clan_messages(mp_lobby_context, 6);
    mp_lobby_reserve_incoming_invitations(mp_lobby_context, 0x40);
    mp_lobby_reserve_outgoing_invitations(mp_lobby_context, 0x40);
    mp_lobby_reserve_challenges(mp_lobby_context, 0x10);
    mp_lobby_reserve_challenge_history(mp_lobby_context, 0x10);
    mp_lobby_reserve_games(mp_lobby_context, 0xE0);
    mp_lobby_reserve_channel_players(mp_lobby_context, 0xE0);
    mp_lobby_reserve_channels(mp_lobby_context, 0x100);
    mp_lobby_reserve_ranks(mp_lobby_context, 0xF);
    mp_lobby_reserve_clan_ranks(mp_lobby_context, 0xA);
    mp_lobby_reserve_cities(mp_lobby_context, 0x32);
    *(void **)(mp_lobby_context + 0x20) = mp_chat_message_handle;
    mp_chat_notice_enabled = 1;
    mp_chat_text_enabled = 0;
}
/* localdecomp:end func_L39_00685E30 */
