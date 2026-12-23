#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/level_08.h"
#include "names/levels/level_09.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004F7878 */
extern u8 hero[];
extern s32 hero_max_health[];
extern u8 gravity_boots_owned[];
extern void zero_qwords(void *, s32);
extern void hero_damage(s32);
extern void hero_guise_end(void);
extern s32 hero_change_state_marcadia(s32, s32);

/* from `hero_floor_material_thran` (rac3), `hero_ground_material_update` and `hero_floor_material_tyhrranosis` */
void hero_floor_material_marcadia(void)
{
    u8 *hero_data = hero;
    s16 material = *(s16 *)(hero_data + 0x1470);
    u8 kept_byte = *(u8 *)(hero_data + 0x147F);
    s32 on_ground;
    zero_qwords(hero_data + 0x1470, 16);
    *(u8 *)(hero_data + 0x147F) = kept_byte;
    *(s16 *)(hero_data + 0x1470) = material;
    *(u8 *)(hero_data + 0x25EA) = 0;
    *(s16 *)(hero_data + 0x368) = 0;
    if (*(u8 *)(hero_data + 0x25EE) != 0)
        return;
    on_ground = 0;
    if (*(s32 *)(hero_data + 0x360) != 0 || (*(s32 *)(hero_data + 0x25C4) == 0x80 && *(f32 *)(hero_data + 0x33C) < 0.4f))
        on_ground = 1;
    if (material == -1)
        return;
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
                hero_change_state_marcadia(0xB1, 1);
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
        f32 d;
        u8 *h = hero;
        d = *(f32 *)(h + 0x350) - *(f32 *)(h + 0x338);
        *(f32 *)(h + 0x2848) = d;
        if (d < 0.85f && d > 0.25f)
            *(u8 *)(h + 0x25EA) = 1;
        h = hero;
        *(u8 *)(h + 0x1476) = 1;
    }
    if (material == 3) {
        u8 *h = hero;
        *(u8 *)(h + 0x1478) = 1;
    }
    if (material == 0xB) {
        u8 *h = hero;
        *(u8 *)(h + 0x147D) = 1;
    }
    if (material == 8 || material == 0x12) {
        u8 *h = hero;
        *(u8 *)(h + 0x147C) = 1;
    }
    if (material == 0xC) {
        u8 *h = hero;
        *(u8 *)(h + 0x147C) = 1;
    }
    {
        u8 *h = hero;
        if (*(u8 *)(h + 0x1478) != 0 && *(s32 *)(h + 0x25C4) != 0x6A) {
            s32 c = *(s32 *)(h + 0x25C4);
            if (c != 0x7D) {
                f32 a = *(f32 *)(h + 0x88);
                f32 b = *(f32 *)(h + 0x354);
                if (__builtin_fabsf(b - (a + 0.25f)) < 1.0f && 0.0f < b - a) {
                    if (!(c == 0x6B && *(u8 *)(h + 0x46E) == 0) && (*(f32 *)(h + 0x118) < 0.0f || c == 0x80)) {
                        hero_guise_end();
                        if (*(s32 *)(h + 0x2850) == 0) {
                            hero_change_state_marcadia(0x7D, 1);
                            return;
                        }
                        hero_change_state_marcadia(0x6A, 1);
                        return;
                    }
                }
            }
        }
    }
    {
        u8 *h = hero;
        if (*(u8 *)(h + 0x147D) != 0 && *(s32 *)(h + 0x25C4) != 0x7D && *(s32 *)(h + 0x25C4) != 0x79) {
            f32 a = *(f32 *)(h + 0x88);
            f32 b = *(f32 *)(h + 0x354);
            if (__builtin_fabsf(b - (a + 0.25f)) < 1.0f && 0.0f < b - a && (*(f32 *)(h + 0x118) < 0.0f || *(s32 *)(h + 0x25C4) == 0x80)) {
                hero_guise_end();
                hero_change_state_marcadia(0x7D, 1);
            }
        }
    }
}
/* localdecomp:end func_L04_004F7878 */
