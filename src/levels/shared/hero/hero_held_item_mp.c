#include "common.h"

/* localdecomp:start func_L39_006212E8 */
s32 func_L39_006212E8(void *hero) {
    if ((*(s32 *)((u8 *)hero + 0x474)) == 2) {
        return (*(s32 *)((u8 *)hero + 0x478));
    }
    return -1;
}
/* localdecomp:end func_L39_006212E8 */

/* localdecomp:start func_L39_00621308 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0xA0];
    u128_t q0A0;
    u8 padB0[0x2348 - 0xB0];
    s32 next;
    s32 trail_count;
} S_00621308;

/* Records the hero's position (+0xA0) in its 32-entry position trail at +0x1DC0 (next index at
   +0x2348, count at +0x234C). */
void func_L39_00621308(S_00621308 *hero) {
    *(u128_t *)((hero->next << 4) + (s32)hero + 0x1DC0) = hero->q0A0;
    hero->next = (hero->next + 1) % 32;
    hero->trail_count++;
    if (hero->trail_count > 32) {
        hero->trail_count = 32;
    }
}
/* localdecomp:end func_L39_00621308 */

/* localdecomp:start func_L39_00621370 */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0xA0];
    u128 xA0;
    u8 padB0[0x1DC0 - 0xB0];
    u128 x1DC0;
    u8 pad1DD0[0x2348 - 0x1DD0];
    s32 x2348;
    s32 x234C;
} func_0061EBD0_t;

/* Restarts the hero's position trail with just the current position. */
void func_L39_00621370(func_0061EBD0_t *hero) {
    hero->x2348 = 1;
    hero->x1DC0 = hero->xA0;
    hero->x234C = 1;
}
/* localdecomp:end func_L39_00621370 */
