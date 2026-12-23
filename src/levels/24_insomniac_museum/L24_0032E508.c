#include "common.h"

/* localdecomp:start func_L24_0032E508 */
__asm__(".extern D_L24_001DF0C0, 4");
extern s32 D_L24_001DF0C0;
extern u8 D_001A4C60[];
extern u8 *D_001D52FC;
extern u8 D_L24_001DCB98[];
extern u8 D_L24_001DCBA8[];
extern u8 D_L24_001DCBB8[];
extern u8 D_L24_001DCBC0[];
extern u8 D_L24_001DCBC8[];
extern u8 D_L24_001DCBD0[];
extern u8 D_L24_001DCBD8[];
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern u8 *func_L03_00348B88(void *);
extern void func_L03_00348C18(void *, void *, void *, s32, s32, s32);
extern s32 func_L03_0043F5D0(f32, s32, s32);

typedef struct { s32 sequence; f32 radius; u8 *menu; s32 pad; u32 col[2]; u8 c0[2]; u8 c1[2]; u8 c2[2]; u8 c3[2]; } S_32E508;

/* Update of an exhibit whose animations can be stepped through: with the hero within the radius
   at pvars+4, triangle moves on to the class's next animation sequence. It also builds a tweak
   menu for its two pulsing glow colors and glows with them. */
void func_L24_0032E508(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *menu;
    s32 i;
    s32 period;

    switch (moby[0x20]) {
    case 0:
        for (i = 0; i < 2; i++) {
            ((S_32E508 *)pvars)->col[i] = (((S_32E508 *)pvars)->c3[i] << 24) | (((S_32E508 *)pvars)->c2[i] << 16)
                | (((S_32E508 *)pvars)->c1[i] << 8) | ((S_32E508 *)pvars)->c0[i];
        }
        *(s32 *)pvars = 0;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CF38(D_001A4C60, moby + 0x10) <= *(f32 *)(pvars + 4)) {
            func_L01_00452560(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                (*(s32 *)pvars)++;
                if (*(s32 *)pvars >= (*(u8 **)(moby + 0x24))[0xC]) {
                    *(s32 *)pvars = 0;
                }
                if (moby[0x43] != *(s32 *)pvars) {
                    func_003C3A10(moby, *(s32 *)pvars, 0, 10);
                }
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            *(u8 **)(pvars + 8) = func_L03_00348B88(moby);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x18, D_L24_001DCB98, 4, -1000, 1000);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x18, D_L24_001DCBA8, 4, -1000, 1000);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x18, D_L24_001DCBB8, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x1A, D_L24_001DCBC0, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x1C, D_L24_001DCBC8, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x1E, D_L24_001DCBD0, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x19, D_L24_001DCBD8, 4, -1000, 1000);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x19, D_L24_001DCBA8, 4, -1000, 1000);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x19, D_L24_001DCBB8, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x1B, D_L24_001DCBC0, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x1D, D_L24_001DCBC8, 2, 0, 0xFF);
            func_L03_00348C18(*(u8 **)(pvars + 8), pvars + 0x1F, D_L24_001DCBD0, 2, 0, 0xFF);
        }
        func_L01_00452560(0, 1, 0, 1, 0, 0, 0);
        menu = *(u8 **)(pvars + 8);
        if (menu == 0 || *(s16 *)(menu + 0xAA) != 0x118A || menu[0x20] == 0xFE || menu[0x20] == 0xFD) {
            for (i = 0; i < 2; i++) {
                ((S_32E508 *)pvars)->col[i] = (((S_32E508 *)pvars)->c3[i] << 24) | (((S_32E508 *)pvars)->c2[i] << 16)
                | (((S_32E508 *)pvars)->c1[i] << 8) | ((S_32E508 *)pvars)->c0[i];
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    if (moby[0x31] != 0) {
        period = 8;
        *(s32 *)(moby + 0x78) = func_L03_0043F5D0((f32)(D_L24_001DF0C0 % period) * 6.2831855f / (f32)period - 3.1415927f,
                                                 *(s32 *)(pvars + 0x10), *(s32 *)(pvars + 0x14));
    }
}
/* localdecomp:end func_L24_0032E508 */
