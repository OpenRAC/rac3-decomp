#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0029BF88();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029BF88 */
typedef struct { u8 pad[0x48]; void *a[1]; } S_3C0D70;
void func_0029BF88(void *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *arg_sp8) {
    u8 temp_3_2;
    void *temp_3;
    S_3C0D70 *s;

    s = *(S_3C0D70 **)((u8 *)arg0 + 0x24);
    temp_3 = (*(void **)((u8 *)s->a[arg1] + 0x14));
    if (temp_3 != 0) {
        *arg2 = (*(f32 *)((u8 *)temp_3 + 8)) * 0.020000001f;
        *arg3 = (*(f32 *)((u8 *)temp_3 + 0xC)) * 0.020000001f;
        *arg4 = (*(f32 *)((u8 *)temp_3 + 0x10)) * 0.00040000001f;
        *arg5 = (*(f32 *)((u8 *)temp_3 + 0x14)) * 0.00040000001f;
        *arg_sp0 = (*(f32 *)((u8 *)temp_3 + 4)) * 0.00040000001f;
        *arg6 = (*(f32 *)((u8 *)temp_3 + 0x18));
        *arg7 = (*(f32 *)((u8 *)temp_3 + 0x1C));
        temp_3_2 = (*(u8 *)((u8 *)temp_3 + 1));
        if (temp_3_2 != 0) {
            *arg_sp8 = temp_3_2;
        }
    }
}
/* localdecomp:end func_0029BF88 */
