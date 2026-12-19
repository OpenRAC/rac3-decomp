#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00142960 */
#include "cpu.h"
extern s32 func_0012CD60(void);
extern void func_0012CDB0_00142960(void);
typedef struct {
    u8 pad0[0x1C0];
    s32 f1C0;
    u8 pad1C4[0x828 - 0x1C4];
    s32 f828;
} Ctx_1352E0;

void func_00142960(Ctx_1352E0 *p)
{
    extern void func_00147B38();
    s32 di;

    p->f828 = 1;
    p->f1C0 = 0;
    di = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000B400 = 0;
    *(volatile u32 *)0x1000D400 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (di) {
        func_0012CDB0_00142960();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000D420 = 0;
    *(volatile u32 *)0x10002010 = 0x40000000;
    func_00147B38(0, 0);
}
/* localdecomp:end func_00142960 */
