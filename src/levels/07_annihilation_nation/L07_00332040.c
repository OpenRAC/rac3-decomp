#include "common.h"

/* localdecomp:start func_L07_00332040 */
extern u8 *D_L07_001DF41C_00332040;
extern void func_L02_003A0200(u8 *);

/* Initializes the arena's eight item machines. */
void func_L07_00332040(u8 *controller) {
    s32 *machine = (s32 *)(*(u8 **)(controller + 0x68) + 0x50);
    s32 i;

    for (i = 7; i >= 0; i--) {
        func_L02_003A0200(D_L07_001DF41C_00332040 + ((*machine) << 8));
        machine++;
    }
}
/* localdecomp:end func_L07_00332040 */
