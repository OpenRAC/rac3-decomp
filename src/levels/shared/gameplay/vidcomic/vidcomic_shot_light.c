#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_003A0C88 */
extern s32 vidcomic_l31_shot_light_period;
__asm__(".extern D_L31_001DE734, 4");
extern s32 vidcomic_spawner_frame_counter __attribute__((section(".data")));
extern f32 vidcomic_l31_shot_light_size;
__asm__(".extern D_L31_001DE738, 4");
extern f32 D_L31_001DE73C;
__asm__(".extern D_L31_001DE73C, 4");
extern f32 fast_cos(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);

/* Keeps the light that travels with a shot at its position, pulsing its color between two of the
   shot's colors. */
void vidcomic_shot_light(struct Moby *moby) {
    struct VidcomicShotVars *vars = moby->pvar;
    f32 wave = fast_cos((f32)(vidcomic_spawner_frame_counter % vidcomic_l31_shot_light_period) * 6.2831855f / (f32)vidcomic_l31_shot_light_period);
    s32 color = colour_lerp(wave * 0.5f + 0.5f, vars->color_a0, vars->color_b0);
    vidcomic_light_update(&moby->position, &vars->light_handle, color, vidcomic_l31_shot_light_size, D_L31_001DE73C);
}
/* localdecomp:end func_L31_003A0C88 */
