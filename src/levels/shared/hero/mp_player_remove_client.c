#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/mp_player_remove_client.h"
#include "structs/mp_hero.h"

typedef void (*Fn_6600D8)(void *, void *);

/* localdecomp:start func_L39_00666E48 */
extern struct MpHero *mp_player_objects[8] __attribute__((section(".sdata")));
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

typedef struct {
    /* 0x000 */ u8 pad_00[0x32C];
    /* 0x32C */ s32 unk_32C;
} MpPlayerRemoveClientVehicle;


/* Removes the multiplayer player who belongs to a departing client: marks his slot, shows a
   message with the client's name, frees his hero and attachments, releases his vehicle seat and
   hands over the units and level gubers that console owned. */
void mp_player_remove_client(s32 *client) {
    s32 i;
    struct MpHero *player;
    for (i = 0; i < 8; i++) {
        if (mp_player_objects[i] == 0) continue;
        if (mp_player_objects[i]->net_data == 0) continue;
        if ((s32)mp_player_objects[i]->net_data != (s32)client) continue;
        if (mp_player_objects[i]->is_local != 0 && net_is_keeping_client() != 0) continue;
        player = mp_player_objects[i];
        if (mp_network_state[0x7D5 + i] != 2) {
            mp_network_state[0x7D5 + i] = 2;
            mp_status_message_add((s32)client + 0x1B0);
        }
        hero_remove_items_mp(player);
        autoaim_table_remove((s32)player->body_moby);
        moby_remove((s32)player->body_moby);
        player->body_moby = 0;
        player->net_data = 0;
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
s32 vehicle_is_team(MpPlayerRemoveClientVehicle *vehicle, s32 team) {
    return vehicle->unk_32C == team;
}
/* localdecomp:end func_L39_00666F70 */
