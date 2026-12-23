#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/morph_creature_list_add.h"

/* declared by functions of L39_00528A88.c, which this file was cut from */
extern s32 morph_creature_count;

/* localdecomp:start func_L39_00528B38 */
extern s32 morph_creature_list[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D4A0_00528B38, 64");
extern s32 morph_creature_count;
extern s32 morph_creature_list_is_full(void);
extern void morph_creature_list_remove(s32 a0);
extern s32 rand_below_mp(s32);
extern void morph_creature_burst(s32);

/* Adds the creature to the creature list and counts it. When the list is full, a randomly chosen
   creature is burst and the new one takes its slot. */
void morph_creature_list_add(s32 creature) {
    s32 i;

    if (morph_creature_list_is_full() == 0) {
        for (i = 0; i < 16; i++) {
            if (morph_creature_list[i] == 0) {
                morph_creature_list[i] = creature;
                return;
            }
        }
    } else {
        i = rand_below_mp(16);
        morph_creature_burst(morph_creature_list[i]);
        morph_creature_list_remove(morph_creature_list[i]);
        morph_creature_list[i] = creature;
    }
    morph_creature_count++;
}
/* localdecomp:end func_L39_00528B38 */
