#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066D938 (src/levels/shared/L39_0066D938.c) */
typedef struct {
    char pad0[0x44];
    union {
        u8 b;
        s32 w;
    } team;
    char pad48[0x50 - 0x48];
    u8 unk50;
} Obj;

/* localdecomp:start func_L39_0066B030 */
typedef struct {
    s32 pad0;
    s32 f4;
    u8 pad8[0x2C];
    s32 f34;
    u8 pad38[0x18];
    u8 f50;
} ControlledGuber;
typedef struct {
    s32 pad[2];
    s32 f8;
} ControlGrantNetState;
extern void guber_owned_add(ControlledGuber *, s32);
extern ControlGrantNetState mp_network_state_us;

/* If `guber_type7_accept_event` accepts the arguments, stores arg1 in the entry's byte 0x50; if the entry's
 * id differs from the current id, sets it and calls `guber_owned_add`. */
void guber_type7_gain_control_us(ControlledGuber *arg0, u8 arg1, u8 arg2) {
    if (guber_type7_accept_event((Obj *)arg0, arg1, arg2) != 0) {
        arg0->f50 = arg1;
        if (arg0->f34 != mp_network_state_us.f8) {
            arg0->f34 = mp_network_state_us.f8;
            arg0->f4 = mp_network_state_us.f8;
            guber_owned_add(arg0, 0);
        }
    }
}
/* localdecomp:end func_L39_0066B030 */
