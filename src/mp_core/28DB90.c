#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028DC20(s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028DB90 */
#include "vu0.h"
s32 func_001264E0(s32);                       /* extern */
s32 func_00194B40();                                  /* extern */
typedef struct { s32 x0; s16 h4; u8 b6; u8 b7; u8 pad[0x10]; void *f18; s32 f1C; } S_39D770;
extern S_39D770 D_00225660_0028DB90[];

void func_0028DB90(s32 arg0) {
    s32 (*temp_v1)(s32, s32);
    s32 temp_a0;
    s32 temp_a1;

    if (arg0 == 1) {
        if (D_00225660_0028DB90->h4 == 0) {
            D_00225660_0028DB90->f18 = 0;
            D_00225660_0028DB90->f1C = 0;
            return;
        }
        if (func_00194B40() != 0) {
            D_00225660_0028DB90->h4 = 2;
            return;
        }
        func_001264E0(0);
        temp_v1 = (s32 (*)(s32, s32))D_00225660_0028DB90->f18;
        D_00225660_0028DB90->h4 = 0;
        temp_a1 = D_00225660_0028DB90->b6 == 0;
        D_00225660_0028DB90->b6 = 0U;
        if (temp_v1 != 0) {
            temp_a0 = D_00225660_0028DB90->f1C;
            D_00225660_0028DB90->f18 = 0;
            D_00225660_0028DB90->f1C = 0;
            temp_v1(temp_a0, temp_a1);
        }
    }
}
/* localdecomp:end func_0028DB90 */

/* localdecomp:start func_0028DC20 */
void func_0028DC20(s32 a, long l) {
    s16 *p = (s16 *)(u32)l;
    if (p != 0 && a != 0 && p[5] == 2) {
        p[5] = 3;
    }
}
/* localdecomp:end func_0028DC20 */
