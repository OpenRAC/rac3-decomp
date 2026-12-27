#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006AC720 */
extern u8 mp_network_state_us[];
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 D_L39_00240640_006AC720;
__asm__(".extern D_L39_00240640_006AC720, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
typedef struct LocalPlayersWidgetMethods {
    u8 pad0[0xF0];
    void (*unk_F0)(void *);
} LocalPlayersWidgetMethods;
typedef struct LocalPlayersWidget {
    u8 pad0[0x60];
    LocalPlayersWidgetMethods *unk_60;
} LocalPlayersWidget;
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);
extern void net_destroy_game_settings_us(void);
extern void mp_menu_elements_free(void);
extern void level_request_mp_us(s32, s32);
extern int mp_rand_us(void);

/* Starts a game session setup: raises a value in a table if under 8, sets global fields (mode 7, a
 * time 600 past a reference, player count), calls its object's vtable function, and calls
 * `level_request_mp_us` with a mode that depends on player count. */
void mp_local_players_start_us(LocalPlayersWidget *self)
{
    struct MpNetworkState *g = mp_network_state_us;
    s32 r;
    s32 v;

    r = mp_game_settings_extract_option(3, g->options);
    if (r < 8) {
        mp_game_settings_insert_option(3, &g->options, r + 8);
    }
    mp_match_settings_ptr_us->slot_states[0] = 7;
    mp_match_settings_ptr_us->start_time = g->time + 600;
    net_destroy_game_settings_us();
    self->unk_60->unk_F0(self);
    mp_menu_elements_free();
    g->player_count = *mp_local_player_count_us;
    mp_match_settings_ptr_us->player_count = *mp_local_player_count_us;
    v = mp_match_settings_ptr_us->level;
    if (*mp_local_player_count_us >= 2 && v <= 45) {
        v += 10;
    }
    level_request_mp_us(v, 0);
    D_L39_00240640_006AC720 = mp_rand_us();
}
/* localdecomp:end func_L39_006AC720 */
