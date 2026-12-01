/* NTSC-U counterpart of func_L01_0039DB90 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 D_001A4EC0[];
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 D_001A4EC0[];
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0039C670;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0039C670 */
extern vu0_v4 D_L01_001E2A40_0039C670;
extern f32 D_001A4EC0[];
extern f32 D_L01_001DE1DC, D_L01_001DE1E0, D_L01_001DE1F4, D_L01_001DE1F8;
extern s32 D_L01_001DE1E4, D_L01_001DE1E8, D_L01_001DE1EC, D_L01_001DE1F0;
__asm__(".extern D_L01_001DE1DC, 4");
__asm__(".extern D_L01_001DE1E0, 4");
__asm__(".extern D_L01_001DE1F4, 4");
__asm__(".extern D_L01_001DE1F8, 4");
__asm__(".extern D_L01_001DE1E4, 4");
__asm__(".extern D_L01_001DE1E8, 4");
__asm__(".extern D_L01_001DE1EC, 4");
__asm__(".extern D_L01_001DE1F0, 4");
void func_L01_0039C670(u8 *obj) {
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E1D8(s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_00389158(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern void func_L01_00468DC0(void *, void *, s32, f32, s32, s32, s32, s32, s32);
    vu0_v4 delta, axis, direction;
    u8 *state;
    s32 color;
    vec_sub_ab(&delta, &D_L01_001E2A40_0039C670, obj + 0x10);
    state=*(u8 **)(obj+0x68);
    func_003886E8((f32 *)&axis, D_001A4EC0, func_0037E250(D_L01_001DE1DC * 0.0166666675f, D_L01_001DE1E0 * 0.0166666675f));
    func_00389158((vu0_v4 *)&direction, (vu0_v4 *)&axis, (vu0_v4 *)&delta, func_0037E2A8());
    if (state[0x47]) color = D_L01_001DE1F0;
    else color = D_L01_001DE1E8;
    func_L01_00468DC0(obj+0x10, &direction, color, D_L01_001DE1F4, D_L01_001DE1E4, func_0037E1D8(255)&255, 1, 64, 0);
    func_L01_00468DC0(obj+0x10, &direction, D_L01_001DE1EC, D_L01_001DE1F8, D_L01_001DE1E4, func_0037E1D8(255)&255, 1, 64, 0);
}
/* localdecomp:end func_L01_0039C670 */
