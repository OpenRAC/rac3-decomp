#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00147C18(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00147C18 */
typedef int u128_147C18 __attribute__((mode(TI)));
extern volatile u128_147C18 D_001A1AB0[];
extern u128_147C18 D_001A1B00[];
void func_00147BA0(int x);

#define IPU_CMD_147C18 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_147C18 (*(volatile s32 *)0x10002010)
#define IPU_IN_147C18 (*(volatile u128_147C18 *)0x10007010)

void func_00147C18(void)
{
    func_00147BA0(1);
    IPU_CTRL_147C18 = 0x40000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_IN_147C18 = D_001A1AB0[0];
    IPU_IN_147C18 = D_001A1AB0[1];
    IPU_IN_147C18 = D_001A1AB0[2];
    IPU_IN_147C18 = D_001A1AB0[3];
    IPU_IN_147C18 = D_001A1AB0[4];
    IPU_IN_147C18 = D_001A1AB0[4];
    IPU_IN_147C18 = D_001A1AB0[4];
    IPU_IN_147C18 = D_001A1AB0[4];
    IPU_CMD_147C18 = 0x50000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0x58000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_IN_147C18 = D_001A1B00[0];
    IPU_IN_147C18 = D_001A1B00[1];
    IPU_CMD_147C18 = 0x60000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0x90000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CTRL_147C18 = 0x40000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0;
    while (IPU_CTRL_147C18 < 0) {
    }
}
/* localdecomp:end func_00147C18 */
