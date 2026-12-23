#include "common.h"
#include "vu0.h"

/* declared by functions of L14_0035C810.c, which this file was cut from */
extern s32 func_L14_0035CA60(u8 *, u8 *);
extern f32 D_L14_001DD6C0;

/* localdecomp:start func_L14_0035CA60 */
#include "vu0.h"
__asm__(".extern D_L14_001DD6BC, 4");
__asm__(".extern D_L14_001DD6B8, 4");
__asm__(".extern D_L14_001DD6C0, 4");
__asm__(".extern D_L14_001DD6C8, 4");
__asm__(".extern D_L14_001DD6C4, 4");
__asm__(".extern D_L14_001DD6CC_0035CA60, 4");
extern f32 D_L14_001DD6BC;
extern f32 D_L14_001DD6B8;
extern f32 D_L14_001DD6C0;
extern f32 D_L14_001DD6C8;
extern f32 D_L14_001DD6C4;
extern f32 D_L14_001DD6CC_0035CA60;
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_0038CE20(f32 *, void *, f32);
typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    f32 z;
    f32 x1C;
    u8 pad20[0xF0 - 0x20];
    f32 rot_x;
} O_0035CA60;

/* Eases the carrier's travel towards its target distance and places it that far along its
   forward axis from home, adding rise and tilt in proportion. Returns 1 once it has arrived. */
s32 func_L14_0035CA60(u8 *moby, u8 *pvars) {
    O_0035CA60 *carrier = (O_0035CA60 *)moby;
    f32 fraction;
    func_003C41A0((f32 *)(pvars + 0x14), pvars + 0xC, *(f32 *)(pvars + 0x10), D_L14_001DD6BC, D_L14_001DD6BC, D_L14_001DD6B8);
    func_0038CE20((f32 *)(moby + 0x10), moby + 0xD0, *(f32 *)(pvars + 0x14));
    vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x30);
    fraction = fabs_asm(*(f32 *)(pvars + 0x14)) / D_L14_001DD6C0;
    carrier->z += fraction * D_L14_001DD6C8;
    carrier->rot_x = fraction * D_L14_001DD6C4;
    if (fabs_asm(*(f32 *)(pvars + 0x10) - *(f32 *)(pvars + 0x14)) < D_L14_001DD6CC_0035CA60) {
        *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x10);
        func_0038CE20((f32 *)(moby + 0x10), moby + 0xD0, *(f32 *)(pvars + 0x14));
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x30);
        fraction = fabs_asm(*(f32 *)(pvars + 0x14)) / D_L14_001DD6C0;
        carrier->z += fraction * D_L14_001DD6C8;
        carrier->rot_x = fraction * D_L14_001DD6C4;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_0035CA60 */
