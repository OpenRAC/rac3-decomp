#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_20.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00563E40 */
#include "vu0.h"

/* Draws the shield's five arcs, the multiplayer copy of `shield_arcs_draw` (shield_arcs_draw).
 * Each live arc keeps the spacing of its ten points but is re-anchored at the shield's centre, its
 * alpha is `shield_arc_max_alpha_mp` times frames left over life, and it is drawn as a closed loop through
 * `fx_loop_strip`, in the `shield_arc_color_class_1192_mp` colour for object class 0x1192.
 * The head point is copied through an inline helper, as in the sibling `shield_update_mp`
 * (L39_00563370.c): the copy gets its own row address, so the head store has its own 0xA0
 * product and the .w store reuses that address. The callee is declared in the order the matched
 * caller `final_boss_draw_rings` uses (floats before the colours); under the EABI the int and float
 * arguments take the same registers in either order. */
__asm__(".extern D_L39_0024B544, 4");
__asm__(".extern D_L39_0024B4F8, 4");
__asm__(".extern D_L39_0024B4FC, 4");
extern vu0_v4 shield_arc_points[][10];
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern f32 shield_arc_alpha_scale;
extern f32 shield_arc_max_alpha_mp;
extern s32 shield_arc_color_mp;
extern s32 shield_arc_color_class_1192_mp;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 center;
} ShieldArcsDrawVarsView;


/* Copies the vector at v to d. */
static __inline__ void vcopy_00563E40(vu0_v4 *dst, vu0_v4 *src)
{
    *dst = *src;
}

/* Draws the electric arcs on a shield. */
void shield_arcs_draw_mp(struct Moby *moby)
{
    extern void fx_loop_strip(void *, s32, s32, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 center;
    vu0_v4 offsets[10];
    s32 i;
    s32 j;
    s32 k;
    s32 alpha;
    s32 color;

    center = ((ShieldArcsDrawVarsView *)moby->pvar)->center;
    for (i = 0; i < 5; i++) {
        if (shield_arc_frames_left[i] != 0) {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&offsets[j], &shield_arc_points[i][j], &shield_arc_points[i][j - 1]);
            }
            vcopy_00563E40(&shield_arc_points[i][0], &center);
            shield_arc_points[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_add_ab(&shield_arc_points[i][j], &shield_arc_points[i][j - 1], &offsets[j]);
                shield_arc_points[i][j].w = 0.04f;
            }
            if (shield_arc_frames_left[i] > 0) {
                shield_arc_alphas[i] = shield_arc_max_alpha_mp * ((f32)shield_arc_frames_left[i] / (f32)shield_arc_lifetimes[i]);
            } else {
                shield_arc_alphas[i] = 0;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (shield_arc_frames_left[k] != 0) {
            alpha = shield_arc_alphas[k];
            alpha = (s32)((f32)alpha * shield_arc_alpha_scale) << 24;
            color = shield_arc_color_mp;
            if (moby->oclass == 0x1192) {
                color = shield_arc_color_class_1192_mp;
            }
            fx_loop_strip(shield_arc_points[k], 0x17, 0xE, 0xA, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
/* localdecomp:end func_L39_00563E40 */
