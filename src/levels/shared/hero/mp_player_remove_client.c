#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/mp_player_remove_client.h"

typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} GuberEventHeader;

/* localdecomp:start func_L39_00666E48 */
typedef struct { u8 pad0[0x1A14]; u8 is_local; u8 pad1[0x2524 - 0x1A15]; s32 body_moby; u8 pad2[0x2558 - 0x2528]; s32 client; } MpRemovedHeroView;
extern MpRemovedHeroView *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_00666E48, 32");
extern u8 mp_network_state[];
extern s32 net_is_keeping_client(void);
extern void mp_status_message_add(s32);
extern void hero_remove_items_mp(void *);
extern void autoaim_table_remove(s32);
extern void moby_remove(s32);
extern void vehicle_release_player(void *, s32);
extern void unit_adopt_orphans(void);
extern void guber_type7_client_left(s32, s32);

/* Removes the multiplayer player who belongs to a departing client: marks his slot, shows a
   message with the client's name, frees his hero and attachments, releases his vehicle seat and
   hands over the units and level gubers that console owned. */
void mp_player_remove_client(s32 *client) {
    s32 i;
    MpRemovedHeroView *player;
    for (i = 0; i < 8; i++) {
        if (mp_player_objects[i] == 0) continue;
        if (mp_player_objects[i]->client == 0) continue;
        if (mp_player_objects[i]->client != (s32)client) continue;
        if (mp_player_objects[i]->is_local != 0 && net_is_keeping_client() != 0) continue;
        player = mp_player_objects[i];
        if (mp_network_state[0x7D5 + i] != 2) {
            mp_network_state[0x7D5 + i] = 2;
            mp_status_message_add((s32)client + 0x1B0);
        }
        hero_remove_items_mp(player);
        autoaim_table_remove(player->body_moby);
        moby_remove(player->body_moby);
        player->body_moby = 0;
        player->client = 0;
        mp_player_objects[i] = 0;
        vehicle_release_player(player, *client);
        unit_adopt_orphans();
        guber_type7_client_left(i, *client);
        return;
    }
}
/* localdecomp:end func_L39_00666E48 */

LINKER_REMNANT("asm/levels", func_L39_00666F58);

/* localdecomp:start func_L39_00666F68 */
/* Always returns 0. */
s32 func_L39_00666F68(void) {
    return 0;
}
/* localdecomp:end func_L39_00666F68 */

/* localdecomp:start func_L39_00666F70 */
/* Returns 1 when the word at vehicle+0x32C, the team whose color the vehicle shows (-1 for
   none), equals the given team. */
s32 vehicle_is_team(u8 *vehicle, s32 team) {
    return *(s32 *)(vehicle + 0x32C) == team;
}
/* localdecomp:end func_L39_00666F70 */
