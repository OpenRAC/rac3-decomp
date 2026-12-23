#include "common.h"

/* localdecomp:start func_L04_00379410 */
typedef int u128_00378010 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern void func_L04_00379690(u8 *);
extern void func_003C7C38(u8 *);
/* Spawns the glowing relay (class 6239) at a point where a laser beam is redirected and returns
   it, or 0 if it could not be spawned. */
u8 *func_L04_00379410(u128_00378010 *position) {
    u8 *relay = func_003C24B0(6239, 128);
    if (relay != 0) {
        *(s16 *)(relay + 50) = 64;
        relay[48] = 40;
        relay[32] = 0;
        *(u128_00378010 *)(relay + 16) = *position;
        func_L04_00379690(relay);
        func_003C7C38(relay);
    }
    return relay;
}
/* localdecomp:end func_L04_00379410 */
