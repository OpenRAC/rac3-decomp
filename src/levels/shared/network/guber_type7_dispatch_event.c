#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/network_types.h"

extern MobyClassGuberInfo *moby_class_interface(struct Moby *);
extern u8 *guber_type7_channel;

/* localdecomp:start func_L39_0066D348 */
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ void (*fn)(s32, s32);
} GuberEventInterface;
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 unk_18;
} DispatchedGuber;
extern void guber_type7_handle_control_event(void);
/* Delivers a guber event to a type-7 guber: the special channel guber handles control events
   itself, any other passes it to its moby's class interface. */
void guber_type7_dispatch_event(DispatchedGuber *guber, s32 event) {
    if (guber == (*(DispatchedGuber * *)&guber_type7_channel)) {
        guber_type7_handle_control_event();
    } else {
        ((GuberEventInterface * (*)(s32))moby_class_interface)(guber->unk_18)->fn(guber->unk_18, event);
    }
}
/* localdecomp:end func_L39_0066D348 */
