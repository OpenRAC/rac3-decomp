#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_upgrade_fx_glows_draw.h"
#include "structs/globals_weapons.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00391EC8 */
#include "vu0.h"
typedef int Q_00391EC8 __attribute__((mode(TI)));
extern struct WeaponUpgradeGlows weapon_upgrade_glows[];
__asm__(".extern D_L01_001DDFF4, 4");
extern s32 weapon_upgrade_glow_texture;
extern void billboard_l01_draw(void *, f32, s32, s32, f32, s32, s32, f32);
/* Draws every glow owned by owner, at its offset from the owner's position, as two camera-facing
   quads: a white one and a half-opacity colored one. */
void weapon_upgrade_fx_glows_draw(u8 *owner) {
    struct WeaponUpgradeGlows *glow = weapon_upgrade_glows;
    while (1) {
        if (glow->owner == owner) {
            vu0_v4 pos;
            vec_add_ab(&pos, &glow->pos, owner + 0x10);
            billboard_l01_draw(&pos, glow->inner_size, 0x7F7F7F, glow->alpha, glow->angle, weapon_upgrade_glow_texture, 2, 0.001f);
            billboard_l01_draw(&pos, glow->outer_size, glow->color, glow->alpha >> 1, glow->angle, weapon_upgrade_glow_texture, 2, 0.001f);
        }
        glow++;
        if ((s32)glow >= (s32)(weapon_upgrade_glows + 128)) break;
    }
}
/* localdecomp:end func_L01_00391EC8 */
