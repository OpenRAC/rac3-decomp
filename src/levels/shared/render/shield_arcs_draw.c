#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/weapon.h"


/* localdecomp:start func_L01_00342640 */
#include "vu0.h"

/* Draws the shield's five arcs (config/names.tsv: shield_arcs_draw; the multiplayer copy is
 * `shield_arcs_draw_mp`). Each live arc keeps the spacing of its ten points but is re-anchored at the
 * shield's centre, its alpha is `shield_arc_alpha` times frames left over life, and it is drawn as a
 * closed loop through `fx_loop_strip` with the kind and colour of the current level's entry in
 * `weapon_table_l01`.
 * The head point is copied through an inline helper, so its store has its own 0xA0 product and
 * the .w store reuses that row address. The callee is declared in the order the matched caller
 * `final_boss_draw_rings` uses (floats before the colours); under the EABI the int and float arguments
 * take the same registers in either order. */
extern vu0_v4 shield_arc_points[][10];
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern f32 shield_arc_alpha;
__asm__(".extern D_L01_001DD290, 4");
extern f32 shield_arc_alpha_scale;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 origin;
} ShieldArcsDrawVars;

static __inline__ void vcopy_00342640(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}

/* Draws the electric arcs on a shield. */
void shield_arcs_draw(struct Moby *self) {
    extern void fx_loop_strip(void *, s32, s32, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 origin;
    vu0_v4 delta[10];
    s32 i, j, k, level, kind;
    s32 alpha;
    u32 color;

    origin = ((ShieldArcsDrawVars *)self->pvar)->origin;
    for (i = 0; i < 5; i++) {
        if (shield_arc_frames_left[i]) {
            for (j = 1; j < 10; j++)
                vec_sub_ab(&delta[j], &shield_arc_points[i][j], &shield_arc_points[i][j - 1]);
            vcopy_00342640(&shield_arc_points[i][0], &origin);
            shield_arc_points[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_add_ab(&shield_arc_points[i][j], &shield_arc_points[i][j - 1], &delta[j]);
                shield_arc_points[i][j].w = 0.04f;
            }
            if (shield_arc_frames_left[i] > 0)
                shield_arc_alphas[i] = (s32)(shield_arc_alpha * ((f32)shield_arc_frames_left[i] / (f32)shield_arc_lifetimes[i]));
            else
                shield_arc_alphas[i] = 0;
        }
    }
    level = (item_weapon_rows[0x16] + weapon_table_l01)->level;
    kind = 23;
    if ((u32)(level - 2) < 2) kind = 15;
    else if (level >= 4) kind = 48;
    for (k = 0; k < 5; k++) {
        if (shield_arc_frames_left[k]) {
            alpha = shield_arc_alphas[k];
            alpha = (s32)((f32)alpha * shield_arc_alpha_scale) << 24;
            color = 0x7F7F7F;
            if (level < 4) {
                color = 0x7F4040;
                if (level != 3) {
                    color = 0x606020;
                    if (level != 2) color = level == 1 ? 0x2040DF : 0x205080;
                }
            }
            fx_loop_strip(shield_arc_points[k], kind, 14, 10, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
/* localdecomp:end func_L01_00342640 */
