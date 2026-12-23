#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/id_lists_publish.h"

/* localdecomp:start func_L40_00414BE0 */
typedef struct {
    s32 v[24];
    s32 n;
} IdListsVars;
extern s32 published_id_count __attribute__((section(".sdata")));
extern s32 published_id_list_first[];
extern s32 published_id_list_second[];
/* id_lists_publish: copies up to n (pVar +0xC0) ids from two lists in the moby's var block (12 each) to the globals `published_id_list_first` and `published_id_list_second`, and the count to `published_id_count`.
 * @param moby the moby holding the lists */
void id_lists_publish(u8 *moby) {
    IdListsVars *vars = *(IdListsVars **)(moby + 0x68);
    s32 index = 0;
    published_id_count = vars->n;
    if (index < vars->n) {
        s32 *d1 = published_id_list_first;
        s32 *d2 = published_id_list_second;
        do {
            d1[index] = vars->v[index];
            d2[index] = vars->v[index + 12];
            index++;
        } while (index < vars->n);
    }
}
/* localdecomp:end func_L40_00414BE0 */
