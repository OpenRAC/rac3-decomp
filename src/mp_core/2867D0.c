#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002867D0 */
typedef struct { s32 off; s32 x4; } E_394300;
typedef struct { u8 pad[0x18]; E_394300 e[1]; } H_394300;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300;
extern H_394300 *D_00240290;
extern G_394300 *D_00244420;
void func_0028BBE0(u8 *, u32);
void func_002867D0(s32 a, u32 b) {
    H_394300 *h;
    b = (b + 15) & 0xFFFFFFF0;
    if (b) {
        h = D_00240290;
        func_0028BBE0((u8 *)(h->e[a + 1].off + (s32)h), b);
    }
    D_00244420->arr[a] = 0;
}
/* localdecomp:end func_002867D0 */
