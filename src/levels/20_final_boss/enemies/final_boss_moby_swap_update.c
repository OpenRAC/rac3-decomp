#include "common.h"

/* localdecomp:start func_L20_003F09D0 */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} C_003F09D0;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    C_003F09D0 *pclass;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    s32 *pvar;
    u8 pad6c[0x98 - 0x6C];
    s32 f98;
    u8 pad9c[0x100 - 0x9C];
} M_003F09D0;
typedef struct {
    u8 pad[0x30];
    u8 a[0x40];
    u8 b[0x10];
} R_003F09D0;
extern M_003F09D0 *D_L20_001E029C;
__asm__(".extern D_L20_001E029C, 16");
extern R_003F09D0 *D_L20_001E0380;
__asm__(".extern D_L20_001E0380, 16");
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);

/* Controller for a scripted change in the level. On its first update it hides two mobys named by
   its pvars (no collision or sounds); once a third moby is gone it triggers another, teleports
   the hero to a cuboid and brings the two hidden mobys back. */
void func_L20_003F09D0(M_003F09D0 *moby) {
    s32 *pvars = moby->pvar;

    if (moby->state == 0) {
        M_003F09D0 *first_hidden;
        M_003F09D0 *second_hidden;
        moby->f30 = 0xFF;
        first_hidden = &D_L20_001E029C[pvars[3]];
        first_hidden->f98 = 0;
        first_hidden->flags = (first_hidden->flags | 0x41) & ~0x1000;
        func_L01_004AA7E8(first_hidden, 1);
        first_hidden->flags |= 2;
        second_hidden = &D_L20_001E029C[pvars[4]];
        second_hidden->f98 = 0;
        second_hidden->flags = (second_hidden->flags | 0x41) & ~0x1000;
        func_L01_004AA7E8(second_hidden, 1);
        second_hidden->flags |= 2;
        moby->state = 1;
    }
    if (moby->state == 1) {
        M_003F09D0 *watched = &D_L20_001E029C[pvars[0]];
        if (watched == 0 || watched->state == 0xFE || watched->state == 0xFD) {
            M_003F09D0 *first_hidden;
            M_003F09D0 *second_hidden;
            R_003F09D0 *cuboid;
            func_L01_00456230(&D_L20_001E029C[pvars[1]], 1);
            cuboid = &D_L20_001E0380[pvars[2]];
            func_L01_004F50C8(cuboid->a, cuboid->b, 0, 1);
            first_hidden = &D_L20_001E029C[pvars[3]];
            first_hidden->flags &= ~0x41;
            first_hidden->flags |= first_hidden->pclass->f44 & 0x1000;
            first_hidden->f98 = first_hidden->pclass->f10;
            first_hidden->flags &= ~2;
            second_hidden = &D_L20_001E029C[pvars[4]];
            second_hidden->flags &= ~0x41;
            second_hidden->flags |= second_hidden->pclass->f44 & 0x1000;
            second_hidden->f98 = second_hidden->pclass->f10;
            second_hidden->flags &= ~2;
            moby->state = 2;
        }
    }
}
/* localdecomp:end func_L20_003F09D0 */
