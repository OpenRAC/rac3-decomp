#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L30_003593A0 */
extern s32 scene_seen_bits[];
extern u8 popup_queue[];
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
/* Level 31 start-up: plays the level's opening scene unless its seen bit is already set, and
   marks the controller as waiting for it. */
void vidcomic_level31_init(struct Moby *controller) {
    struct VidcomicLevel31Vars *vars = controller->pvar;
    unsigned long seen_bits;
    vars->unk_A4 = 0;
    seen_bits = scene_seen_bits[0];
    if (!((seen_bits >> 1) & 1)) {
        popup_queue_push(popup_queue, 33);
        popup_queue_show_next(popup_queue);
        vars->unk_D4 = 1;
    }
}
/* localdecomp:end func_L30_003593A0 */
