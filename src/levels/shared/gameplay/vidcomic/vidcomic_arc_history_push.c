#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_00349DD0 */
typedef struct {
    u8 pad[0x4C];
    f32 hist[16];
} VidcomicArcHistory;


extern s32 vidcomic_arc_history_length;

/* Shifts the hazard's history of progress values along by one and stores value as the newest. */
void vidcomic_arc_history_push(struct Moby *moby, f32 value) {
    VidcomicArcHistory *vars;
    s32 i;
    vars = moby->pvar;
    for (i = vidcomic_arc_history_length - 1; i >= 0; i--) {
        vars->hist[i + 1] = vars->hist[i];
    }
    vars->hist[1] = value;
}
/* localdecomp:end func_L31_00349DD0 */
