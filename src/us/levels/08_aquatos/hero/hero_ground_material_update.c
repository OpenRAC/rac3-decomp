#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L08_004C5898 */
extern u8 D_1A4BE0[];
extern s32 hero_max_health_us[];
extern u8 gravity_boots_owned_us[];
extern void func_00388468(void *, s32);
extern void hero_damage_us(s32);
extern void hero_change_state_aquatos_us(s32, s32);

/* Resets the hero's 16-byte record at +0x1470 (keeping its mode and byte 0x147F), then sets hero
 * flags by mode: some modes enable bits, mode 0x11 costs health via hero_damage, and mode 0 flags a
 * timing window. */
void hero_ground_material_update_us(void)
{
    u8 *p = D_1A4BE0;
    s16 mode = *(s16 *)(p + 0x1470);
    u8 keep = *(u8 *)(p + 0x147F);
    func_00388468(p + 0x1470, 16);
    *(u8 *)(p + 0x147F) = keep;
    *(s16 *)(p + 0x1470) = mode;
    *(u8 *)(p + 0x25EA) = 0;
    *(s16 *)(p + 0x368) = 0;
    if (*(u8 *)(p + 0x25EE) != 0)
        return;
    if (*(s32 *)(p + 0x360) != 0) {
        if (mode == -1)
            return;
    } else {
        if (mode == -1)
            return;
    }
    if (mode == 2 || mode == 0x11 || mode == 0x12) {
        u8 *m = D_1A4BE0;
        if (*(s16 *)(m + 0x1DE) == 0 && (*(s16 *)(m + 0x36C) == 0 || *(f32 *)(m + 0x33C) < 2.5f)) {
            *(u8 *)(m + 0x1479) = 1;
            if (*(u8 *)(m + 0x25E4) == 0 && gravity_boots_owned_us[0] != 0)
                *(s16 *)(m + 0x368) = 1;
        }
    }
    if (mode == 0x11) {
        u8 *h = D_1A4BE0;
        if (*(s16 *)(h + 0x1DC) == 0 && *(s16 *)(h + 0x36C) == 0) {
            if (*(s32 *)(h + 0x25CC) != 7) {
                hero_damage_us(hero_max_health_us[0] / 8);
                *(s16 *)(h + 0x1DC) = 0x5A;
                hero_change_state_aquatos_us(0xB1, 1);
            }
        }
    }
    if (mode == 0xE) {
        u8 *h = D_1A4BE0;
        *(u8 *)(h + 0x1476) = 1;
        *(f32 *)(h + 0x2848) = 0.2f;
        *(f32 *)(h + 0x350) = *(f32 *)(h + 0x338) + 0.2f;
    }
    if (mode == 0) {
        f32 d;
        u8 *h = D_1A4BE0;
        d = *(f32 *)(h + 0x350) - *(f32 *)(h + 0x338);
        *(f32 *)(h + 0x2848) = d;
        if (d < 0.85f && d > 0.25f)
            *(u8 *)(h + 0x25EA) = 1;
        h = D_1A4BE0;
        *(u8 *)(h + 0x1476) = 1;
    }
    if (mode == 8 || mode == 0x12) {
        u8 *h = D_1A4BE0;
        *(u8 *)(h + 0x147C) = 1;
    }
    if (mode == 0xC) {
        u8 *h = D_1A4BE0;
        *(u8 *)(h + 0x147C) = 1;
    }
}
/* localdecomp:end func_L08_004C5898 */
