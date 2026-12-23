#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0039AAC0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039AAC0 */
extern void func_0038CF58(void *, s32, s32);
extern u8 D_0016C690[];
/* Clears the gadget buffer area and marks its three resident-gadget slots empty (-1). */
void func_0039AAC0(void) {
    s32 *slot_id;
    s32 i;
    func_0038CF58(D_0016C690, 0, 0x35840);
    *(s16 *)(D_0016C690 + 0x14) = -1;
    slot_id = (s32 *)(D_0016C690 + 0x3C);
    for (i = 2; i >= 0; i--) {
        *slot_id-- = -1;
    }
}
/* localdecomp:end func_0039AAC0 */

/* localdecomp:start func_0039AB28 */
extern s32 D_001D600C;
typedef struct { u8 pad[0x34]; s32 arr[8]; } T_00395958;
extern T_00395958 D_0016C690_0039AB28;
typedef struct { s32 f0; s32 f4; } S_00395958;

/* Disc read callback for a gadget: when the read succeeded, records the gadget as resident in
   its slot. Marks the request free either way. */
void func_0039AB28(S_00395958 *request, s32 success) {
    if (success != 0) {
        if (request->f4 >= 0) {
            D_0016C690_0039AB28.arr[request->f4] = request->f0;
            if (request->f4 == D_001D600C) {
                D_001D600C = request->f4 ^ 1;
            }
        }
    }
    request->f0 = -1;
}
/* localdecomp:end func_0039AB28 */
