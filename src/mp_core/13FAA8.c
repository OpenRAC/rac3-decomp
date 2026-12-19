#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0013FAA8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013FAA8 */
/* libmpeg: macroblock_address_increment through IPU VDEC; 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           /* 0x12C */
    u8 pad130[0x828 - 0x130];
    s32 x828;           /* 0x828 */
    s32 x82C;           /* 0x82C */
    u8 pad830[0x848 - 0x830];
    s32 x848;           /* 0x848 */
    s32 x84C;           /* 0x84C */
    u8 pad850[0x858 - 0x850];
    s32 x858;           /* 0x858 */
} S_132428;

extern void func_00140118_0013FAA8(S_132428 *);
extern long func_0013FD88_0013FAA8(S_132428 *);
extern s32 func_0013FFF0_0013FAA8(S_132428 *, s32);
extern void func_00140150_0013FAA8(S_132428 *, s32);
extern void func_001477D0_0013FAA8(S_132428 *, char *, s32);
extern char D_001B6590[];

s32 func_0013FAA8(S_132428 *p) {
    s32 total = 0;
    s32 again;

    do {
        long r;
        u32 code;
        s32 c;
        func_00140118_0013FAA8(p);
        {
            u32 cmd = 0x30000000;
            *(volatile u32 *)0x10002000 = cmd;
            p->x82C = cmd;
            p->x828 = 0;
        }
        r = func_0013FD88_0013FAA8(p);
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            p->x848 = top;
            if (top < 0) {
                p->x84C = (0x20 - (bp & 0x1F)) & 0x1F;
            } else {
                p->x84C = 0x20;
            }
        }
        p->x12C = (s32)r == 0;
        code = (s16)r;
        switch (code) {
        case 0x22:
            again = 1;
            break;
        case 0x23:
            again = 1;
            total += 0x21;
            break;
        case 0:
            c = func_0013FFF0_0013FAA8(p, 0xB);
            if (p->x858 != 0 && c == 0xF) {
                func_00140150_0013FAA8(p, 0xB);
                again = 1;
                break;
            }
            func_001477D0_0013FAA8(p, D_001B6590, code);
            p->x12C = 1;
            return 1;
        default:
            total += code;
            again = 0;
            break;
        }
    } while (again);
    return total;
}
/* localdecomp:end func_0013FAA8 */
