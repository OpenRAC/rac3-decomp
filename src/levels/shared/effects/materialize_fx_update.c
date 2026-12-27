#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/materialize_fx_update.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003E1F68 */
#include "common.h"

extern f32 D_L01_001DF590_003E1F68;
__asm__(".extern D_L01_001DF590_003E1F68, 4");
extern f32 materialize_fx_fade_in_step;
__asm__(".extern D_L01_001DF594, 4");
extern f32 materialize_fx_die_down_step;
__asm__(".extern D_L01_001DF598, 4");
extern f32 materialize_fx_opacity_start;
__asm__(".extern D_L01_001DF59C, 4");
extern f32 materialize_fx_opacity_end;
__asm__(".extern D_L01_001DF5A0, 4");


typedef struct MaterializeFxVars {
    s32 unk_00;
    s32 unk_04;
    f32 progress;
    s32 extra_count;
    u8 unk_10[0x10];
    struct Moby *extras[4];
} MaterializeFxVars;

extern void materialize_fx_measure_target(struct Moby *, MaterializeFxVars *);
extern void materialize_fx_emit_sparkles(struct Moby *, MaterializeFxVars *);
extern void materialize_fx_draw_glow(u8 *);
extern void draw_callback3_add(void *, void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove(struct Moby *);

/* Update of the effect that probably materializes a moby. State 1 shows a growing glow, state 2
   adds sparkles and fades the target and its extra mobys in, and state 3 lets the sparkles die
   down before removing the effect. */
void materialize_fx_update(struct Moby *moby) {
    MaterializeFxVars *vars = moby->pvar;
    s32 i;
    s32 opacity;
    f32 progress;

    switch (moby->state) {
    case 1:
        vars->progress += D_L01_001DF590_003E1F68;
        if (!(vars->progress >= 1.0f)) {
            materialize_fx_measure_target(moby, vars);
            draw_callback3_add(materialize_fx_draw_glow, moby);
            return;
        }
        vars->progress = 0.0f;
        moby_set_state(moby, 2, -1);
    case 2:
        vars->progress += materialize_fx_fade_in_step;
        if (vars->progress >= 1.0f) {
            moby->parent->opacity = 0x80;
            for (i = 0; i < vars->extra_count; i++) {
                vars->extras[i]->opacity = 0x80;
            }
            vars->progress = 0.0f;
            moby_set_state(moby, 3, -1);
            goto state3;
        }
        materialize_fx_emit_sparkles(moby, vars);
        progress = vars->progress;
        if (progress <= materialize_fx_opacity_start) {
            opacity = 0;
        } else if (materialize_fx_opacity_end <= progress) {
            opacity = 0x80;
        } else {
            opacity = (progress - materialize_fx_opacity_start) / (materialize_fx_opacity_end - materialize_fx_opacity_start) * 128.0f;
        }
        if (opacity >= 2) {
            moby->parent->mode_flags &= ~1;
            moby->parent->in_view = 1;
            moby->parent->opacity = opacity;
            for (i = 0; i < vars->extra_count; i++) {
                vars->extras[i]->mode_flags &= ~1;
                vars->extras[i]->in_view = 1;
                vars->extras[i]->opacity = opacity;
            }
        }
        draw_callback3_add(materialize_fx_draw_glow, moby);
        return;
    case 3:
    state3:
        vars->progress += materialize_fx_die_down_step;
        if (vars->progress >= 1.0f) {
            moby_remove(moby);
        } else {
            materialize_fx_emit_sparkles(moby, vars);
        }
        return;
    }
}
/* localdecomp:end func_L01_003E1F68 */
