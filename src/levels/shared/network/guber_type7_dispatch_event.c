#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0066C808.c, which this file was cut from */
typedef struct {
    u8 pad0[52];
    u16 unk34;
} GuberSourceMoby;
typedef struct {
    u8 pad0[8];
    s32 unk8;
} MobyClassGuberInfo;
extern MobyClassGuberInfo *moby_class_interface(GuberSourceMoby *);
extern u8 *guber_type7_channel;

/* localdecomp:start func_L39_0066D348 */
extern MobyClassGuberInfo *moby_class_interface(GuberSourceMoby *);
extern u8 *guber_type7_channel;
typedef struct { u8 pad[0x1C]; void (*fn)(s32, s32); } GuberEventInterface;
typedef struct { u8 pad[0x18]; s32 x18; } DispatchedGuber;
extern void guber_type7_handle_control_event(void);
/* Delivers a guber event to a type-7 guber: the special channel guber handles control events
   itself, any other passes it to its moby's class interface. */
void guber_type7_dispatch_event(DispatchedGuber *guber, s32 event) {
    if (guber == (*(DispatchedGuber * *)&guber_type7_channel)) {
        guber_type7_handle_control_event();
    } else {
        ((GuberEventInterface * (*)(s32))moby_class_interface)(guber->x18)->fn(guber->x18, event);
    }
}
/* localdecomp:end func_L39_0066D348 */
