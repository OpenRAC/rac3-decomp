#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_0035E490 */
typedef struct { u8 p0[0x10]; f32 f10; } EnergyShotDrawVars;
extern f32 energy_shot_glow_spin_rate;
__asm__(".extern D_L07_001DD75C, 4");
extern s32 energy_shot_glow_texture;
__asm__(".extern D_L07_001DD748, 4");
extern u32 energy_shot_glow_color;
__asm__(".extern D_L07_001DD758, 4");
extern f32 energy_shot_glow_size;
__asm__(".extern D_L07_001DD764, 4");
extern f32 energy_shot_halo_size;
__asm__(".extern D_L07_001DD760, 4");
extern f32 angle_add(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback of the energy shot: draws its layered glow quads and advances their spin angle. */
void energy_shot_draw(u8 *moby)
{
    EnergyShotDrawVars *vars = *(EnergyShotDrawVars **)(moby + 0x68);
    vars->f10 = angle_add(vars->f10, energy_shot_glow_spin_rate * 0.017453292f);
    fx_billboard(moby + 0x10, energy_shot_glow_texture, energy_shot_glow_color, 1, energy_shot_glow_size, 0.08f, rand_angle());
    fx_billboard(moby + 0x10, energy_shot_glow_texture, energy_shot_glow_color, 1, energy_shot_glow_size, 0.08f, vars->f10 * 1.5f);
    fx_billboard(moby + 0x10, energy_shot_glow_texture, energy_shot_glow_color, 1, energy_shot_glow_size, 0.08f, angle_add(vars->f10 * 2.5f, 0.0f));
    fx_billboard(moby + 0x10, 0x31, 0x10007FFF, 1, 0.36f, 0.08f, vars->f10 * 0.5f);
    fx_billboard(moby + 0x10, 0x31, 0x10007FFF, 1, 0.36f, 0.08f, vars->f10 * -0.5f);
    fx_billboard(moby + 0x10, 0x2F, 0x507F7F7F, 1, energy_shot_halo_size, 0.08f, rand_angle());
}
/* localdecomp:end func_L07_0035E490 */
