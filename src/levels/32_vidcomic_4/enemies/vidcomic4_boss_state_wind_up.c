#include "common.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void func_L01_004450F0(s32, s32, s32);
s32 func_L01_004561B8(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern u8 *D_L32_001DFE1C;

/* declared by functions of L32_003A44A8.c, which this file was cut from */
extern u8 D_L32_001DEB30[2];
void func_L32_003A52A8(void *, s32);

/* localdecomp:start func_L32_003A5B20 */
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern s32 func_L01_004561B8(void *);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);

/* Wind-up states: moves the boss with collision and changes to the given state when the
   animation ends. Entering zeroes its x velocity. */
void func_L32_003A5B20(u8 *moby, s32 next_state) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x90) = 0;
    }
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4, D_L32_001DEA88, 0.0f, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    if (moby[0x60] & 2) {
        func_L32_003A52A8(moby, next_state);
    }
}
/* localdecomp:end func_L32_003A5B20 */

/* localdecomp:start func_L32_003A5BC0 */
extern s32 D_L32_001DEA58;
extern s32 D_L32_001DE9BC;
extern u8 D_L32_001DEB30[2];
__asm__(".extern D_L32_001DEB30, 2");
extern f32 D_L32_001DEAB0;
__asm__(".extern D_L32_001DEA58, 4");
__asm__(".extern D_L32_001DE9BC, 4");
__asm__(".extern D_L32_001DEAB0, 4");
extern s32 func_L01_004561B8(void *);
extern u8 *func_L32_003C4F70(vu0_q *);
extern s32 func_0038CAD0(void *);
extern void func_L32_003A5850(void *arg0);

/* Boss state 1, the start of a new health phase: on entry it marks the phase as used and spawns
   a class 0x1E9B moby above the middle of the arena. When the timer ends it chooses the next
   attack. */
void func_L32_003A5BC0(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    vu0_v4 position;
    s32 delay;

    if (func_L01_004561B8(moby) != 0) {
        delay = D_L32_001DEA58;
        *(s32 *)(pvars + 0x128) = D_L32_001DE9BC;
        *(s32 *)(pvars + 0xA8) = delay;
        D_L32_001DEB30[*(s32 *)(pvars + 0xF8) != 1] = 1;
        position = *(vu0_v4 *)((u8 *)moby + 0x10);
        position.x = (*(f32 *)((u8 *)moby + 0x10) + *(f32 *)(pvars + 0x17C)) * 0.5f;
        position.z = *(f32 *)(pvars + 0x174) + D_L32_001DEAB0;
        *(u8 **)(pvars + 0x168) = func_L32_003C4F70((vu0_q *)&position);
    }
    if (func_0038CAD0(pvars + 0xA8) != 0) {
        func_L32_003A5850(moby);
    }
}
/* localdecomp:end func_L32_003A5BC0 */

/* localdecomp:start func_L32_003A5C78 */
extern f32 D_001DE9D4_sda, D_001DEA88_sda, D_001DEA50_sda;
__asm__(".extern D_001DE9D4_sda, 4");
__asm__(".extern D_001DEA88_sda, 4");
__asm__(".extern D_001DEA50_sda, 4");
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A5850(void *arg0);

/* Boss state 2: stands and moves with collision until the animation ends, then chooses the next
   attack. */
void func_L32_003A5C78(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_001DE9D4_sda, D_001DE9D4_sda, D_001DEA88_sda, 0.0f, 0.0f, D_001DEA50_sda, 1, 1, 1, 0);
    if (moby[0x60] & 2) {
        func_L32_003A5850(moby);
    }
}
/* localdecomp:end func_L32_003A5C78 */

/* localdecomp:start func_L32_003A5CF8 */
extern f32 D_L32_001DE8E8;
extern f32 D_L32_001DE918;
extern f32 D_L32_001DE91C;
extern f32 D_L32_001DE920;
extern f32 D_L32_001DE928;
extern f32 D_L32_001DE92C;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA40;
extern f32 D_L32_001DEA88;

extern f32 func_L32_00348900(u8 *);
extern void func_L32_00349630(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 3, defeat: on entry it is thrown back in the direction it was hit, jumps in step
   with the animation, and once landed or finished freezes the animation and goes to state 0x42. */
void func_L32_003A5CF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    f32 speed;

    frame = func_L32_00348900(moby);
    if (func_L01_004561B8(moby) != 0) {
        speed = D_L32_001DE928;
        if (*(f32 *)(moby + 0xF8) == D_L32_001DE8E8) {
            speed = -speed;
        }
        *(f32 *)(pvars + 0x98) = D_L32_001DE92C;
        *(f32 *)(pvars + 0x90) = speed;
    }
    func_L32_00349630(moby, moby + 0x10, D_L32_001DE9D4, *(f32 *)(pvars + 0x98), *(f32 *)(pvars + 0x148),
                      D_L32_001DE920, D_L32_001DE91C, 0.0f, -1.0f);
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4,
                                            D_L32_001DEA88,
                                            (moby[0x42] != moby[0x43] || frame < D_L32_001DE91C) ? D_L32_001DE928 : 0.0f, 0.0f, D_L32_001DEA40, 1, 1, 1, 0);
    if ((moby[0x60] & 2) || D_L32_001DE918 <= frame) {
        *(f32 *)(moby + 0x48) = 0.0f;
        func_L32_003A52A8(moby, 0x42);
    }
}
/* localdecomp:end func_L32_003A5CF8 */
