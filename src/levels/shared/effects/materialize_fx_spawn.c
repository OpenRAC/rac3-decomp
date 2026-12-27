#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_003E21C8 */
typedef int s128_3E0480 __attribute__((mode(TI)));

typedef struct IceAllocMoby {
    u8 unk_00[0x10];
    s128_3E0480 position;
    u8 unk_20[0x10];
    u8 unk_30;
    u8 unk_31;
    u8 unk_32[2];
    u16 mode_flags;
    u8 unk_36[0x68 - 0x36];
    void *pvars;
    u8 unk_6C[0xB8 - 0x6C];
    struct IceAllocMoby *target;
    u8 unk_BC[4];
    u8 unk_C0[0x30];
    s128_3E0480 rotation;
} IceAllocMoby;

typedef struct {
    s32 saved_flags;
    s32 saved_color;
    s32 progress;
    s32 extra_count;
    f32 max_height;
    f32 unk_14;
    u8 pad_18[0x8];
    IceAllocMoby *extras[4];
    s32 extra_flags[4];
    s32 extra_colors[4];
} MaterializeSpawnVars;

extern IceAllocMoby *moby_spawn(s32, s32);
extern void fill_words(void *, s32, s32);
extern void moby_set_state(IceAllocMoby *, s32, s32);
extern s32 moby_get_colour_packed(IceAllocMoby *);
extern void mat3_from_euler_vu0(void *, void *);
extern IceAllocMoby **moby_linked_moby_ref(IceAllocMoby *);
extern void materialize_fx_measure_target(IceAllocMoby *, MaterializeSpawnVars *);

/* Places a moby at position and rotation and spawns the effect (class 0x1E29) that fades it in,
   hiding it and up to 4 extra mobys (the ones listed, topped up with its own attached ones)
   until then. Returns 1, or 0 when no effect could be spawned, in which case the moby is simply
   placed and shown. */
s32 materialize_fx_spawn(IceAllocMoby *target, s128_3E0480 *position, s128_3E0480 *rotation, IceAllocMoby **extras, s32 extra_count) {
    IceAllocMoby *effect;
    MaterializeSpawnVars *vars;
    IceAllocMoby *extra;
    IceAllocMoby **attached;
    s32 i;
    s32 j;

    effect = moby_spawn(7721, 128);
    if (effect != 0) {
        vars = effect->pvars;
        fill_words(vars, 0, 80);
        vars->progress = 0;
        moby_set_state(effect, 1, -1);
        effect->target = target;
        effect->unk_30 = 255;
        effect->position = *position;
        vars->saved_flags = target->mode_flags;
        vars->saved_color = moby_get_colour_packed(target);
        target->position = *position;
        target->rotation = *rotation;
        mat3_from_euler_vu0(target->unk_C0, &target->rotation);
        if (extra_count >= 5) {
            extra_count = 4;
        }
        target->unk_31 = 0;
        target->mode_flags |= 1;
        vars->extra_count = extra_count;
        for (i = 0; i < extra_count; i++) {
            extra = extras[i];
            vars->extras[i] = extra;
            vars->extra_flags[i] = extra->mode_flags;
            vars->extra_colors[i] = moby_get_colour_packed(extra);
            extra->unk_31 = 0;
            extra->mode_flags |= 1;
        }
        if (vars->extra_count < 4) {
            attached = moby_linked_moby_ref(target);
            if (attached != 0) {
                for (j = 0; j < 4; j++) {
                    if (attached[j] != 0) {
                        extra = attached[j];
                        vars->extras[vars->extra_count] = extra;
                        vars->extra_flags[vars->extra_count] = extra->mode_flags;
                        vars->extra_colors[vars->extra_count] = moby_get_colour_packed(extra);
                        extra->unk_31 = 0;
                        extra->mode_flags |= 1;
                        if (++vars->extra_count == 4) {
                            break;
                        }
                    }
                }
            }
        }
        materialize_fx_measure_target(effect, vars);
        return 1;
    }
    target->position = *position;
    target->rotation = *rotation;
    mat3_from_euler_vu0(target->unk_C0, &target->rotation);
    target->unk_31 = 1;
    target->mode_flags &= ~1;
    return 0;
}
/* localdecomp:end func_L01_003E21C8 */

/* localdecomp:start func_L01_003E2418 */
#include "vu0.h"
/* Measures the target moby from its collision spheres and capsules: stores the largest vertical
   distance from its position (including radius) at pvars+0x10 and an approximate horizontal
   radius at pvars+0x14. */
void materialize_fx_measure_target(IceAllocMoby *effect, MaterializeSpawnVars *vars) {
    extern s32 moby_shadow_shapes_build_to(IceAllocMoby *, s32);
    extern f32 dist2_xy(void *, void *);
    vu0_v4 center;
    MaterializeShapeBound *shape;
    s32 count;
    f32 max_height, max_radius_sq, extent, shape_radius;
    s32 left;
    vars->max_height = 0.5f;
    vars->unk_14 = 0.5f;
    count = moby_shadow_shapes_build_to(effect->target, 0);
    if (count == 0) return;
    center = *(vu0_v4 *)&effect->target->position;
    /* `moby_shadow_shapes_build_to` left the shapes at the start of the scratchpad; kind 0 is a sphere,
       otherwise a second end point follows. */
    shape = (MaterializeShapeBound *)0x70000000;
    max_radius_sq = 0.010000000707805f;
    max_height = 0.1f;
    if (count > 0) {
    left = count;
    do {
        if (shape->kind == 0.0f) {
            extent = dist2_xy(shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        } else {
            extent = dist2_xy(shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
            extent = dist2_xy(&shape->x2, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z2 - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        }
        shape++;
    } while (--left);
    }
    vars->max_height = max_height;
    vars->unk_14 = sqrt_asm(max_radius_sq);
}
/* localdecomp:end func_L01_003E2418 */
