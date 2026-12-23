#include "common.h"

/* localdecomp:start func_L39_0052BCA8 */
typedef struct { u8 pad0[0x170]; s32 w170; u8 pad174[0x604 - 0x174]; s32 w604; u8 pad608[0x638 - 0x608]; s16 h638; } G_0052BCA8;
typedef struct { u8 pad0[0x20]; u8 b20; u8 pad21[0xF]; u8 b30; u8 pad31[0x37]; u8 *p68; } O_0052BCA8;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u8 pad10[0x10]; s32 f20; } N_0052BCA8;
typedef struct { s32 f0; u8 pad4[0x214]; } T_0052BCA8;
extern G_0052BCA8 D_001A5CD0;
extern T_0052BCA8 D_L39_00352940;
extern N_0052BCA8 D_L39_00240628 __attribute__((section(".sdata")));
extern void func_L39_0066F628(s32, void *, s32, void *);
extern void func_L39_0061CC70(void);

/* On its first frame, takes the match time limit in milliseconds from the network settings (5
   minute steps) or the match rules (minutes), -1 for none, and passes it on with its pvars,
   probably to set up the match clock; on later frames it runs func_L39_0061CC70. */
void func_L39_0052BCA8(O_0052BCA8 *moby) {
    s32 limit;
    s32 limit_arg;
    G_0052BCA8 *network = &D_001A5CD0;

    if (network->h638 != 0) {
        D_L39_00352940.f0 = -1;
    }
    if (moby->b20 == 0) {
        if (network->w170 == 0) {
            limit = (network->w604 & 7) * 300000;
        } else {
            limit = D_L39_00240628.f8 * 60000;
        }
        limit_arg = -1;
        if (limit != 0) {
            limit_arg = limit;
        }
        func_L39_0066F628(limit_arg, moby->p68, (s32)(moby->p68 + 0x1B0), moby->p68 + 0x200);
        moby->b20 = 1;
        moby->b30 = 0xFF;
    } else {
        func_L39_0061CC70();
    }
}
/* localdecomp:end func_L39_0052BCA8 */

/* localdecomp:start func_L39_0052BD50 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0x290];
    u128_t q290;
    u128_t q2A0;
    char pad1[0x308 - 0x2B0];
    f32 f308;
    f32 f30C;
} B_0052BD50;
typedef struct {
    char pad0[0x1E0];
    s32 i1E0;
    char pad1[0x1F0 - 0x1E4];
    s32 i1F0;
    char pad2[4];
    B_0052BD50 *b;
    u128_t t;
} Q_0052BD50;
extern void func_L01_004450F0(void *, s32, s32);

/* Resets the moby from the object its pvars point to at +0x1F8: clears two pvar words, sets two
   values of that object to 50, copies its position (lowered by 1) and rotation, and enters state
   1. */
void func_L39_0052BD50(void *moby_ptr) {
    char *moby = moby_ptr;
    Q_0052BD50 *pvars = *(Q_0052BD50 **)(moby + 0x68);
    B_0052BD50 *source;
    u128_t position;

    source = pvars->b;
    pvars->i1E0 = 0;
    pvars->i1F0 = 0;
    position = source->q290;
    source->f308 = 50.0f;
    source->f30C = 50.0f;
    *(u128_t *)(moby + 0x10) = position;
    *(f32 *)(moby + 0x18) -= 1.0f;
    *(u128_t *)(moby + 0xF0) = source->q2A0;
    func_L01_004450F0(moby_ptr, 1, -1);
}
/* localdecomp:end func_L39_0052BD50 */
