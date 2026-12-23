#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004E56D0 (src/levels/shared/L30_004E5158.c): 255 -> 32 */
typedef struct VidcomicHeroWeaponView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} VidcomicHeroWeaponView;
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;
extern VidcomicHeroStateView hero_us;
extern u8 *func_003C24B0(s32, s32);

/* localdecomp:start func_L30_004E17D0 */
/* Spawns a helper moby whose class depends on the hero's mode value at offset 0x1B04 (0x15D5,
 * 0x1C7D, 0x1C7E or 0x1C7C), stores it in the hero's data and copies the flags from the hero's
 * current target. */
void vidcomic_spawn_weapon_us(void) {
    u8 *obj = 0;

    switch (((VidcomicHeroWeaponView *)&hero_us)->x1B04) {
    case 1:
        obj = func_003C24B0(0x15D5, 0x80);
        break;
    case 2:
        obj = func_003C24B0(0x1C7D, 0x80);
        break;
    case 4:
        obj = func_003C24B0(0x1C7E, 0x80);
        break;
    case 3:
    case 5:
        obj = func_003C24B0(0x1C7C, 0x80);
        break;
    default:
        break;
    }

    if (obj != 0) {
        ((VidcomicHeroWeaponView *)&hero_us)->x1B24 = obj;
        *(s16 *)(obj + 0x32) = 0x20;
        obj[0x31] = 1;
        *(long *)(obj + 0x38) = *(long *)(((VidcomicHeroWeaponView *)&hero_us)->x25C0 + 0x38);
    }
}
/* localdecomp:end func_L30_004E17D0 */
