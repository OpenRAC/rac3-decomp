#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A1D30 */
extern s32 rand_int(s32, s32);

/* Chooses the ring boss's next movement point (pvars +0x22A) among the four in pvars +0x90,
   avoiding the point at +0xF0 and, with three or more, the current one. With fewer than two
   points it uses +0xF0. */
void vidcomic4_ring_boss_pick_move_point(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 count;
    s32 i;
    s32 skip;

    count = 0;
    for (i = 0; i < 4; i++) {
        s32 *ids = (s32 *)(pvars + 0x90);
        if (ids[i] != -1) {
            count++;
        }
    }
    if (count >= 2) {
        if (count == 2) {
            for (i = 0; i < 4; i++) {
                s32 *ids = (s32 *)(pvars + 0x90);
                if (ids[i] != -1 && i != *(s32 *)(pvars + 0xF0)) {
                    *(s16 *)(pvars + 0x22A) = i;
                }
            }
            return;
        }
        skip = rand_int(0, count - 3);
        for (i = 0; i < 4; i++) {
            for (i = 0; i < 4; i++) {
                s32 *ids = (s32 *)(pvars + 0x90);
                if (ids[i] != -1 && i != *(s32 *)(pvars + 0xF0) && i != *(s16 *)(pvars + 0x22A)) {
                    if (skip == 0) {
                        *(s16 *)(pvars + 0x22A) = i;
                        return;
                    }
                    skip--;
                }
            }
        }
    }
    *(s16 *)(pvars + 0x22A) = *(s32 *)(pvars + 0xF0);
}
/* localdecomp:end func_L32_003A1D30 */
