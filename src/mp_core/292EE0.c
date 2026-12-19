#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292EE0 */
extern s32 func_00292DC8(s32, s32);
void func_00293110_00292EE0(s32);                         /* extern */
extern s32 D_0024112C;
extern void *D_00244560_00292EE0;
extern s32 D_002445C0;

void func_00292EE0(void) {
    s32 temp_s1;
    s32 temp_s1_2;
    s32 var_s0;

    var_s0 = 0;
    temp_s1 = D_0024112C - D_002445C0;
    temp_s1_2 = (temp_s1 >= 3) ? 2 : temp_s1;
    if ((*(s16 *)((u8 *)(D_00244560_00292EE0) + 6)) > 0) {
        do {
            func_00292DC8(var_s0, temp_s1_2);
            func_00293110_00292EE0(var_s0);
            var_s0 += 1;
        } while (var_s0 < (*(s16 *)((u8 *)(D_00244560_00292EE0) + 6)));
    }
    D_002445C0 = D_0024112C;
}
/* localdecomp:end func_00292EE0 */
