#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct VidcomicTargetEventVars {
    u8 pad[4];
    s32 moby_index;
    s32 moby_index2;
    u8 pad2[0x94];
    s32 unk_A0[3];
} VidcomicTargetEventVars;

/* localdecomp:start func_L30_00359D78 */
extern struct Moby *moby_array;
extern u8 camera_position[];
extern void vidcomic_iris_start(struct Moby *m, u8 *p, s32 n);

/* Level 36 event: when either watched moby reaches state 0x42 for the first time, flags that
   event and starts a 500-frame iris transition. */
void vidcomic_level36_check_targets(struct Moby *controller) {
    VidcomicTargetEventVars *vars = controller->pvar;
    s32 target = -1;

    if (vars->unk_A0[1] == 0) {
        if (moby_array[vars->moby_index].state == 0x42) {
            target = 0;
        }
    }
    if (vars->unk_A0[2] == 0) {
        if (moby_array[vars->moby_index2].state == 0x42) {
            target = 1;
        }
    }
    if (target != -1) {
        vars->unk_A0[target + 1] = 1;
        vidcomic_iris_start(controller, camera_position, 500);
    }
}
/* localdecomp:end func_L30_00359D78 */

/* localdecomp:start func_L30_00359E20 */
typedef struct VidcomicTargetStartVars {
    u8 pad[4];
    s32 moby_index;
    s32 moby_index2;
    s32 moby_index3;
    s32 moby_index4;
    u8 pad2[0x90];
    s32 unk_A4[3];
} VidcomicTargetStartVars;
extern u8 player_bolts[];
extern void moby_set_triggered(void *, s32);

/* Level 36 start-up: clears the two event flags and, for each event already saved in the
   checkpoint flags, marks it done, triggers its moby and sets its target to state 0x42. */
void vidcomic_level36_init(struct Moby *controller) {
    VidcomicTargetStartVars *vars = controller->pvar;

    vars->unk_A4[0] = 0;
    vars->unk_A4[1] = 0;
    vars->unk_A4[2] = 0;
    if (player_bolts[0x77] & 2) {
        vars->unk_A4[0] = 3;
        moby_set_triggered(&moby_array[vars->moby_index3], 1);
        moby_array[vars->moby_index].state = 0x42;
    }
    if (player_bolts[0x77] & 4) {
        vars->unk_A4[1] = 3;
        moby_set_triggered(&moby_array[vars->moby_index4], 1);
        moby_array[vars->moby_index2].state = 0x42;
    }
}
/* localdecomp:end func_L30_00359E20 */
