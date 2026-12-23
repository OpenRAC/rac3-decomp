#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} S_003CD938;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void func_L07_003CD2E8(void *, s32);
extern void func_L07_003CD2E8(void *, s32);
extern void func_L07_003CD2E8(void *, int);

/* localdecomp:start func_L07_003CDC80 */
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_L07_003CD2E8(void *, s32);
extern void func_L07_003CD938(void *);
extern s32 func_L07_003CD9F8(void *, s32);
extern void func_L07_003CE940(void *);
extern s32 func_L07_003CDB30(void *);

/* Keeps facing the target during an attack and, when the animation ends, chains another attack,
   leaps away or returns to choosing. */
void func_L07_003CDC80(u8 *moby) {
    u8 *yaw = moby + 0xF8;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 heading;
    f32 roll;
    s32 attack;

    heading = func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10),
                        *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14));
    func_L01_00448890(yaw, vars + 0x204, 0, heading,
                      *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168),
                      *(f32 *)(vars + 0x16C));
    if (moby[0x60] & 2) {
        vars[0x407] = 0;
        if (moby[0x20] == 0x10) {
            func_L07_003CD938(moby);
            return;
        }
        attack = -1;
        vars[0x405] = vars[0x405] + 1;
        if (vars[0x406] == 0) {
            roll = func_003824E0(0.0f, 1.0f);
            if (roll < 0.7f) {
                attack = func_L07_003CD9F8(moby, 1);
            }
        }
        if (attack == -1) {
            func_L07_003CE940(moby);
            if (func_L07_003CDB30(moby) == 0) {
                func_L07_003CD2E8(moby, 6);
            }
        } else {
            vars[0x404] = attack;
            func_L07_003CD2E8(moby, attack + 0xC);
        }
    }
}
/* localdecomp:end func_L07_003CDC80 */
