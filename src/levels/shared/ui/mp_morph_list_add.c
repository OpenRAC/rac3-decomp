#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_morph_list_add.h"

/* declared by functions of L39_0051E200.c, which this file was cut from */
extern s32 mp_morph_moby_count_b;

/* localdecomp:start func_L39_0051E2B0 */
extern s32 mp_morph_moby_list[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D450_0051E2B0, 64");
extern s32 mp_morph_moby_count_0051E2B0[] __attribute__((section(".sdata")));
extern s32 rand_below_mp(s32);
extern void mp_morph_creature_remove(s32, s32, s32);

/* Adds a moby to the live morph creature list. When the list is full, first ends a random entry
   and takes its slot. */
void mp_morph_list_add(s32 moby) {
    s32 i;
    s32 count;

    if (mp_morph_list_is_full() == 0) {
        for (i = 0; i < 16; i++) {
            if (mp_morph_moby_list[i] == 0) {
                mp_morph_moby_list[i] = moby;
                return;
            }
        }
        count = mp_morph_moby_count_b;
    } else {
        i = rand_below_mp(16);
        mp_morph_creature_remove(mp_morph_moby_list[i], 0, 0);
        mp_morph_list_remove(mp_morph_moby_list[i]);
        mp_morph_moby_list[i] = moby;
        count = mp_morph_moby_count_0051E2B0[0];
    }
    mp_morph_moby_count_0051E2B0[0] = count + 1;
}
/* localdecomp:end func_L39_0051E2B0 */
