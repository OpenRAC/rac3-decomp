#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003D0910 */
__asm__(".extern D_L01_001DF360, 4");
extern s32 D_L01_001DF360 __attribute__((section(".sdata")));
extern s32 no_look_timer_us __attribute__((section(".data")));
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* Copies an sdata global into `no_look_timer_us`, then calls `message_slot_show` with constant arguments (0,
 * 5, 0, 1, 0, 0, 0). */
void ride_block_look_us(void) {
    no_look_timer_us = D_L01_001DF360;
    message_slot_show(0, 5, 0, 1, 0, 0, 0);
}
/* localdecomp:end func_L01_003D0910 */
