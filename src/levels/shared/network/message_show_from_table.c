#include "common.h"

/* localdecomp:start func_L01_0044FC48 */
typedef struct {
    s32 v[38];
} T_0044FC48;

extern T_0044FC48 D_L01_002BC250;
extern void func_L01_00451F60(s32, s32, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);

/* Shows message i from a table of 38 text numbers: with flag set, through message_show for the
   default time; otherwise, when the entry is not 0, in message slot 0 (owner 15) for 150 frames. */
void func_L01_0044FC48(s32 message_index, u8 use_default) {
    T_0044FC48 table = D_L01_002BC250;

    if (use_default) {
        func_L01_00451F60(table.v[message_index], -1, 0);
    } else if (table.v[message_index] != 0) {
        func_L01_00452560(0, 15, table.v[message_index], 150, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_0044FC48 */

LINKER_REMNANT("asm/levels", func_L01_0044FD80);
