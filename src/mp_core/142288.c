#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00142288 */
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_134C08;

typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134C08;

extern void func_001423E8_00142288();
extern void func_00142280();
extern s32 func_0013FFF0_00142288();
extern u32 func_0013FF08();
extern void func_00141790();
extern void func_00141A40();
extern void func_00141AE0();
extern s32 func_001433D0(s32, s32 *);

s32 func_00142288(S_134C08 *p)
{
    Cb_134C08 cb;

    for (;;) {
        if (p->f878 != 0) {
            return -1;
        }
        func_001423E8_00142288(p);
        while (func_0013FFF0_00142288(p, 0x18) != 1 && p->f878 == 0) {
            func_00142280(p, 8);
        }
        switch (func_0013FF08(p, 0x20)) {
        case 0x1B3:
            func_00141790(p);
            break;
        case 0x1B7:
            return 0;
        case 0x1B8:
            func_00141A40(p);
            break;
        case 0x100:
            func_00141AE0(p);
            cb.type = 5;
            cb.f8 = -1;
            cb.f10 = -1;
            func_001433D0(p->f868, (s32 *)&cb);
            p->f838 = cb.f8;
            p->f840 = cb.f10;
            return p->f160;
        }
    }
}
/* localdecomp:end func_00142288 */
