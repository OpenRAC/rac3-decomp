#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003F32D0 */
#include "vu0.h"
extern s32 final_boss_orb_ribbon_mid_frames;
__asm__(".extern D_L20_001DF400, 4");
extern s32 final_boss_orb_ribbon_end_frames;
__asm__(".extern D_L20_001DF404, 4");
extern s32 final_boss_orb_ribbon_start_colour;
__asm__(".extern D_L20_001DF3A0, 4");
extern s32 final_boss_orb_ribbon_mid_colour;
__asm__(".extern D_L20_001DF3A4, 4");
extern s32 final_boss_orb_ribbon_end_colour;
__asm__(".extern D_L20_001DF3A8, 4");
extern s32 colour_lerp(s32, s32, f32);

typedef struct {
    vu0_v4 v[0x61];
} OrbRibbon;

typedef struct {
    u8 pad0[0x28];
    s32 unk_28;
    u8 pad2C[0x16];
    s16 frames_left;
    s32 color;
    u8 idx[4];
    u8 pad4C[4];
    OrbRibbon sub[2];
} OrbRibbonVars;

/* Advances the orb's two ribbons by one frame, moving their points and branches by their
   velocities and re-attaching each branch to its ribbon, then sets the ribbon color from the
   frames left in the strike. The frames-left counter drops once per ribbon. */
void energy_orb_ribbons_step(struct Moby *moby)
{
    OrbRibbonVars *pvars = moby->pvar;
    s32 frames_left;

    if (pvars->frames_left != 0) {
        s32 m;
        s32 j;
        s32 k;
        vu0_v4 *p;
        s32 i;

        pvars->frames_left--;
        for (m = 0; m < 23; m++) {
            vec_add_ab(&pvars->sub[0].v[4 + m], &pvars->sub[0].v[4 + m], &pvars->sub[0].v[36 + m]);
        }
        for (j = 0; j < 4.0f; j++) {
            p = pvars->sub[0].v + j + 68;
            for (k = 0; k < 3; k++) {
                vec_add_ab(p, p, p + 16);
                p += 4;
            }
        }
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&pvars->sub[0].v[64 + i] = *(vu0_q *)&pvars->sub[0].v[pvars->idx[i]];
        }
    }
    frames_left = pvars->frames_left;
    if (final_boss_orb_ribbon_mid_frames < frames_left) {
        pvars->color = colour_lerp(final_boss_orb_ribbon_mid_colour, final_boss_orb_ribbon_start_colour,
                               (f32)(frames_left - final_boss_orb_ribbon_mid_frames) / (f32)(pvars->unk_28 - final_boss_orb_ribbon_mid_frames));
    } else if (final_boss_orb_ribbon_end_frames < frames_left) {
        pvars->color = colour_lerp(final_boss_orb_ribbon_end_colour, final_boss_orb_ribbon_mid_colour,
                               (f32)(frames_left - final_boss_orb_ribbon_end_frames) / (f32)(final_boss_orb_ribbon_mid_frames - final_boss_orb_ribbon_end_frames));
    } else {
        pvars->color = 0;
    }
    if (pvars->frames_left != 0) {
        s32 m;
        s32 j;
        s32 k;
        vu0_v4 *p;
        s32 i;

        pvars->frames_left--;
        for (m = 0; m < 23; m++) {
            vec_add_ab(&pvars->sub[1].v[4 + m], &pvars->sub[1].v[4 + m], &pvars->sub[1].v[36 + m]);
        }
        for (j = 0; j < 4.0f; j++) {
            p = pvars->sub[1].v + j + 68;
            for (k = 0; k < 3; k++) {
                vec_add_ab(p, p, p + 16);
                p += 4;
            }
        }
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&pvars->sub[1].v[64 + i] = *(vu0_q *)&pvars->sub[1].v[pvars->idx[i]];
        }
    }
}
/* localdecomp:end func_L20_003F32D0 */
