#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00137F48);

/* localdecomp:start func_00137F50 */
typedef struct {
    s32 count0;
    s32 count1;
    u8 *dst0;
    u8 *dst1;
    u8 data0[64];
    u8 data1[64];
} Reply_00137F50;
extern s32 D_0019FC60;
extern void func_00137EA8(s32 *);

void func_00137F50(Reply_00137F50 *reply) {
    Reply_00137F50 *u = (Reply_00137F50 *)((u32)reply | 0x20000000);
    u8 *dst;
    u8 *udst;
    s32 i;

    if (u->count0 > 0) {
        udst = (u8 *)((u32)u->dst0 | 0x20000000);
        dst = u->dst0;
        for (i = 0; i < u->count0; i++) {
            u8 c = u->data0[i];
            udst[i] = c;
            dst[i] = c;
        }
    }
    if (u->count1 > 0) {
        udst = (u8 *)((u32)u->dst1 | 0x20000000);
        dst = u->dst1;
        for (i = 0; i < u->count1; i++) {
            u8 c = u->data1[i];
            udst[i] = c;
            dst[i] = c;
        }
    }
    func_00137EA8(&D_0019FC60);
}
/* localdecomp:end func_00137F50 */
