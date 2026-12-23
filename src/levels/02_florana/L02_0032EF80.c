#include "common.h"

/* localdecomp:start func_L02_0032EF80 */
typedef struct S_B_32EF80 {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 pad_b[4];
    u8 fF;
} S_B_32EF80;
typedef struct S_O_32EF80 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x32];
    S_B_32EF80 *f68;
    u8 pad6C[0x3E];
    s16 fAA;
} S_O_32EF80;
typedef struct S_P_32EF80 {
    u8 pad0[0x21];
    u8 f21;
    u8 pad22[0x46];
    S_B_32EF80 *f68;
} S_P_32EF80;

extern u8 D_001A4C60[];
extern s32 func_L01_00456500(void *a, s32 b);
extern s32 func_L01_00424B88(f32 c, f32 d, void *a, s32 b);
extern void func_L01_00424D88(void);
extern void func_L02_0032F1C8(void *p);
extern s16 *D_L02_0021B460[];
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE99C, 16");
extern u32 D_L02_001D66B0;
__asm__(".extern D_L02_001D66B0, 16");
extern s32 D_001DE9D8_sda;
__asm__(".extern D_001DE9D8_sda, 4");

/* While the hero is inside the switch's shape group, clears mode bit 2 on the other mobys of its
   group, sets a flag on those of classes 0x18BD and 0x18C2 and keeps a light on; on leaving,
   restores them and removes the light. */
void func_L02_0032EF80(S_P_32EF80 *moby) {
    S_B_32EF80 *pvars;
    func_L02_0032F1C8(moby);
    pvars = moby->f68;
    if (pvars->f0 != -1 && func_L01_00456500(D_001A4C60, pvars->f0) != 0) {
        s16 *member_id;
        S_O_32EF80 *member;
        member_id = D_L02_0021B460[moby->f21];
        while (moby->f21 != 0xFF && moby->f21 <= D_001DE9D8_sda && member_id != 0 && (member_id[-1] >= 0 || member_id == D_L02_0021B460[moby->f21])) {
            member = (S_O_32EF80 *)(D_L02_001DE99C + ((*member_id & 0x7FFF) << 8));
            if (member == 0) break;
            if ((S_P_32EF80 *)member != moby) {
                member->f34 &= ~2;
                if (member->fAA == 0x18BD) member->f68->fF = 1;
                if (member->fAA == 0x18C2) member->f68->fA = 1;
            }
            member_id++;
        }
        if (pvars->f4 == -1) pvars->f4 = func_L01_00424B88(10.0f, 0.0f, &D_L02_001D66B0, 0x7F608060);
    } else {
        s16 *member_id;
        S_O_32EF80 *member;
        member_id = D_L02_0021B460[moby->f21];
        while (moby->f21 != 0xFF && moby->f21 <= D_001DE9D8_sda && member_id != 0 && (member_id[-1] >= 0 || member_id == D_L02_0021B460[moby->f21])) {
            member = (S_O_32EF80 *)(D_L02_001DE99C + ((*member_id & 0x7FFF) << 8));
            if (member == 0) break;
            if ((S_P_32EF80 *)member != moby) {
                if (member->f20 != 1) {
                    if (member->fAA == 0x18BD) member->f68->fF = 0;
                    if (member->fAA == 0x18C2) member->f68->fA = 0;
                } else {
                    member->f34 |= 2;
                }
            }
            member_id++;
        }
        member = (S_O_32EF80 *)pvars->f4;
        if ((s32)member != -1) { func_L01_00424D88(); pvars->f4 = -1; }
    }
}
/* localdecomp:end func_L02_0032EF80 */

/* localdecomp:start func_L02_0032F1C8 */
typedef struct {
    s32 f0;
    s32 f4;
} S_B_0032F1C8;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x0F];
    u8 f30;
    u8 pad31[0x37];
    S_B_0032F1C8 *f68;
} S_A_0032F1C8;

/* First-frame setup of the area switch: marks its light slot empty, sets the byte at +0x30 to
   0xFF and moves it to state 1. */
void func_L02_0032F1C8(void *arg0) {
    S_A_0032F1C8 *moby = arg0;
    if (moby->f20 == 0) {
        moby->f68->f4 = -1;
        moby->f30 = 0xFF;
        moby->f20 = 1;
    }
}
/* localdecomp:end func_L02_0032F1C8 */
