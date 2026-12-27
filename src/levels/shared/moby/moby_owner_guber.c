#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L39_0061CEA0 */
typedef struct {
    u8 pad[4];
    s32 (*unk_04)(void *);
    u8 pad8[24];
    s32 (*f32)(void *);
} GuberClassInterface;


extern GuberClassInterface *moby_class_interface(struct Moby *);

/*
 * Returns the guber behind a moby: first whatever the +0x20 entry of its class interface gives,
 * otherwise the guber of its topmost parent. Returns 0 when neither has one; probably used to find
 * who is responsible for a hit.
 */
s32 moby_owner_guber(struct Moby *moby) {
    s32 guber = 0;
    GuberClassInterface *interface;

    if (moby_class_interface(moby) != 0) {
        guber = moby_class_interface(moby)->f32(moby);
        if (guber != 0) {
            return guber;
        }
    }
    while (moby->parent != 0) {
        moby = moby->parent;
    }
    interface = moby_class_interface(moby);
    if (interface != 0) {
        guber = interface->unk_04(moby);
    }
    return guber;
}
/* localdecomp:end func_L39_0061CEA0 */

/* localdecomp:start func_L39_0061CF40 */
extern s32 moby_owner_guber(struct Moby *o);

/* Returns the guber behind the moby passed in (`moby_owner_guber`, which receives the argument
   unchanged) when it is a player guber (type 0), else 0. */
u8 *moby_owner_player(void) {
    u8 *guber = ((u8 * (*)())moby_owner_guber)();
    if (guber != 0 && (guber[3] & 0xF) == 0) {
        return guber;
    }
    return 0;
}
/* localdecomp:end func_L39_0061CF40 */

/* localdecomp:start func_L39_0061CF78 */
extern struct MpNetworkState mp_network_state;

/*
 * Returns 1 when the client index `client_index` is in the list of clients present (count, list of
 * the network state), else 0.
 */
int mp_client_present(int client_index)
{
    int i;
    for (i = 0; i < mp_network_state.client_count; i++) {
        if (mp_network_state.clients[i] == client_index)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0061CF78 */
