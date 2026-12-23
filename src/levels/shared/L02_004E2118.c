#include "common.h"

/* localdecomp:start func_L02_004E2118 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1B50];
    s32 x1B50;
    u8 pad1B54[0x25C4 - 0x1B54];
    s32 x25C4;
} H_004E2118;
extern H_004E2118 D_001A4BE0;
extern s32 func_L02_004D36C0(s32, s32);

/* Stores a goal position, a second vector and a flag in the hero's move-to block, and puts him
   into state 0x66 unless he is already in one of the states 0x66 to 0x69. */
void func_L02_004E2118(vu0_v4 *position, vu0_v4 *angles, s32 flag) {
    vu0_v4 angles_copy = *angles;
    vu0_v4 *goal = (vu0_v4 *)((u8 *)&D_001A4BE0 + 0x1B40);

    goal[0] = *position;
    goal[2] = angles_copy;
    D_001A4BE0.x1B50 = flag;
    if ((u32)(D_001A4BE0.x25C4 - 0x66) >= 4) {
        func_L02_004D36C0(0x66, 2);
    }
}
/* localdecomp:end func_L02_004E2118 */
