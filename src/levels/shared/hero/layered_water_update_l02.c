#include "common.h"

typedef struct Obj_003A2C98 {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0xC];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad34[0x20];
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    f32 f60[1];
} Obj_003A2C98;

/* localdecomp:start func_L02_003A28A8 */
/* log: first wording, after L04_00356318's func_L04_00356318 */
#include "vu0.h"
typedef int u128_003A28A8 __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
extern u8 *D_L02_001E8058 __attribute__((section(".data")));
extern s32 func_L01_0044C108(void *);
extern void func_L02_003A29D0(u8 *, void *);
extern void func_L02_003A2C98(s32, Obj_003A2C98 *);
extern s32 func_L02_003A3878(u8 *);
extern void func_L02_003A2EC8(void);
extern void func_L01_004048D0(void *, void *);
extern void func_L01_00404808(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L02_004D36C0(s32, s32);

/* Update function of what is probably a water surface shaped by a path: initializes it, scrolls
   its layers and queues the draw callback. If a moby is linked, it also tests whether the hero
   is touching a moby of class 0x1C7A and then switches the hero to state 0x7D. */
void func_L02_003A28A8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 probe;
    vu0_v4 offset;
    u8 *hero;

    if (func_L01_0044C108(moby + 0x10) == 0) {
        return;
    }
    if (moby[0x20] == 0) {
        func_L02_003A29D0(moby, pvars);
    }
    func_L02_003A2C98((s32)moby, (Obj_003A2C98 *)pvars);
    if (func_L02_003A3878(pvars) != 0) {
        func_L01_004048D0(func_L02_003A2EC8, moby);
    } else {
        func_L01_00404808(func_L02_003A2EC8, moby);
    }
    if (*(s32 *)(pvars + 0x98) != -1) {
        *(u128_003A28A8 *)&probe = *(u128_003A28A8 *)(D_001A4BE0 + 0x80);
        hero = D_001A4BE0;
        func_0038CF68(&offset, *(u8 **)(hero + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(&probe, &offset, &probe);
        if (func_L01_003FB640(&probe, 0, *(u8 **)(hero + 0x25C0), 0.5f) != 0 && D_L02_001E8058 != 0 &&
            *(s16 *)(D_L02_001E8058 + 0xAA) == 0x1C7A && *(s32 *)(hero + 0x25C4) != 0x7D) {
            func_L02_004D36C0(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_003A28A8 */
