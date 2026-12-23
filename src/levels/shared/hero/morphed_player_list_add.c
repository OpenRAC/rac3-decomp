#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/morphed_player_list_add.h"

/* declared by functions of L39_00556C10.c, which this file was cut from */
extern s32 morphed_player_count_mp_b;

/* localdecomp:start func_L39_00556CC0 */
extern s32 morphed_player_list_mp[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D548_00556CC0, 64");
extern s32 morphed_player_count_mp_00556CC0[] __attribute__((section(".sdata")));
extern s32 rand_below_mp(s32);
extern void morphed_player_end_mp(s32, s32, s32);
extern s32 morphed_player_list_full(void);
extern void morphed_player_list_remove(s32);

/* Adds a moby to the player animal list; when the list is full, ends a random one and takes its
   slot. */
void morphed_player_list_add(s32 moby) {
    s32 i;
    s32 count;

    if (morphed_player_list_full() == 0) {
        for (i = 0; i < 16; i++) {
            if (morphed_player_list_mp[i] == 0) {
                morphed_player_list_mp[i] = moby;
                return;
            }
        }
        count = morphed_player_count_mp_b;
    } else {
        i = rand_below_mp(16);
        morphed_player_end_mp(morphed_player_list_mp[i], 0, 0);
        morphed_player_list_remove(morphed_player_list_mp[i]);
        morphed_player_list_mp[i] = moby;
        count = morphed_player_count_mp_00556CC0[0];
    }
    morphed_player_count_mp_00556CC0[0] = count + 1;
}
/* localdecomp:end func_L39_00556CC0 */
