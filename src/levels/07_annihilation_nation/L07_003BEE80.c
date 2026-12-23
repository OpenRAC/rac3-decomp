#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L07_003BEE80 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x25C0];
    void *moby; /* 0x25C0 */
} S_003BEE80_HERO;

extern S_003BEE80_HERO D_001A4BE0;
extern void *D_001ECC80[];
extern vu0_v4 D_001D9AE0 __attribute__((section(".sdata")));

extern void func_L07_003BF318(u8 *, u8 *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L07_003BF838(u8 *);
extern void func_L07_003BF3A8(u8 *, u8 *, f32, void *);
extern s32 func_0038CB00(void *);
extern void func_L07_003BF2D0(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_004AA760(s32, void *);
extern void func_L07_003BF368(void *);
extern void func_L07_003BF480(void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_00446780(void *, void *, s32, s32, f32, f32, f32, s32, s32);
extern s32 func_L07_003A2380(s32, s32, s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_00456230(void *, s32);

/* Update of the head of a homing shot chain: state 1 turns toward the target before launch;
   state 2 flies forward, homes, damages what it touches and is removed after a time or far from
   its owner. */
void func_L07_003BEE80(u8 *moby) {
    vu0_v4 step;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *owner;
    void **objects;
    s32 count;

    if (vars[0xE]) return;
    func_L07_003BF318(moby, *(u8 **)vars);
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 0.25132742f);
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby)) func_003A52A0(0, 4, moby);
        func_L07_003BF838(moby);
        func_L07_003BF3A8(moby, *(u8 **)(vars + 4), 0.0052359882f, 0);
        if (func_0038CB00(vars + 0xC)) {
            moby[0x20] = 2;
            *(s16 *)(vars + 0xC) = 250;
            if (*(u8 **)vars) func_L07_003BF2D0(*(u8 **)vars);
        }
        break;
    case 2:
        if (func_0038CB00(vars + 0xC) || func_0038CF38(moby + 0x10, *(u8 **)(moby + 0xB8) + 0x10) > 100.0f) {
            func_L01_004AA760(0, moby);
            func_L07_003BF368(moby);
        } else {
            func_L07_003BF480(moby);
            func_L07_003BF838(moby);
            *(f32 *)(vars + 8) += 0.120000005f;
            if (*(f32 *)(vars + 8) > 0.6f) *(f32 *)(vars + 8) = 0.6f;
            func_0038CE90(&step, &D_001D9AE0, moby + 0xD0);
            func_0038CF68(&step, &step, *(f32 *)(vars + 8));
            vec_add_ba(moby + 0x10, moby + 0x10, &step);
            func_L07_003BF3A8(moby, *(u8 **)(vars + 4), 0.020943953f, &step);
            count = func_L01_00446780(moby, moby + 0x10, 1, 0, 1.0f, (f32)vars[0xF], 1.0f, 1, 9);
            if (count > 0) {
                s32 remaining;
                objects = D_001ECC80;
                remaining = count;
                do {
                    if (*objects == D_001A4BE0.moby) {
                        func_003A52A0(1, 0, moby);
                        owner = *(u8 **)(moby + 0xB8);
                        if (owner && *(s16 *)(owner + 0xAA) == 0x1A18) {
                            u8 *child = *(u8 **)(owner + 0x68);
                            if (*(s16 *)(child + 0x66E) == 0) {
                                func_L07_003A2380(25, (s32)moby, 0, 100);
                                *(s16 *)(child + 0x66E) = func_00382468(125) + 250;
                            }
                            func_L01_00456230(*(u8 **)(moby + 0xB8), 1);
                        }
                    }
                    remaining--;
                    objects++;
                } while (remaining);
            }
        }
        break;
    }
}
/* localdecomp:end func_L07_003BEE80 */
