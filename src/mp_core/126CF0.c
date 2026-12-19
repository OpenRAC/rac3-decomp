#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 arg;
} Req_126EA0;

typedef struct {
    u32 count;
    u32 pad4;
    Req_126EA0 req[0x200];
} Queue_126EA0;

extern s32 D_001C2F00;
extern char D_001B4010[];
extern s32 func_001262A0();
extern void func_00126110();
extern void func_00126190();
extern void func_001261D0();
extern void func_00128C70(const char *, ...);

ASM_FUNC("asm/mp_core/handwritten", func_00126CF0);
ASM_FUNC("asm/mp_core/handwritten", func_00126D00);
ASM_FUNC("asm/mp_core/handwritten", func_00126D68);
ASM_FUNC("asm/mp_core/handwritten", func_00126DD0);
ASM_FUNC("asm/mp_core/handwritten", func_00126E38);
/* localdecomp:start func_00126EA0 */
void func_00126EA0(Queue_126EA0 *q) {
    u32 i;

    for (;;) {
        func_001262A0(D_001C2F00);
        i = q->count & 0x1FF;
        q->count = i + 1;
        switch (q->req[i].type) {
        case 0:
            func_00126190(q->req[i].arg);
            break;
        case 1:
            func_00126110(q->req[i].arg);
            break;
        case 2:
            func_001261D0(q->req[i].arg);
            break;
        default:
            func_00128C70(D_001B4010);
            break;
        }
    }
}
/* localdecomp:end func_00126EA0 */
