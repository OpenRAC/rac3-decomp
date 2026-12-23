/* NTSC-U counterpart of func_L01_00318E68 (src/levels/shared/L01_00314158.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 func_L01_00442068(f32);
extern void func_L01_00318A10(u8 *);
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_00318A10 */
extern unsigned long D_L01_001E17F0;
typedef struct { u8 pad[0x150]; s16 height, width; } Screen_00318E68;
extern Screen_00318E68 D_001CFEC0;
extern unsigned long func_00384EC0(s32);
extern f32 func_L01_00442068(f32);
extern f32 func_L01_00442070(f32);
extern void func_003867F8(s32, s32, s32, s32, unsigned long);
extern void func_L01_003192C0(void *);
extern void func_L01_00318928(u8 *);

void func_L01_00318A10(u8 *object) {
    u8 *state = *(u8 **)(object + 0x68);
    if (*(s32 *)(state + 0x18) == 0) {
        D_L01_001E17F0 = func_00384EC0(-1);
        if (object[0x20] == 2) {
            f32 fade = func_L01_00442068(1.0f - (f32)*(s32 *)(state + 4) / 60.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_003867F8(0, D_001CFEC0.width, 0, D_001CFEC0.height, color);
            func_L01_003192C0(object);
        } else if (*(s32 *)(state + 4) >= 106) {
            f32 fade = func_L01_00442070((f32)(*(s32 *)(state + 4) - 105) / 15.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_003867F8(0, D_001CFEC0.width, 0, D_001CFEC0.height, color);
        }
    }
    func_L01_00318928(object);
}
/* localdecomp:end func_L01_00318A10 */
