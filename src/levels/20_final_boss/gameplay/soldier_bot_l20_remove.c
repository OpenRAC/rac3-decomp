#include "common.h"

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } T_003FB630;
typedef struct { u8 pad0[0x68]; T_003FB630 *x68; } O_003FB630;

/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void func_L20_003FE9C0(u8 *, s32);
extern void func_003C2880(void *);

/* localdecomp:start func_L20_003FE9C0 */
typedef struct { u8 pad0[0x30]; f32 x30; u8 pad1[0x368]; s32 x39C; u8 pad2[0x4C]; void *x3EC; } T_003FE9C0;
extern s16 *D_L20_0021CFE0[];
extern u8 *D_L20_001E029C;
__asm__(".extern D_L20_001E029C, 16");
extern s32 D_L20_001E02D8;
extern s32 D_L20_001E02D8_003FE9C0;
__asm__(".extern D_L20_001E02D8_003FE9C0, 16");
extern u8 D_L20_001D66B0[8];
__asm__(".extern D_L20_001D66B0, 16");
extern void func_L03_0043FC00(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_00445BE0(s32, s32);

/* Removes the companion moby and, if byte +0xBC is 0, alerts the moby's group. Unless quiet is
   nonzero, it first bursts both mobys apart, reports the kill if health is gone, and increments
   the counter at pvars +0x39C of every member of the group. */
void func_L20_003FE9C0(u8 *moby, s32 quiet) {
    T_003FE9C0 *pvars = *(T_003FE9C0 **)(moby + 0x68);
    s16 *member;
    s16 *group;
    u8 *mobys;
    s32 i;

    if (quiet == 0) {
        func_L03_0043FC00((s32)moby, 0x7FFF, D_L20_001D66B0, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        if (pvars->x3EC != 0) {
            func_L03_0043FC00((s32)pvars->x3EC, 0x7FFF, D_L20_001D66B0, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        }
        if (pvars->x30 <= 0.0f) {
            func_L01_004443E8(moby, 0, 3);
        }
        i = moby[0x21];
        group = D_L20_0021CFE0[i];
        if (group != 0 && i < D_L20_001E02D8) {
            u8 *mobys = D_L20_001E029C;
            member = group;
            do {
                (*(T_003FE9C0 **)&mobys[((*(u16 *)member & 0x7FFF) << 8) + 0x68])->x39C++;
            } while (*member++ >= 0);
        }
    }
    if (pvars->x3EC != 0) {
        func_003C2880(pvars->x3EC);
        pvars->x3EC = 0;
    }
    if (moby[0xBC] == 0) {
        s32 j = moby[0x21];
        if (j < D_L20_001E02D8_003FE9C0 && D_L20_0021CFE0[j] != 0) {
            func_L01_00445BE0(j, 0);
        }
    }
}
/* localdecomp:end func_L20_003FE9C0 */
