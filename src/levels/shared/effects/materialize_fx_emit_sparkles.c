#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L01_003E2BD8 */
#include "vu0.h"
extern f32 materialize_fx_color1_start;
__asm__(".extern D_L01_001DF5AC, 4");
extern f32 materialize_fx_color1_peak;
__asm__(".extern D_L01_001DF5B0, 4");
extern f32 materialize_fx_color1_end;
__asm__(".extern D_L01_001DF5B4, 4");
extern f32 materialize_fx_color2_start;
__asm__(".extern D_L01_001DF5B8, 4");
extern f32 materialize_fx_color2_end;
__asm__(".extern D_L01_001DF5BC, 4");
extern s32 materialize_fx_color1_peak_rgba;
__asm__(".extern D_L01_001DF5C0, 4");
extern s32 materialize_fx_color1_edge_rgba;
__asm__(".extern D_L01_001DF5C4, 4");
extern s32 materialize_fx_color2_late_rgba;
__asm__(".extern D_L01_001DF5C8, 4");
extern s32 materialize_fx_color2_early_rgba;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} MaterializeFxEmitSparklesVarsView;

typedef struct {
    /* 0x00 */ u8 pad_00[0xA0];
    /* 0xA0 */ vu0_q velocity;
} MaterializeFxEmitSparklesVarsViewUnk1C;


__asm__(".extern D_L01_001DF5CC, 4");
/* Picks this frame's two sparkle colors from the effect's state and progress (color pulses
   inside fixed progress windows) and, unless both are zero, spawns sparkles on the target and
   every extra moby. */
void materialize_fx_emit_sparkles(struct Moby *moby, struct MaterializeFxRecord *vars)
{
    extern s32 colour_lerp(s32, s32, f32);
    extern s32 materialize_fx_sparkle_moby(u8 *, struct MaterializeFxRecord *, vu0_q *, s32, s32);
    s32 color1, color2, i;
    vu0_q velocity;
    switch (moby->state) {
    case 2:
        if (vars->unk_08 < materialize_fx_color1_start || materialize_fx_color1_end < vars->unk_08) {
            color1 = 0;
        } else {
            if (vars->unk_08 < materialize_fx_color1_peak)
                color1 = colour_lerp(materialize_fx_color1_edge_rgba, materialize_fx_color1_peak_rgba,
                    (vars->unk_08 - materialize_fx_color1_start) / (materialize_fx_color1_peak - materialize_fx_color1_start));
            else
                color1 = colour_lerp(materialize_fx_color1_peak_rgba, materialize_fx_color1_edge_rgba,
                    (vars->unk_08 - materialize_fx_color1_peak) / (materialize_fx_color1_end - materialize_fx_color1_peak));
        }
        if (vars->unk_08 < materialize_fx_color2_start || materialize_fx_color2_end < vars->unk_08) {
            color2 = 0;
        } else {
            color2 = colour_lerp(materialize_fx_color2_early_rgba, materialize_fx_color2_late_rgba,
                (vars->unk_08 - materialize_fx_color2_start) / (materialize_fx_color2_end - materialize_fx_color2_start));
        }
        break;
    case 3:
        color1 = 0;
        color2 = colour_lerp(materialize_fx_color2_late_rgba, materialize_fx_color2_early_rgba, vars->unk_08);
        break;
    default:
        return;
    }
    if (color1 == 0 && color2 == 0) return;
    if ((moby->parent->mode_flags & 0x20) &&
        ((MaterializeFxEmitSparklesVarsView *)moby->pvar)->unk_1C) {
        velocity = ((MaterializeFxEmitSparklesVarsViewUnk1C *)((MaterializeFxEmitSparklesVarsView *)moby->pvar)->unk_1C)->velocity;
    } else {
        qzero(&velocity);
    }
    materialize_fx_sparkle_moby((u8 *)moby->parent, vars, &velocity, color1, color2);
    for (i = 0; i < vars->unk_0C; i++) {
        materialize_fx_sparkle_moby(((u8 **)vars)[i + 8], vars, &velocity, color1, color2);
    }
}
/* localdecomp:end func_L01_003E2BD8 */
