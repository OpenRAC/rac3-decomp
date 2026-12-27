#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

extern f32 angle_add_us(f32, f32);

/* localdecomp:start func_L01_0033D090 */
extern f32 D_L01_001DD050_0033D090;
__asm__(".extern D_L01_001DD050_0033D090, 4");
extern u8 arc_weapon_muzzle_position_us;
extern f32 fast_cos_us(f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern void electric_arcs_draw_l01(void *);
extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback for the weapon: pulses a three-layer glow at its muzzle point and draws its
   energy arcs. */
void arc_weapon_muzzle_draw_us(void *a0) {
    f32 t;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;
    s32 c0;
    s32 c1;
    s32 c2;

    D_L01_001DD050_0033D090 = angle_add_us(D_L01_001DD050_0033D090, 0.125f);
    t = fast_cos_us(D_L01_001DD050_0033D090);
    f20 = (t + 1.0f) * 0.5f;
    f23 = f20 * 0.0625f + 0.0625f;
    f22 = f20 * 0.19999999f + 0.15f;
    f21 = f20 * 0.125f + 0.125f;
    c0 = colour_lerp_us(f20, 0x2F007F00, 0x3F007F00);
    c1 = colour_lerp_us(f20, 0x2F7F7F7F, 0x5F7F7F7F);
    c2 = colour_lerp_us(f20, 0x10003F00, 0x10003F00);
    electric_arcs_draw_l01(a0);
    fx_billboard_us(&arc_weapon_muzzle_position_us, 0x31, c0, 1, f21, 0.125f, 0.0f);
    fx_billboard_us(&arc_weapon_muzzle_position_us, 0x31, c1, 1, f23, 0.124f, 0.0f);
    fx_billboard_us(&arc_weapon_muzzle_position_us, 0xB, c2, 1, f22, 0.123f, 0.0f);
}
/* localdecomp:end func_L01_0033D090 */
