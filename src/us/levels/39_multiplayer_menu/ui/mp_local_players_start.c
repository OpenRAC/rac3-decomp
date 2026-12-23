#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006AF070 (src/levels/39_multiplayer_menu/L39_006AF070.c) */
/* localdecomp:start func_L39_006AC720 */
extern u8 mp_network_state_us[];
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 D_L39_00240640_006AC720;
__asm__(".extern D_L39_00240640_006AC720, 16");
typedef struct LocalPlayersHostStateData {
    u8 pad0[0xF0];
    s16 fF0;
    u8 pad1[0x174 - 0xF2];
    s32 f174;
    s32 f178;
    s16 f17C;
} LocalPlayersHostStateData;
extern LocalPlayersHostStateData *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
typedef struct LocalPlayersWidgetMethods {
    u8 pad0[0xF0];
    void (*fF0)(void *);
} LocalPlayersWidgetMethods;
typedef struct LocalPlayersWidget {
    u8 pad0[0x60];
    LocalPlayersWidgetMethods *f60;
} LocalPlayersWidget;
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);
extern void func_00199B60(void);
extern void mp_menu_elements_free(void);
extern void level_request_mp(s32, s32);
extern int func_0019D650(void);

/* Starts a game session setup: raises a value in a table if under 8, sets global fields (mode 7, a
 * time 600 past a reference, player count), calls its object's vtable function, and calls
 * `level_request_mp` with a mode that depends on player count. */
void mp_local_players_start_us(LocalPlayersWidget *self)
{
    u8 *g = mp_network_state_us;
    s32 r;
    s32 v;

    r = mp_game_settings_extract_option(3, *(s32 *)(g + 0x5F4));
    if (r < 8) {
        mp_game_settings_insert_option(3, g + 0x5F4, r + 8);
    }
    mp_match_settings_ptr_us->fF0 = 7;
    mp_match_settings_ptr_us->f174 = *(s32 *)(g + 0x128) + 600;
    func_00199B60();
    self->f60->fF0(self);
    mp_menu_elements_free();
    *(s32 *)(g + 0x130) = *mp_local_player_count_us;
    mp_match_settings_ptr_us->f178 = *mp_local_player_count_us;
    v = mp_match_settings_ptr_us->f17C;
    if (*mp_local_player_count_us >= 2 && v <= 45) {
        v += 10;
    }
    level_request_mp(v, 0);
    D_L39_00240640_006AC720 = func_0019D650();
}
/* localdecomp:end func_L39_006AC720 */
