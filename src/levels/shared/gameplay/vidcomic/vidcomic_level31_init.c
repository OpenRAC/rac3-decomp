#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_003593A0 */
extern s32 scene_seen_bits[];
extern u8 popup_queue[];
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
/* Level 31 start-up: plays the level's opening scene unless its seen bit is already set, and
   marks the controller as waiting for it. */
void vidcomic_level31_init(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    unsigned long seen_bits;
    *(s32 *)(vars + 164) = 0;
    seen_bits = scene_seen_bits[0];
    if (!((seen_bits >> 1) & 1)) {
        popup_queue_push(popup_queue, 33);
        popup_queue_show_next(popup_queue);
        *(s32 *)(vars + 212) = 1;
    }
}
/* localdecomp:end func_L30_003593A0 */
