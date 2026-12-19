#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0028C4D8(s32, s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028C480(void);
extern void func_0028C520(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028C480 */
extern s32 func_0028C468_0028C480();
extern void func_00193888(s32, s32, void *, unsigned long, s32);
typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p1[0x10]; s32 f79B8; } S_C170a;
typedef struct { u8 p0[0x90]; u32 f90; } S_C170b;
extern S_C170a D_001F0A00[];
extern S_C170b D_001FE020_0028C480[];
void func_0028C480(void) {
    D_001FE020_0028C480[0].f90 = 0xFFFFFFFF;
    func_00193888(D_001F0A00[0].f79B8 + D_001F0A00[0].f79A4, 0, &func_0028C468_0028C480, (unsigned long) ((long) &D_001FE020_0028C480[0].f90 << 0x20) >> 0x20, D_001F0A00[0].f79A4);
}
/* localdecomp:end func_0028C480 */

/* localdecomp:start func_0028C4D8 */
typedef struct { u8 pad[0x90]; u32 a[1]; } S_39C1C8;
extern S_39C1C8 D_001FE020_0028C4D8[];
extern void func_0028C468();
extern void func_00193A00(s32, void *, unsigned long);
void func_0028C4D8(s32 a, s32 idx) {
    S_39C1C8 *s = D_001FE020_0028C4D8;
    u32 *q = s->a;
    u32 *p = q + idx;
    *p = 0xFFFFFFFF;
    func_00193A00(a, func_0028C468, (u32)p);
}
/* localdecomp:end func_0028C4D8 */

/* localdecomp:start func_0028C520 */
extern void func_00193888(s32, s32, void *, unsigned long, s32);
typedef struct { u8 pad[0x90]; u32 a[1]; u32 b[1]; } S_3A14F8;
typedef struct { s32 v; s32 w; } E_3A14F8;
typedef struct { u8 pad0[0x79A4]; s32 f79A4; u8 pad1[0x79E8 - 0x79A8]; E_3A14F8 e[1]; } G_3A14F8;
extern S_3A14F8 D_001FE020_0028C520[];
extern G_3A14F8 D_001F0A00_0028C520[];
extern void func_0028C468();
void func_0028C520(s32 idx) {
    G_3A14F8 *g = D_001F0A00_0028C520;
    s32 v = g->e[idx].v;
    S_3A14F8 *s;
    u32 *q;
    if (v) {
        s = D_001FE020_0028C520;
        q = s->b;
        s->a[idx + 1] = 0xFFFFFFFF;
        ((void (*)(s32, s32, void *, unsigned long))func_00193888)(v + g->f79A4, 0, func_0028C468, (u32)(q + idx));
    } else {
        D_001FE020_0028C520->a[idx + 1] = 0;
    }
}
/* localdecomp:end func_0028C520 */
