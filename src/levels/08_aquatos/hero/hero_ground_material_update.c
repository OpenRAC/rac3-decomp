#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/hero/hero_ground_material_update.h"

/* localdecomp:start func_L08_004C9B28 */
extern u8 hero[];
extern s32 hero_max_health[];
extern u8 gravity_boots_owned[];
extern void zero_qwords(void *, s32);
extern void hero_damage(s32);
extern s32 hero_change_state_aquatos(s32, s32);

/* Rebuilds the hero's ground material flags at +0x1470 from the material under him: slower
   walking, wading in water, puddles, and damage with a knockback action on material 0x11. */
void hero_ground_material_update(void)
{
    u8 *ratchet = hero;
    s16 material = *(s16 *)(ratchet + 0x1470);
    u8 saved_byte = *(u8 *)(ratchet + 0x147F);
    zero_qwords(ratchet + 0x1470, 16);
    *(u8 *)(ratchet + 0x147F) = saved_byte;
    *(s16 *)(ratchet + 0x1470) = material;
    *(u8 *)(ratchet + 0x25EA) = 0;
    *(s16 *)(ratchet + 0x368) = 0;
    if (*(u8 *)(ratchet + 0x25EE) != 0)
        return;
    if (*(s32 *)(ratchet + 0x360) != 0) {
        if (material == -1)
            return;
    } else {
        if (material == -1)
            return;
    }
    if (material == 2 || material == 0x11 || material == 0x12) {
        u8 *m = hero;
        if (*(s16 *)(m + 0x1DE) == 0 && (*(s16 *)(m + 0x36C) == 0 || *(f32 *)(m + 0x33C) < 2.5f)) {
            *(u8 *)(m + 0x1479) = 1;
            if (*(u8 *)(m + 0x25E4) == 0 && gravity_boots_owned[0] != 0)
                *(s16 *)(m + 0x368) = 1;
        }
    }
    if (material == 0x11) {
        u8 *h = hero;
        if (*(s16 *)(h + 0x1DC) == 0 && *(s16 *)(h + 0x36C) == 0) {
            if (*(s32 *)(h + 0x25CC) != 7) {
                hero_damage(hero_max_health[0] / 8);
                *(s16 *)(h + 0x1DC) = 0x4B;
                hero_change_state_aquatos(0xB1, 1);
            }
        }
    }
    if (material == 0xE) {
        u8 *h = hero;
        *(u8 *)(h + 0x1476) = 1;
        *(f32 *)(h + 0x2848) = 0.2f;
        *(f32 *)(h + 0x350) = *(f32 *)(h + 0x338) + 0.2f;
    }
    if (material == 0) {
        f32 depth;
        u8 *h = hero;
        depth = *(f32 *)(h + 0x350) - *(f32 *)(h + 0x338);
        *(f32 *)(h + 0x2848) = depth;
        if (depth < 0.85f && depth > 0.25f)
            *(u8 *)(h + 0x25EA) = 1;
        h = hero;
        *(u8 *)(h + 0x1476) = 1;
    }
    if (material == 8 || material == 0x12) {
        u8 *h = hero;
        *(u8 *)(h + 0x147C) = 1;
    }
    if (material == 0xC) {
        u8 *h = hero;
        *(u8 *)(h + 0x147C) = 1;
    }
}
/* localdecomp:end func_L08_004C9B28 */
