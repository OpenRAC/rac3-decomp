#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_morph_list_clear.h"

/* localdecomp:start func_L39_0051E200 */
extern s32 mp_morph_moby_list_last[];

/* Clears the 16 slots of the live morph creature list (`mp_morph_moby_list`). Carried over from
   rac4-decomp's func_004F4E58. */
void mp_morph_list_clear(void) {
    s32 i;
    s32 *p;
    i = 0xF;
    p = &mp_morph_moby_list_last[0];
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
/* localdecomp:end func_L39_0051E200 */

/* localdecomp:start func_L39_0051E230 */
extern s32 mp_morph_moby_list[];

/* Returns 1 if all 16 slots of the live morph creature list are taken, else 0. */
s32 mp_morph_list_is_full(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (mp_morph_moby_list[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_0051E230 */

/* localdecomp:start func_L39_0051E268 */
extern s32 mp_morph_moby_count[];
extern s32 mp_morph_moby_list[];
extern s32 mp_morph_moby_count_b;
/* Removes moby a0 from the live morph creature list and stores the new count. */
void mp_morph_list_remove(s32 moby) {
    s32 count = mp_morph_moby_count[0];
    s32 i = 0;
    s32 *slot = mp_morph_moby_list;
    do {
        if (*slot == moby) {
            *slot = 0;
            count--;
            break;
        }
        i++;
        slot++;
    } while (i < 16);
    mp_morph_moby_count_b = count;
}
/* localdecomp:end func_L39_0051E268 */
