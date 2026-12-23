#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct { char pad0[0x12C]; int count; char pad1[0x18]; int list[1]; } S;

/* localdecomp:start func_L39_0061CEA0 */
typedef struct {
    u8 pad[4];
    s32 (*f4)(void *);
    u8 pad8[24];
    s32 (*f32)(void *);
} GuberClassInterface;

typedef struct GuberOwnerMoby {
    u8 pad[184];
    struct GuberOwnerMoby *parent;
} GuberOwnerMoby;

extern GuberClassInterface *moby_class_interface(GuberOwnerMoby *);

/* Returns the guber behind a moby: first whatever the +0x20 entry of its class interface gives,
   otherwise the guber of its topmost parent (+0xB8). Returns 0 when neither has one; probably
   used to find who is responsible for a hit. */
s32 moby_owner_guber(GuberOwnerMoby *moby) {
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
        guber = interface->f4(moby);
    }
    return guber;
}
/* localdecomp:end func_L39_0061CEA0 */

/* localdecomp:start func_L39_0061CF40 */
extern s32 moby_owner_guber(GuberOwnerMoby *o);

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
extern S mp_network_state;

/* Returns 1 when the client index `client_index` is in the list of clients present (count at
   +0x12C, list at +0x148 of the network state), else 0. */
int mp_client_present(int client_index)
{
    int i;
    for (i = 0; i < mp_network_state.count; i++) {
        if (mp_network_state.list[i] == client_index)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0061CF78 */
