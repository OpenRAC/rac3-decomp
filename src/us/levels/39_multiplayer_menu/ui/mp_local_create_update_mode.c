#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 reserved0[0x78];
    s32 (*check)(void *);
    u8 reserved7C[0x10];
    s32 (*get)(void *);
} LocalCreateWidgetMethods10;

typedef struct {
    u8 reserved[0x60];
    LocalCreateWidgetMethods10 *vtable;
} LocalCreateWidget11;

typedef struct {
    u8 reserved0[0x114];
    LocalCreateWidget11 *interface;
    u8 reserved118[0x190];
    s32 count;
    u8 reserved2AC[8];
    s32 status;
    u8 reserved2B8[0x2C];
    u8 active;
} LocalCreateModeData;

extern void net_set_mode_defaults_us(s32);

/* localdecomp:start func_L39_006AA4C0 */
/* Asks the actor's interface for a count and a check result, adds 1 to the count unless the result
 * is 3, and sets the actor's status and active flags to 0 when the count is 2, else to 1. Then
 * calls `net_set_mode_defaults_us` with the count. */
void mp_local_create_update_mode_us(LocalCreateModeData *actor) {
    LocalCreateWidget11 *interface = actor->interface;
    s32 result;
    actor->count = interface->vtable->get(interface);
    interface = actor->interface;
    result = interface->vtable->check(interface);
    if (result - 1 != 2) {
        ++actor->count;
    }
    if (actor->count == 2) {
        actor->status = 0;
        actor->active = 0;
    } else {
        s32 active = 1;
        actor->active = (actor->status = active);
    }
    net_set_mode_defaults_us(actor->count);
}
/* localdecomp:end func_L39_006AA4C0 */
