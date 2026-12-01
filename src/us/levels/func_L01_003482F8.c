/* NTSC-U counterpart of func_L01_00348C88 (src/levels/shared/L01_00348620.c). */
#include "common.h"
typedef struct {
    s32 unk0;
    s32 offset;
} Info;
#include "vu0.h"

/* localdecomp:start func_L01_003482F8 */
#include "vu0.h"
typedef struct { vu0_q a,b; vu0_v4 c; vu0_q d,e; s16 active,timer; f32 u,v; s32 tail; } Row_00348C88;
__asm__(".extern D_L01_001DD39C, 4");
__asm__(".extern D_L01_001DD3D4, 4");
__asm__(".extern D_L01_001DD3B0, 4");
extern f32 D_L01_001DD39C __attribute__((section(".sdata")));
extern f32 D_L01_001DD3D4 __attribute__((section(".sdata")));
extern f32 D_L01_001DD3B0 __attribute__((section(".sdata")));
s32 func_L01_003482F8(u8 *self) {
    extern char *func_L01_00454190(s32, s32);
    extern Info *func_L01_004541C0(s32, s32);
    extern s32 func_003883C8(void *);
    extern void func_00388830(void *, void *, f32);
    u8 *p = *(u8 **)(self + 0x68);
    Row_00348C88 *rows;
    vu0_v4 v;
    rows = (Row_00348C88 *)(func_L01_00454190(0xC04, *(s16 *)(p + 0x1A)) + func_L01_004541C0(0xC04, *(s16 *)(p + 0x1A))->unk0);
    if (!rows[*(s16 *)(p + 0x18)].active) return 0;
    if (func_003883C8(&rows[*(s16 *)(p + 0x18)].timer)) {
        rows[*(s16 *)(p + 0x18)].active = 0;
        return 0;
    }
    *(vu0_q *)((u8 *)&rows[*(s16 *)(p + 0x18)] + 0x20) = *(vu0_q *)(self + 0x10);
    rows[*(s16 *)(p + 0x18)].u += D_L01_001DD39C;
    if (rows[*(s16 *)(p + 0x18)].u >= 4.0f) rows[*(s16 *)(p + 0x18)].u -= 4.0f;
    rows[*(s16 *)(p + 0x18)].v += D_L01_001DD3D4;
    if (rows[*(s16 *)(p + 0x18)].v >= 4.0f) rows[*(s16 *)(p + 0x18)].v -= 4.0f;
    func_00388830(&v, p, D_L01_001DD3B0 * 0.0166666675f);
    vec_add_ba(&rows[*(s16 *)(p + 0x18)].a, &rows[*(s16 *)(p + 0x18)].a, &v);
    vec_add_ba(&rows[*(s16 *)(p + 0x18)].b, &rows[*(s16 *)(p + 0x18)].b, &v);
    return 1;
}
/* localdecomp:end func_L01_003482F8 */
