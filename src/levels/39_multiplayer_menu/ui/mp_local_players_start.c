#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_local_players_start.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} MpStartWidgetMethods;
typedef struct {
    u8 pad0[0x60];
    MpStartWidgetMethods *vt;
} MpStartWidget;

/* localdecomp:start func_L39_006AF070 */
extern u8 mp_network_state[];
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern s32 D_002404C0;
__asm__(".extern D_002404C0, 16");
typedef struct LocalPlayersHostStateData {
    u8 pad0[0xF0];
    s16 hostState;
    u8 pad1[0x174 - 0xF2];
    s32 startTime;
    s32 players;
    s16 level;
} LocalPlayersHostStateData;
extern LocalPlayersHostStateData *net_game_settings;
__asm__(".extern D_00241640, 16");
typedef struct LocalPlayersWidgetMethods {
    u8 pad0[0xF0];
    void (*close)(void *);
} LocalPlayersWidgetMethods;
typedef struct LocalPlayersWidget {
    u8 pad0[0x60];
    LocalPlayersWidgetMethods *methods;
} LocalPlayersWidget;
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);
extern void net_destroy_game_settings(void);
extern void mp_menu_elements_free(void);
extern void level_request_mp(s32, s32);
extern int mp_rand(void);

/* mp_local_players_start: (screen) Set host state 7, schedule the start 600 clock units ahead
 * and hand off to the map loader. */
void mp_local_players_start(LocalPlayersWidget *screen)
{
    u8 *network = mp_network_state;
    s32 option;
    s32 level;

    option = mp_game_settings_extract_option(3, *(s32 *)(network + 0x5F4));
    if (option < 8) {
        mp_game_settings_insert_option(3, network + 0x5F4, option + 8);
    }
    net_game_settings->hostState = 7;
    net_game_settings->startTime = *(s32 *)(network + 0x128) + 600;
    net_destroy_game_settings();
    screen->methods->close(screen);
    mp_menu_elements_free();
    *(s32 *)(network + 0x130) = *local_player_count_ptr;
    net_game_settings->players = *local_player_count_ptr;
    level = net_game_settings->level;
    if (*local_player_count_ptr >= 2 && level <= 45) {
        level += 10;
    }
    level_request_mp(level, 0);
    D_002404C0 = mp_rand();
}
/* localdecomp:end func_L39_006AF070 */

LINKER_REMNANT("asm/levels", func_L39_006AF160);
