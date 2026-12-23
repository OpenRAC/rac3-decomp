#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AF398 */
extern void func_L07_003AF600(void *);
extern void func_L07_003AF678(u8 *);
extern s32 func_L07_003AF758(u8 *);
extern void func_L07_003AF7F8(u8 *);
extern void func_L07_003AF7B8();
extern void func_L07_003AF920(u8 *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_004AA760(s32, void *);
/* Update of a turret, probably a gun turret: when its target is valid it spins up, fires every
   sixth frame while tracking the target, then spins down and waits before it can spin up again. */
void func_L07_003AF398(u8 *moby) {
    u8 *pvars;
    func_L07_003AF600(moby);
    func_L07_003AF678(moby);
    pvars = *(u8 **)(moby + 0x68);
    /* States: 1 idle, 2 spinning up, 3 firing, 4 spinning down, 5 pause. pvars +0xD4 is the spin
       rate in radians a frame. */
    switch (moby[0x20]) {
    case 1:
        if (func_L07_003AF758(moby)) {
            func_003A52A0(1, 4, moby);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        *(f32 *)(pvars + 0xD4) += 0.010053097f;
        if (*(f32 *)(pvars + 0xD4) > 0.25132743f) {
            *(f32 *)(pvars + 0xD4) = 0.25132743f;
            func_L01_004450F0(moby, 3, -1);
        }
        func_L07_003AF7F8(moby);
        ((void (*)(void *, f32))func_L07_003AF7B8)(moby, *(f32 *)(pvars + 0xD4));
        if (!func_L07_003AF758(moby)) func_L01_004450F0(moby, 4, -1);
        break;
    case 3:
        if (func_L01_004561B8(moby)) *(s16 *)(pvars + 0xE8) = 250;
        if (++*(u16 *)(moby + 0x96) >= 6) {
            func_003A52A0(0, 0, moby);
            func_L07_003AF920(moby);
            *(u16 *)(moby + 0x96) = 0;
        }
        func_L07_003AF7F8(moby);
        ((void (*)(void *, f32))func_L07_003AF7B8)(moby, *(f32 *)(pvars + 0xD4));
        if (func_0038CB00(pvars + 0xE8) || !func_L07_003AF758(moby))
            func_L01_004450F0(moby, 4, -1);
        break;
    case 4:
        *(f32 *)(pvars + 0xD4) -= 0.010053097f;
        if (*(f32 *)(pvars + 0xD4) <= 0.0f) {
            *(f32 *)(pvars + 0xD4) = 0.0f;
            if (func_L07_003AF758(moby)) func_L01_004450F0(moby, 5, -1);
            else {
                func_L01_004AA760(1, moby);
                func_L01_004450F0(moby, 1, -1);
            }
        }
        ((void (*)(void *, f32))func_L07_003AF7B8)(moby, *(f32 *)(pvars + 0xD4));
        break;
    case 5:
        if (func_L01_004561B8(moby)) *(s16 *)(pvars + 0xE8) = 100;
        if (!func_L07_003AF758(moby)) {
            func_L01_004AA760(1, moby);
            func_L01_004450F0(moby, 1, -1);
        } else if (func_0038CB00(pvars + 0xE8)) func_L01_004450F0(moby, 2, -1);
        break;
    }
}
/* localdecomp:end func_L07_003AF398 */
