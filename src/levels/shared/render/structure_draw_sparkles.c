#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/render_types.h"

/* localdecomp:start func_L40_00424920 */
#include "vu0.h"
extern s32 moby_has_attachment(struct Moby *);
extern s32 moby_is_class_1f1e(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(f32, s32, s32);
extern u8 *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, u8 *, f32);
extern StructureDrawSparklesStructureSparkleColours structure_sparkle_colours[];
extern s32 frame_counter;
extern f32 structure_sparkle_size;
extern f32 structure_sparkle_size_step;
extern s32 D_L40_00247748;
extern s32 D_L40_0024774C;
__asm__(".extern D_L40_00247740, 4");
__asm__(".extern D_L40_00247744, 4");
__asm__(".extern D_L40_00247748, 4");
__asm__(".extern D_L40_0024774C, 4");

/*
 * Draw callback for the four rotating sparkles around a structure (a family of classes such as
 * 0x1F1E, or one with an attachment, picks the colour row in `structure_sparkle_colours` from pVar
 * +0x7C or +0x80): like ammo_pickup_draw_sparkles, but the centre is the attached glow's position
 * (pVar +0x78) or 0.75 along the moby's up axis.
 * @param moby the structure.
 */
void structure_draw_sparkles(struct Moby *moby) {
    struct PickupVars *vars = moby->pvar;
    vu0_v4 centre;
    vu0_v4 offset;
    s32 i;
    s32 x;
    s32 a;
    f32 d;
    StructureDrawSparklesStructureSparkleColours *colour_row;

    if (moby_has_attachment(moby)) {
        colour_row = &structure_sparkle_colours[vars->weapon_id_7C];
    } else {
        if (!moby_is_class_1f1e(moby)) {
            return;
        }
        colour_row = &structure_sparkle_colours[vars->weapon_id_80];
    }
    if (&vars->held_model->bsphere != 0) {
        vec_scale(&centre, &vars->held_model->bsphere, 0.0009765625f);
    } else {
        offset = moby->matrix[2];
        vec_set_length(&offset, &offset, 0.75f);
        vec_add_ba(&centre, &moby->position, &offset);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        x = (frame_counter + i * 0x14) & 0xFF;
        d = 0.5f - (f32)(0xD4 - (x * 5 + 2) / 6) / 212.0f;
        d = fabs_asm(d);
        col = colour_lerp(d, colour_row->a, colour_row->b);
        a = (u8)frame_counter;
        if (i & 2) {
            a = a << 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        particle_spawn_still_mp(&centre, col, a, D_L40_0024774C, D_L40_00247748, 2, 0, 0,
                          (structure_sparkle_size + (f32)i * structure_sparkle_size_step) * (moby->scale / moby->pclass->scale));
    }
}
/* localdecomp:end func_L40_00424920 */
