#include "common.h"

/* localdecomp:start func_L02_0034FE10 */
typedef struct { u8 p0[0x34]; u16 h34; u8 p36[0x62]; s32 f98; u8 p9C[0xE]; s16 hAA; } R_34FE10;
typedef struct { u8 p0[0x92C]; s32 f92C; s32 f930; } P_34FE10;
typedef struct { u8 p0[0x68]; P_34FE10 *f68; } A_34FE10;
extern s16 *D_L02_0021B460[];
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 D_001DE9D8_sda;
__asm__(".extern D_001DE9D8_sda, 4");
extern s32 D_L02_001DE9D8;
__asm__(".extern D_L02_001DE9D8, 16");
void func_L01_004AA7E8(void *, s32);

/* Hides the class 0x16AD and 0x19DB members of the two moby groups named at pvars +0x92C and
   +0x930: draw and collision off, sounds stopped. */
void func_L02_0034FE10(A_34FE10 *moby) {
    P_34FE10 *pvars = moby->f68;
    s16 *entry;
    if (pvars->f92C == 0xFF) return;
    {
        entry = D_L02_0021B460[pvars->f92C];
        while ((pvars->f92C & 0xFF) != 0xFF && pvars->f92C <= D_001DE9D8_sda && entry != 0 && (entry[-1] >= 0 || entry == D_L02_0021B460[pvars->f92C])) {
            R_34FE10 *member = (R_34FE10 *)(D_L02_001DE99C + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) break;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                member->f98 = 0;
                member->h34 = (member->h34 | 0x41) & 0xEFFF;
                func_L01_004AA7E8(member, 1);
                member->h34 |= 2;
            }
            entry++;
        }
    }
    if (pvars->f930 != 0xFF) {
        entry = D_L02_0021B460[pvars->f930];
        while ((pvars->f930 & 0xFF) != 0xFF && pvars->f930 <= D_L02_001DE9D8 && entry != 0 && (entry[-1] >= 0 || entry == D_L02_0021B460[pvars->f930])) {
            R_34FE10 *member = (R_34FE10 *)(D_L02_001DE99C + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                member->f98 = 0;
                member->h34 = (member->h34 | 0x41) & 0xEFFF;
                func_L01_004AA7E8(member, 1);
                member->h34 |= 2;
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L02_0034FE10 */

/* localdecomp:start func_L02_00350030 */
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0x30]; u16 h44; } O_350030;
typedef struct { u8 p0[0x24]; O_350030 *f24; u8 p28[0xC]; u16 h34; u8 p36[0x62]; s32 f98; u8 p9C[0xE]; s16 hAA; } R_350030;
typedef struct { u8 p0[0x92C]; s32 f92C; s32 f930; } P_350030;
typedef struct { u8 p0[0x68]; P_350030 *f68; } A_350030;
extern s16 *D_L02_0021B460[];
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 D_001DE9D8_sda;
__asm__(".extern D_001DE9D8_sda, 4");

/* Shows again the class 0x16AD and 0x19DB members of one of the two moby groups: the group at
   pvars +0x92C when `which` is 1, otherwise the one at +0x930. Restores their collision and draw
   flags from their class. */
void func_L02_00350030(A_350030 *moby, s32 which) {
    P_350030 *pvars = moby->f68;
    s16 *entry;
    if (which == 1) {
        if (pvars->f92C == 0xFF) return;
        entry = D_L02_0021B460[pvars->f92C];
        while ((pvars->f92C & 0xFF) != 0xFF && pvars->f92C <= D_001DE9D8_sda && entry != 0 && (entry[-1] >= 0 || entry == D_L02_0021B460[pvars->f92C])) {
            R_350030 *member = (R_350030 *)(D_L02_001DE99C + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                O_350030 *member_class = member->f24;
                member->h34 &= 0xFFBE;
                member->h34 |= member_class->h44 & 0x1000;
                member->f98 = member_class->f10;
                member->h34 &= 0xFFFD;
            }
            entry++;
        }
    } else {
        if (pvars->f930 == 0xFF) return;
        entry = D_L02_0021B460[pvars->f930];
        while ((pvars->f930 & 0xFF) != 0xFF && pvars->f930 <= D_001DE9D8_sda && entry != 0 && (entry[-1] >= 0 || entry == D_L02_0021B460[pvars->f930])) {
            R_350030 *member = (R_350030 *)(D_L02_001DE99C + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                O_350030 *member_class = member->f24;
                member->h34 &= 0xFFBE;
                member->h34 |= member_class->h44 & 0x1000;
                member->f98 = member_class->f10;
                member->h34 &= 0xFFFD;
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L02_00350030 */
