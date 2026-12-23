#include "common.h"

typedef struct { char pad0[0x12C]; int count; char pad1[0x18]; int list[1]; } S;

/* localdecomp:start func_L39_0061CEA0 */
typedef struct {
    u8 pad[4];
    s32 (*f4)(void *);
    u8 pad8[24];
    s32 (*f32)(void *);
} V61A728;

typedef struct O61A728 {
    u8 pad[184];
    struct O61A728 *parent;
} O61A728;

extern V61A728 *func_L39_005C1018(O61A728 *);

/* Returns the guber behind a moby: first whatever the +0x20 entry of its class interface gives,
   otherwise the guber of its topmost parent (+0xB8). Returns 0 when neither has one; probably
   used to find who is responsible for a hit. */
s32 func_L39_0061CEA0(O61A728 *moby) {
    s32 guber = 0;
    V61A728 *interface;

    if (func_L39_005C1018(moby) != 0) {
        guber = func_L39_005C1018(moby)->f32(moby);
        if (guber != 0) {
            return guber;
        }
    }
    while (moby->parent != 0) {
        moby = moby->parent;
    }
    interface = func_L39_005C1018(moby);
    if (interface != 0) {
        guber = interface->f4(moby);
    }
    return guber;
}
/* localdecomp:end func_L39_0061CEA0 */

/* localdecomp:start func_L39_0061CF40 */
extern s32 func_L39_0061CEA0(O61A728 *o);

/* Returns the guber behind the moby passed in (func_L39_0061CEA0, which receives the argument
   unchanged) when it is a player guber (type 0), else 0. */
u8 *func_L39_0061CF40(void) {
    u8 *guber = ((u8 * (*)())func_L39_0061CEA0)();
    if (guber != 0 && (guber[3] & 0xF) == 0) {
        return guber;
    }
    return 0;
}
/* localdecomp:end func_L39_0061CF40 */

/* localdecomp:start func_L39_0061CF78 */
extern S D_001A5CD0;

/* Returns 1 when the client index `client_index` is in the list of clients present (count at
   +0x12C, list at +0x148 of the network state), else 0. */
int func_L39_0061CF78(int client_index)
{
    int i;
    for (i = 0; i < D_001A5CD0.count; i++) {
        if (D_001A5CD0.list[i] == client_index)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0061CF78 */
