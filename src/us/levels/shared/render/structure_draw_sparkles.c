#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/render_types.h"

/* localdecomp:start func_L40_00424050 */
#include "vu0.h"
extern s32 moby_has_attachment(struct Moby *);
extern s32 moby_is_class_1f1e(struct Moby *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern u8 *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, u8 *, f32);
extern StructureDrawSparklesStructureSparkleColours structure_sparkle_colours_us[];
extern s32 frame_counter_l40_us;
extern f32 structure_sparkle_size_us;
extern f32 structure_sparkle_size_step_us;
extern s32 D_L40_002478C8;
extern s32 D_L40_002478CC;
__asm__(".extern D_L40_002478C0, 4");
__asm__(".extern D_L40_002478C4, 4");
__asm__(".extern D_L40_002478C8, 4");
__asm__(".extern D_L40_002478CC, 4");

/* Draw callback for the four rotating sparkles around a structure (a family of classes such as
   0x1F1E, or one with an attachment, picks the colour row in `structure_sparkle_colours` from
   pVar +0x7C or +0x80): like ammo_pickup_draw_sparkles, but the centre is the attached glow's
   position (pVar +0x78) or 0.75 along the moby's up axis. @param moby the structure */
void structure_draw_sparkles_us(struct Moby *a0) {
    struct PickupVars *p = a0->pvar;
    vu0_v4 v;
    vu0_v4 w;
    s32 i;
    s32 x;
    s32 a;
    f32 d;
    StructureDrawSparklesStructureSparkleColours *tbl;

    if (moby_has_attachment(a0)) {
        tbl = &structure_sparkle_colours_us[p->weapon_id_7C];
    } else {
        if (!moby_is_class_1f1e(a0)) {
            return;
        }
        tbl = &structure_sparkle_colours_us[p->weapon_id_80];
    }
    if (&p->held_model->bsphere != 0) {
        vec_scale_us(&v, &p->held_model->bsphere, 0.0009765625f);
    } else {
        w = a0->matrix[2];
        vec_set_length_us(&w, &w, 0.75f);
        vec_add_ba(&v, &a0->position, &w);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        x = (frame_counter_l40_us + i * 0x14) & 0xFF;
        d = 0.5f - (f32)(0xFF - x) / 255.0f;
        d = fabs_asm(d);
        col = colour_lerp_us(d, tbl->a, tbl->b);
        a = (u8)frame_counter_l40_us;
        if (i & 2) {
            a = a << 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        particle_spawn_still_mp(&v, col, a, D_L40_002478CC, D_L40_002478C8, 2, 0, 0,
                          (structure_sparkle_size_us + (f32)i * structure_sparkle_size_step_us) * (a0->scale / a0->pclass->scale));
    }
}
/* localdecomp:end func_L40_00424050 */
