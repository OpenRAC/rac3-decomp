#include "common.h"

/* declared by functions of L13_003C5430.c, which this file was cut from */
extern f32 D_L13_001DEB58;
extern f32 func_003824E0(f32, f32);

/* localdecomp:start func_L13_003C54F8 */
__asm__(".extern D_L13_001DEB58, 4");
extern s32 D_L13_001E1B18_003C54F8;
extern f32 D_L13_001E1B20_003C54F8[] __attribute__((section(".sdata")));
extern u8 D_001426E0[];
extern u8 D_001D54B0[] __attribute__((section(".sdata")));
extern void func_0038CC88(void *, void *, s32);
extern f32 func_003C4088(f32, f32, f32);

/* Picks the prize (0 to 4) for this spin by weighted random choice, then moves the working
   weights so the prize just drawn becomes less likely and the others drift back to their base
   values. Prize 2, the jackpot, cannot come up in the first 74 plays; after that, until the
   skill point for it is earned, it is heavily favoured until first drawn. */
void func_L13_003C54F8(u8 *moby)
{
    f32 weights[5];
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 total_weight;
    f32 roll;
    s32 i;
    u8 *save_data;

    func_0038CC88(weights, D_L13_001E1B20_003C54F8, sizeof(weights));
    if (*(s32 *)(pvars + 0x254) != 0) {
        weights[4] = 0.0f;
    }
    save_data = D_001426E0;
    /* Byte 0x81 counts plays: no jackpot before the 75th. */
    if (save_data[0x81] < 125) {
        save_data[0x81]++;
    }
    if (save_data[0x81] < 75) {
        weights[2] = 0.0f;
    } else if (D_L13_001E1B18_003C54F8 == 0 && D_001D54B0[16] == 0) {
        weights[2] = 100.0f;
    }
    total_weight = 0.0f;
    for (i = 0; i < 5; i++) {
        total_weight += weights[i];
    }
    roll = func_003824E0(0.0f, total_weight);
    for (i = 0; i < 4; i++) {
        roll -= weights[i];
        if (roll < 0.0f) {
            break;
        }
    }
    *(s32 *)(pvars + 0x240) = i;
    if (i == 2) {
        D_L13_001E1B18_003C54F8 = 1;
    }
    for (i = 0; i < 5; i++) {
        if (i == *(s32 *)(pvars + 0x240)) {
            D_L13_001E1B20_003C54F8[i] = func_003C4088(D_L13_001E1B20_003C54F8[i], 0.0f, 0.5f);
        } else {
            D_L13_001E1B20_003C54F8[i] = func_003C4088(D_L13_001E1B20_003C54F8[i], (&D_L13_001DEB58)[i], 0.5f);
        }
    }
}
/* localdecomp:end func_L13_003C54F8 */
