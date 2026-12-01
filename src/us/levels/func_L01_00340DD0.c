/* NTSC-U counterpart of func_L01_003415F8 (src/levels/shared/L01_00340670.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00340DD0 */
__asm__(".extern D_L01_001DD2D8_00340DD0, 4");
extern s32 D_L01_001DD2D8_00340DD0;
__asm__(".extern D_L01_001DD2A0, 4");
extern f32 D_L01_001DD2A0;
__asm__(".extern D_L01_001E1A54, 4");
extern f32 D_L01_001E1A54;
extern u8 D_L01_001FE6AC[];
extern s32 D_L01_001FD200[];
extern vu0_q D_001A4C60;
extern s32 D_L01_001E19C0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E19D0[] __attribute__((section(".sdata")));
extern s16 D_L01_001E1A10_00340DD0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_00279000[][20];
extern vu0_v4 D_L01_001E1980[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 alpha;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
} Moby_003415F8;
u8 *func_L01_00340DD0(s32 kind) {
    extern s32 func_L01_0050D8F8(s32, s32);
    extern void func_0039FBD8(void *, s32, s32, void *, s32);
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_00388BD0(void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_00388758(void *, void *, void *);
    extern void func_L01_004C5830(s32);
    extern f32 func_L01_004C5828_00340DD0(void);
    extern void func_0039FE80(s32, s32, void *);
    u8 *obj, *p;
    s32 i;
    s32 j, k, n, t;
    void *y, *z;
    vu0_v4 *vectors, *sum;
    s16 *small;
    s32 *counts;
    s32 class_id;
    if (D_L01_001DD2D8_00340DD0) {
        func_0039FBD8(*(u8 **)((u8 *)D_L01_001FD200[D_L01_001FE6AC[0]] + 0x28) + 0x80, 0, 0, &D_001A4C60, 0x400);
        return 0;
    } else if (!func_L01_0050D8F8(0x16, 1)) {
        func_0039FBD8(*(u8 **)((u8 *)D_L01_001FD200[D_L01_001FE6AC[0]] + 0x28), 0, 0, &D_001A4C60, 0x400);
        return 0;
    }
    class_id = (kind >= 4) ? 0x1192 : 0xA5C;
    obj = func_003BCFB0(class_id, 0x80);
    if (obj) {
        vu0_v4 *dst = &D_L01_001E1980[1];

        p = ((Moby_003415F8 *)obj)->vars;
        D_L01_001DD2D8_00340DD0 = (s32)obj;
        ((Moby_003415F8 *)obj)->flags |= 0x41;
        ((Moby_003415F8 *)obj)->alpha = 0xFF;
        ((Moby_003415F8 *)obj)->state = 1;
        func_00388BD0(obj + 0xC0, obj + 0xF0);
        z = obj + 0xE0;
        y = obj + 0xD0;
        for (i = 3; i >= 0; i--) D_L01_001E19C0[i] = 0;
        vectors = &D_L01_00279000[0][0];
        sum = vectors + 60;
        small = (s16 *)(p + 0x18);
        func_00388830(vectors, obj + 0xC0, D_L01_001DD2A0);
        counts = (s32 *)(p + 0x20);
        *(vu0_q *)&D_L01_001E1980[0] = *(vu0_q *)(obj + 0xE0);
        func_00388830(vectors + 20, y, D_L01_001DD2A0);
        *(vu0_q *)dst = *(vu0_q *)(obj + 0xC0);
        func_00388830(vectors + 40, z, D_L01_001DD2A0);
        *(vu0_q *)&D_L01_001E1980[2] = *(vu0_q *)(obj + 0xD0);
        vec_add_ba(sum, obj + 0xC0, obj + 0xE0);
        func_00388830(sum, sum, D_L01_001DD2A0);
        func_00388758(&D_L01_001E1980[3], sum, y);
        for (j=7; j>=0; j--) D_L01_001E19D0[j] = 0;
        for (k=4; k>=0; k--) D_L01_001E1A10_00340DD0[k] = 0;
        D_L01_001E1A54 = 1.0f;
        func_L01_004C5830(kind);
        *(f32 *)p = func_L01_004C5828_00340DD0();
        *(vu0_q *)(obj + 0x10) = D_001A4C60;
        *(s32 *)(p + 0xC) = -1;
        *(s32 *)(p + 0x10) = 0;
        *(s32 *)(p + 0x14) = 0x1E;
        for (n=3; n>=0; n--) small[n] = 0;
        for (t=3; t>=0; t--) counts[t] = 0;
        func_0039FE80(1, 0, obj);
    }
    return obj;
}
/* localdecomp:end func_L01_00340DD0 */
