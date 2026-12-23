/* NTSC-U counterpart of func_L01_00391F98 (src/levels/shared/L01_00391F98.c). */
#include "common.h"
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;

/* localdecomp:start func_L01_00390B50 */
extern G391938B D_001CFEC0;
extern void func_003867F8(s32, s32, s32, s32, s32);
extern f32 func_L01_00442070(f32);
extern void func_L01_00390A80(void *);
void func_L01_00390B50(u8 *a0) {
    s32 n = *(s32 *)(*(u8 **)(a0 + 0x68) + 4);

    if (n >= 0x6A) {
        f32 t = func_L01_00442070((f32)(n - 0x69) / 15.0f);
        s32 c = t * 128.0f;

        c = (c << 24) | 0xFFFFFF;
        ((void (*)(s32, s32, s32, s32, unsigned long))func_003867F8)(0, D_001CFEC0.unk152, 0, D_001CFEC0.unk150, c);
    }
    func_L01_00390A80(a0);
}
/* localdecomp:end func_L01_00390B50 */
