#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0062AD60 */
typedef int q128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0xA0];
    q128 cur;
    char padB0[0x1DC0 - 0xB0];
    q128 hist[32];
    char pad1FC0[0x2348 - 0x1FC0];
    s32 pos;
    s32 count;
} Obj;

extern s32 hero_collision_pass_mp(Obj *, s32);

/* Runs the hero's collision pass, and while it fails (up to 16 tries) steps back through his
   position history and tries from there. */
void hero_collide_or_rewind_mp(Obj *ratchet) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (hero_collision_pass_mp(ratchet, i) == 1) {
            return;
        }
        if (ratchet->count >= 2) {
            ratchet->count--;
            ratchet->pos = (ratchet->pos + 31) % 32;
        }
        ratchet->cur = ((Obj *)((char *)ratchet + ratchet->pos * 16))->hist[0];
    }
}
/* localdecomp:end func_L39_0062AD60 */
