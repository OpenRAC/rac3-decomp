#include "common.h"

typedef struct Ent_00359D78 {
    u8 pad[0x20];
    u8 type;
    u8 pad2[0xDF];
} Ent_00359D78;
typedef struct Obj_00359D78 {
    u8 pad[4];
    s32 i4;
    s32 i8;
    u8 pad2[0x94];
    s32 fA0[3];
} Obj_00359D78;

/* localdecomp:start func_L30_00359D78 */
extern Ent_00359D78 *D_L30_001DF71C;
extern u8 D_L30_001E2240[];
extern void func_L30_00358180(u8 *m, u8 *p, s32 n);

/* Level 36 event: when either watched moby reaches state 0x42 for the first time, flags that
   event and starts a 500-frame iris transition. */
void func_L30_00359D78(u8 *controller) {
    Obj_00359D78 *vars = *(Obj_00359D78 **)(controller + 0x68);
    s32 target = -1;

    if (vars->fA0[1] == 0) {
        if (D_L30_001DF71C[vars->i4].type == 0x42) {
            target = 0;
        }
    }
    if (vars->fA0[2] == 0) {
        if (D_L30_001DF71C[vars->i8].type == 0x42) {
            target = 1;
        }
    }
    if (target != -1) {
        vars->fA0[target + 1] = 1;
        func_L30_00358180(controller, D_L30_001E2240, 500);
    }
}
/* localdecomp:end func_L30_00359D78 */

/* localdecomp:start func_L30_00359E20 */
typedef struct Obj_00359E20 {
    u8 pad[4];
    s32 i4;
    s32 i8;
    s32 iC;
    s32 i10;
    u8 pad2[0x90];
    s32 fA4[3];
} Obj_00359E20;
extern u8 D_00142660[];
extern void func_L01_00456230(void *, s32);

/* Level 36 start-up: clears the two event flags and, for each event already saved in the
   checkpoint flags, marks it done, triggers its moby and sets its target to state 0x42. */
void func_L30_00359E20(u8 *controller) {
    Obj_00359E20 *vars = *(Obj_00359E20 **)(controller + 0x68);

    vars->fA4[0] = 0;
    vars->fA4[1] = 0;
    vars->fA4[2] = 0;
    if (D_00142660[0x77] & 2) {
        vars->fA4[0] = 3;
        func_L01_00456230(&D_L30_001DF71C[vars->iC], 1);
        D_L30_001DF71C[vars->i4].type = 0x42;
    }
    if (D_00142660[0x77] & 4) {
        vars->fA4[1] = 3;
        func_L01_00456230(&D_L30_001DF71C[vars->i10], 1);
        D_L30_001DF71C[vars->i8].type = 0x42;
    }
}
/* localdecomp:end func_L30_00359E20 */
