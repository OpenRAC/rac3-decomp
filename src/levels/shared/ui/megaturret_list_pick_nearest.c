#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/megaturret_list_pick_nearest.h"


/* localdecomp:start func_L01_0032FB80 */
extern u8 megaturret_list[];
extern void nearest_mobys_pick(void *a0);

/* Activates the deployed upgraded turrets nearest the hero. */
void megaturret_list_pick_nearest(void) {
    nearest_mobys_pick(megaturret_list);
}
/* localdecomp:end func_L01_0032FB80 */
