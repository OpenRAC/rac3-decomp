/* NTSC-U counterpart of func_L14_0035DBA8 (src/levels/14_koros/L14_0035DBA8.c). */
#include "common.h"

/* localdecomp:start func_L14_0035CB20 */
#include "vu0.h"
typedef struct {
    f32 v[5];
} S_35DBA8_f;
typedef struct {
    u8 b[4];
} S_35DBA8_b;
typedef struct {
    u8 pad[0x44];
    s32 time;
    s32 choice;
} Choice_35DBA8;
extern S_35DBA8_f D_L14_001DD760;
extern S_35DBA8_b D_L14_001DD778[];
extern S_35DBA8_b D_L14_001DD780[];
extern S_35DBA8_b D_L14_001DD788[];
extern S_35DBA8_b D_L14_001DD790[];
__asm__(".extern D_L14_001DD724, 4");
extern s32 D_L14_001DD724;
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern f32 func_00388990(f32);
extern void func_L14_0035C9C0_0035CB20(void *, s32);
extern void func_L01_00441FB8(void *, s32, s32);
void func_L14_0035CB20(void *arg0, void *target) {
    u8 *a0 = arg0;
    S_35DBA8_f thr = D_L14_001DD760;
    S_35DBA8_b l0 = D_L14_001DD778[0];
    S_35DBA8_b l1 = D_L14_001DD780[0];
    S_35DBA8_b l2 = D_L14_001DD788[0];
    S_35DBA8_b l3 = D_L14_001DD790[0];
    u8 *table[4] = { l0.b, l1.b, l2.b, l3.b };
    vu0_v4 v;
    u8 *s;
    u8 *sel;
    f32 f;
    s32 i;
    s32 j;
    s32 d;
    s32 b;
    u16 mask;
    s = *(u8 **)(a0 + 0x68);
    vec_sub_ba(&v, target, a0 + 0x10);
    v.z = 0.0f;
    func_00388830(&v, &v, 1.0f);
    f = fabs_asm(func_00388990(func_00388730(&v, a0 + 0xD0)) - 1.5707964f);
    if (0.0f < func_00388730(&v, a0 + 0xC0)) {
        f = 6.2831855f - f;
    }
    d = 4 - (s32)(*(f32 *)s / (f32)*(s16 *)(s + 4) * 4.0f);
    f += 0.7853982f;
    sel = l1.b;
    i = 0;
    do {
        mask = *(u16 *)(a0 + 0x7C);
loop:
        if (i < 4) {
            j = i++;
            if (!(thr.v[j] < f)) goto loop;
            if (!(f <= thr.v[i])) goto loop;
            sel = table[j];
        }
    } while (0);
    for (j = 0; j < 4; j++) {
        b = sel[j];
        if ((mask >> b) & 1) {
            if (d + *(s16 *)(s + 0x36) >= 5) {
                func_L14_0035C9C0_0035CB20(a0, b);
                func_L01_00441FB8(a0, 2, -1);
                ((Choice_35DBA8 *)s)->choice = b;
                ((Choice_35DBA8 *)s)->time = (D_L14_001DD724);
                return;
            }
        }
    }
}
/* localdecomp:end func_L14_0035CB20 */
