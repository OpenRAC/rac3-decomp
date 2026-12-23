#include "common.h"

/* localdecomp:start func_L08_003A8090 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A8090;

extern u8 D_001A4C60[];
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Update of a sliding object: in state 0 waits to be opened (by its group's signal, or by the
   hero coming within 7 units if it has no group), then for 30 frames moves 0.07 a frame along
   its up axis and 0.07 against its x axis. */
void func_L08_003A8090(u8 *moby) {
    V4_003A8090 up_step;
    V4_003A8090 back_step;
    V4_003A8090 step_copy;

    if (moby[0x20] == 0) {
        if (moby[0x21] != 0xFF) {
            if (moby[0xBC] != 0) {
                func_L01_004450F0(moby, 1, -1);
                func_L01_00456230(moby, 1);
            } else if (func_L01_00456250(moby) != 0) {
                func_L01_004450F0(moby, 1, -1);
            }
        } else if (func_0038CF38(moby + 0x10, D_001A4C60) < 7.0f) {
            func_L01_004450F0(moby, 1, -1);
            func_L01_00456230(moby, 1);
        }
    }
    if (moby[0x20] == 1) {
        (*(u16 *)(moby + 0x96))++;
        func_0038CF68(&up_step, moby + 0xE0, 0.070000008f);
        func_0038CF68(&back_step, moby + 0xC0, -0.070000008f);
        __asm__ __volatile__(
            "lqc2 $vf1, %2\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf2, $vf2, $vf1\n"
            "lqc2 $vf1, %3\n"
            "sqc2 $vf1, %0\n"
            "sqc2 $vf2, %1\n"
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %0\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %1\n"
            : "=m"(step_copy), "+m"(*(V4_003A8090 *)(moby + 0x10))
            : "m"(up_step), "m"(back_step)
            : "memory");
        if (*(u16 *)(moby + 0x96) >= 31) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003A8090 */

/* localdecomp:start func_L08_003A81F0 */
#include "vu0.h"

extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00445BE0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 D_001A4C60[];

/* Like func_L08_003A8090, but opening it plays the class's sound 0, and opening by the signal at
   +0xBC also alerts its group; signal value 2 opens it with neither. */
void func_L08_003A81F0(u8 *moby) {
    vu0_v4 up_step;
    vu0_v4 back_step;
    vu0_v4 step_copy;

    if (moby[0x20] == 0) {
        if (moby[0x21] != 0xFF) {
            if (moby[0xBC] != 0) {
                if (moby[0xBC] != 2) {
                    func_003A52A0(0, 0, moby);
                    func_L01_00445BE0(moby[0x21], 2);
                }
                func_L01_004450F0(moby, 1, -1);
                func_L01_00456230(moby, 1);
            } else if (func_L01_00456250(moby) != 0) {
                func_L01_004450F0(moby, 1, -1);
            }
        } else if (func_0038CF38(moby + 0x10, D_001A4C60) < 7.0f) {
            func_003A52A0(0, 0, moby);
            func_L01_004450F0(moby, 1, -1);
            func_L01_00456230(moby, 1);
        }
    }
    if (moby[0x20] == 1) {
        (*(u16 *)(moby + 0x96))++;
        func_0038CF68(&up_step, moby + 0xE0, 0.0700000077f);
        func_0038CF68(&back_step, moby + 0xC0, -0.0700000077f);
        __asm__ __volatile__(
            "lqc2 $vf1, %2\n"
            "lqc2 $vf2, %0\n"
            "vadd.xyz $vf2, $vf2, $vf1\n"
            "lqc2 $vf1, %3\n"
            "sqc2 $vf1, %1\n"
            "sqc2 $vf2, %0\n"
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(*(vu0_v4 *)(moby + 0x10)), "+m"(step_copy)
            : "m"(up_step), "m"(back_step));
        if (*(u16 *)(moby + 0x96) >= 0x1F) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003A81F0 */
