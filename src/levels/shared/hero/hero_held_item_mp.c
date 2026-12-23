#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006212E8 */
s32 hero_held_item_mp(void *ratchet) {
    if ((*(s32 *)((u8 *)ratchet + 0x474)) == 2) {
        return (*(s32 *)((u8 *)ratchet + 0x478));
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
} MpHeroTrailView;

/* Records the hero's position (+0xA0) in its 32-entry position trail at +0x1DC0 (next index at
   +0x2348, count at +0x234C). */
void hero_trail_push_mp(MpHeroTrailView *ratchet) {
    *(u128_t *)((ratchet->next << 4) + (s32)ratchet + 0x1DC0) = ratchet->q0A0;
    ratchet->next = (ratchet->next + 1) % 32;
    ratchet->trail_count++;
    if (ratchet->trail_count > 32) {
        ratchet->trail_count = 32;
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
void hero_trail_reset_mp(func_0061EBD0_t *ratchet) {
    ratchet->x2348 = 1;
    ratchet->x1DC0 = ratchet->xA0;
    ratchet->x234C = 1;
}
/* localdecomp:end func_L39_00621370 */
