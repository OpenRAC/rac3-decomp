#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef struct VidcomicTargetMoby {
    u8 pad[0x20];
    u8 type;
    u8 pad2[0xDF];
} VidcomicTargetMoby;
typedef struct VidcomicTargetEventVars {
    u8 pad[4];
    s32 i4;
    s32 i8;
    u8 pad2[0x94];
    s32 fA0[3];
} VidcomicTargetEventVars;

/* localdecomp:start func_L30_00359D78 */
extern VidcomicTargetMoby *moby_array;
extern u8 camera_position[];
extern void vidcomic_iris_start(u8 *m, u8 *p, s32 n);

/* Level 36 event: when either watched moby reaches state 0x42 for the first time, flags that
   event and starts a 500-frame iris transition. */
void vidcomic_level36_check_targets(u8 *controller) {
    VidcomicTargetEventVars *vars = *(VidcomicTargetEventVars **)(controller + 0x68);
    s32 target = -1;

    if (vars->fA0[1] == 0) {
        if (moby_array[vars->i4].type == 0x42) {
            target = 0;
        }
    }
    if (vars->fA0[2] == 0) {
        if (moby_array[vars->i8].type == 0x42) {
            target = 1;
        }
    }
    if (target != -1) {
        vars->fA0[target + 1] = 1;
        vidcomic_iris_start(controller, camera_position, 500);
    }
}
/* localdecomp:end func_L30_00359D78 */

/* localdecomp:start func_L30_00359E20 */
typedef struct VidcomicTargetStartVars {
    u8 pad[4];
    s32 i4;
    s32 i8;
    s32 iC;
    s32 i10;
    u8 pad2[0x90];
    s32 fA4[3];
} VidcomicTargetStartVars;
extern u8 player_bolts[];
extern void moby_set_triggered(void *, s32);

/* Level 36 start-up: clears the two event flags and, for each event already saved in the
   checkpoint flags, marks it done, triggers its moby and sets its target to state 0x42. */
void vidcomic_level36_init(u8 *controller) {
    VidcomicTargetStartVars *vars = *(VidcomicTargetStartVars **)(controller + 0x68);

    vars->fA4[0] = 0;
    vars->fA4[1] = 0;
    vars->fA4[2] = 0;
    if (player_bolts[0x77] & 2) {
        vars->fA4[0] = 3;
        moby_set_triggered(&moby_array[vars->iC], 1);
        moby_array[vars->i4].type = 0x42;
    }
    if (player_bolts[0x77] & 4) {
        vars->fA4[1] = 3;
        moby_set_triggered(&moby_array[vars->i10], 1);
        moby_array[vars->i8].type = 0x42;
    }
}
/* localdecomp:end func_L30_00359E20 */
