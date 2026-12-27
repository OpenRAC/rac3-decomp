#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_profile_load.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

extern struct MpMenuManager *mp_menu_manager;

/* localdecomp:start func_L39_00686048 */
__asm__(".extern D_001DC204_sda, 4");
extern u8 *mp_lobby_context;
extern u8 mp_network_state[];
extern void mp_strcpy(void *, void *);
extern s32 mp_player_record_is_valid(void *);
extern void mp_session_prepare(void *);

/*
 * Copies the profile of the player, account and clan into the lobby. Then it sets two flags on the
 * first screen.
 */
void mp_menu_profile_load(void) {
    struct MpLobbyContext *state = mp_lobby_context;
    struct MpNetworkState *record = mp_network_state;
    struct MpMenuProfileRecord *player;
    struct MpMenuProfileAccount *account;
    u8 *clan;
    s32 player_id;
    u8 flag_a, flag_b;

    state->first_error = 0;
    state->error = 0;
    player = *(s32 *)&state->connection;
    flag_a = record->online;
    flag_b = record->unk_2E5;
    player_id = record->port;
    clan = state->clan;
    account = *(s32 *)&state->account;
    player->flag_b = flag_b;
    player->flag_a = flag_a;
    mp_strcpy(&player->unk_11[0], record->unk_182);
    player->player_id = player_id;
    if (mp_player_record_is_valid(player)) {
        mp_session_prepare(player);
    }

    account->account_id = record->account;
    mp_strcpy(account->unk_04, record->name);
    account->unk_28 = record->city_id;
    account->unk_2C = record->unk_74[0];

    *(s32 *)clan = record->clan_id;
    clan[0x34] = record->unk_3C[33];
    mp_strcpy(clan + 4, record->unk_3C);

    {
        u8 *first_screen = (mp_menu_manager->screens[0]);
        first_screen[0x2B8] = 1;
        first_screen[0x2B9] = 1;
    }
}
/* localdecomp:end func_L39_00686048 */
