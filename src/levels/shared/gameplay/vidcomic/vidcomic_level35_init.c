#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00359980 */
extern u8 *moby_array;
extern u32 scene_seen_bits_2[];
extern u8 popup_queue[];
extern void moby_set_triggered(void *, s32);
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD4];
    /* 0xD4 */ s32 unk_D4;
} VidcomicLevel35InitVars;


/* Level 35 start-up: triggers the moby named at the start of pvars if there is one, then plays
   the level's opening scene unless its seen bit is already set. */
s32 vidcomic_level35_init(struct Moby *controller) {
    VidcomicLevel35InitVars *vars = controller->pvar;
    s32 moby_index = *(s32 *)vars;

    if (moby_index != -1) {
        moby_set_triggered(moby_array + (moby_index << 8), 1);
    }
    if (!(scene_seen_bits_2[0] & 0x200)) {
        popup_queue_push(popup_queue, 41);
        moby_index = popup_queue_show_next(popup_queue);
        vars->unk_D4 = 1;
        return moby_index;
    }
}
/* localdecomp:end func_L30_00359980 */
