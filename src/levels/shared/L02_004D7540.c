#include "common.h"

/* localdecomp:start func_L02_004D7540 */
extern u8 D_001A71C4[];
extern s32 func_L02_004D36C0(s32, s32);
/* Puts the hero back into his resting state: state 0 for body kind 0, state 81 for body kind 3,
   and nothing for other bodies. A non-zero argument passes 2 instead of 1 as the second argument
   of the state change. */
void func_L02_004D7540(s32 force) {
    s32 change_flag = 1;
    if (force != 0) {
        change_flag = 2;
    }
    switch (D_001A71C4[0]) {
    case 0:
        func_L02_004D36C0(0, change_flag);
        break;
    case 3:
        func_L02_004D36C0(81, change_flag);
        break;
    }
}
/* localdecomp:end func_L02_004D7540 */
