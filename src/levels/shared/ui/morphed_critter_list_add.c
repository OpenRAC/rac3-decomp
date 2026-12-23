#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/morphed_critter_list_add.h"

/* localdecomp:start func_L39_00557D20 */
extern s32 morphed_critter_list[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D590_00557D20, 64");
extern s32 morphed_critter_list_full(void);
extern s32 rand_below_mp(s32);
extern void morphed_critter_burst_mp(s32);

/* Adds a moby to the critter list; when the list is full, bursts a random one and takes its
   slot. */
void morphed_critter_list_add(s32 moby) {
    s32 i;
    s32 victim;

    if (morphed_critter_list_full() == 0) {
        for (i = 0; i < 16; i++) {
            if (morphed_critter_list[i] == 0) {
                morphed_critter_list[i] = moby;
                return;
            }
        }
    } else {
        victim = rand_below_mp(16);
        morphed_critter_burst_mp(morphed_critter_list[victim]);
        morphed_critter_list_remove(morphed_critter_list[victim]);
        morphed_critter_list[victim] = moby;
    }
}
/* localdecomp:end func_L39_00557D20 */
