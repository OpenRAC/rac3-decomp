#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L30_0034C040 */
extern s32 D_L30_001DD49C_0034C040;
extern s32 frame_counter;
extern f32 D_L30_001DD4A0_0034C040, D_L30_001DD4A4;
__asm__(".extern D_L30_001DD49C_0034C040, 4");
__asm__(".extern D_L30_001DD4A0_0034C040, 4");
__asm__(".extern D_L30_001DD4A4, 4");
/* Pulses the shot's light color between its two colors and keeps the light at the shot. */
void vidcomic_shot_light_update(struct Moby *moby) {
    extern f32 fast_cos(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void vidcomic_light_update(void *, void *, s32, f32, f32);
    struct VidcomicShot3Vars *pvars = moby->pvar;
    f32 wave;
    s32 color;
    wave = fast_cos((f32)(frame_counter % D_L30_001DD49C_0034C040) * 6.283185482f
                         / (f32)D_L30_001DD49C_0034C040);
    color = colour_lerp(pvars->unk_20, pvars->unk_24, wave * 0.5f + 0.5f);
    vidcomic_light_update(&moby->position, &pvars->light_handle, color, D_L30_001DD4A0_0034C040, D_L30_001DD4A4);
}
/* localdecomp:end func_L30_0034C040 */
