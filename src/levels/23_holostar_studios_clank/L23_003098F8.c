#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L23_003098F8 */
extern s32 D_001A71A0[];
extern s32 D_L23_001DC5F0;
extern s32 D_L23_001DC5F4;
extern void func_003A4F28(s32);
extern void func_003C2880(s32);
extern void func_L01_00424D88(s32);

/* Releases owner's shot: stops the looping sound if owner is the hero, and removes the shot and
   its light if it is still in state 0 (charging). Only the D_L23_001DC5F4 slot is checked. */
void func_L23_003098F8(s32 owner)
{
    s32 hero_moby = D_001A71A0[0];
    s32 *slot = &D_L23_001DC5F4;
    char *shot;

    if (owner == hero_moby) {
        if (D_L23_001DC5F0 != -1) {
            func_003A4F28(D_L23_001DC5F0);
            D_L23_001DC5F0 = -1;
        }
    }
    shot = (char *)*slot;
    if (shot == 0)
        return;
    if (*(short *)(shot + 0xAA) != 0x5F3) {
        *slot = 0;
        return;
    }
    if (*(unsigned char *)(shot + 0x20) != 0)
        return;
    {
        char *vars = *(char **)(shot + 0x68);
        s32 light;

        *(u8 *)0x001D6160 = 0;
        *(u8 *)0x001D6170 = 0;
        light = *(s16 *)(vars + 0x2C);
        if (light != -1)
            func_L01_00424D88(light);
    }
    func_003C2880(*slot);
    *slot = 0;
}
/* localdecomp:end func_L23_003098F8 */

/* localdecomp:start func_L23_003099A8 */
extern s32 D_001A71A0[];
extern s32 D_L23_001DC5F4;
extern s32 D_L23_001DC5F8;

/* Returns whether the owner has a live shot: the hero uses the slot D_L23_001DC5F4, any other
   owner D_L23_001DC5F8. */
s32 func_L23_003099A8(s32 owner) {
    return *(((owner ^ D_001A71A0[0]) == 0) ? &D_L23_001DC5F4 : &D_L23_001DC5F8) != 0;
}
/* localdecomp:end func_L23_003099A8 */
