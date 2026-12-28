#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0034D110 */
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);
__asm__(".extern D_L24_001DD3BC, 4");
__asm__(".extern D_L24_001DD3B8, 4");
__asm__(".extern D_L24_001DD3C4, 4");
__asm__(".extern D_L24_001DD3C0, 4");
extern f32 trailed_projectile_glow_spin_degrees;
extern s32 trailed_projectile_glow_texture;
extern f32 trailed_projectile_glow_size;
extern f32 trailed_projectile_flare_size;

/* Draw callback of the trailed projectile: draws its layered, spinning glow billboards. */
void trailed_projectile_glow_draw(struct Moby *moby) {
    u8 *position = &moby->position;
    struct TrailedProjectileGlowVars *pvars = moby->pvar;
    f32 spin;

    spin = angle_add(pvars->spin, trailed_projectile_glow_spin_degrees * DEG_TO_RAD(1.0f));
    pvars->spin = spin;
    fx_billboard(position, trailed_projectile_glow_texture, 0x457F7F8F, 1, trailed_projectile_glow_size, 0.08f, angle_add(-spin * 1.5f, 0.0f));
    fx_billboard(position, trailed_projectile_glow_texture, 0x450000FF, 1, trailed_projectile_glow_size, 0.08f, pvars->spin * 0.5f);
    fx_billboard(position, trailed_projectile_glow_texture, 0x450000FF, 1, trailed_projectile_glow_size, 0.08f, angle_add(pvars->spin * 2.5f, 0.0f));
    fx_billboard(position, 0x31, 0x20FF2050, 1, 0.36f, 0.08f, pvars->spin * 0.5f);
    fx_billboard(position, 0x31, 0x20FF2050, 1, 0.36f, 0.08f, pvars->spin * -0.5f);
    fx_billboard(position, 0x2F, 0x507F7F7F, 1, trailed_projectile_flare_size, 0.08f, rand_angle());
}
/* localdecomp:end func_L24_0034D110 */
