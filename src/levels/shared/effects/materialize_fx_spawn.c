#include "common.h"

/* localdecomp:start func_L01_003E21C8 */
typedef int s128_3E0480 __attribute__((mode(TI)));

typedef struct M_003E0480 {
    u8 p0[0x10];
    s128_3E0480 position;
    u8 p20[0x10];
    u8 x30;
    u8 x31;
    u8 p32[2];
    u16 mode_flags;
    u8 p36[0x68 - 0x36];
    void *pvars;
    u8 p6C[0xB8 - 0x6C];
    struct M_003E0480 *target;
    u8 pBC[4];
    u8 xC0[0x30];
    s128_3E0480 rotation;
} M_003E0480;

typedef struct {
    s32 saved_flags;
    s32 saved_color;
    s32 progress;
    s32 extra_count;
    u8 p10[0x10];
    M_003E0480 *extras[4];
    s32 extra_flags[4];
    s32 extra_colors[4];
} V_003E0480;

extern M_003E0480 *func_003C24B0(s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_004450F0(M_003E0480 *, s32, s32);
extern s32 func_L01_0044E7D8(M_003E0480 *);
extern void func_0038D308(void *, void *);
extern M_003E0480 **func_L01_00448FB8(M_003E0480 *);
extern void func_L01_003E2418(M_003E0480 *, V_003E0480 *);

/* Places a moby at position and rotation and spawns the effect (class 0x1E29) that fades it in,
   hiding it and up to 4 extra mobys (the ones listed, topped up with its own attached ones)
   until then. Returns 1, or 0 when no effect could be spawned, in which case the moby is simply
   placed and shown. */
s32 func_L01_003E21C8(M_003E0480 *target, s128_3E0480 *position, s128_3E0480 *rotation, M_003E0480 **extras, s32 extra_count) {
    M_003E0480 *effect;
    V_003E0480 *vars;
    M_003E0480 *extra;
    M_003E0480 **attached;
    s32 i;
    s32 j;

    effect = func_003C24B0(7721, 128);
    if (effect != 0) {
        vars = effect->pvars;
        func_0038CB78(vars, 0, 80);
        vars->progress = 0;
        func_L01_004450F0(effect, 1, -1);
        effect->target = target;
        effect->x30 = 255;
        effect->position = *position;
        vars->saved_flags = target->mode_flags;
        vars->saved_color = func_L01_0044E7D8(target);
        target->position = *position;
        target->rotation = *rotation;
        func_0038D308(target->xC0, &target->rotation);
        if (extra_count >= 5) {
            extra_count = 4;
        }
        target->x31 = 0;
        target->mode_flags |= 1;
        vars->extra_count = extra_count;
        for (i = 0; i < extra_count; i++) {
            extra = extras[i];
            vars->extras[i] = extra;
            vars->extra_flags[i] = extra->mode_flags;
            vars->extra_colors[i] = func_L01_0044E7D8(extra);
            extra->x31 = 0;
            extra->mode_flags |= 1;
        }
        if (vars->extra_count < 4) {
            attached = func_L01_00448FB8(target);
            if (attached != 0) {
                for (j = 0; j < 4; j++) {
                    if (attached[j] != 0) {
                        extra = attached[j];
                        vars->extras[vars->extra_count] = extra;
                        vars->extra_flags[vars->extra_count] = extra->mode_flags;
                        vars->extra_colors[vars->extra_count] = func_L01_0044E7D8(extra);
                        extra->x31 = 0;
                        extra->mode_flags |= 1;
                        if (++vars->extra_count == 4) {
                            break;
                        }
                    }
                }
            }
        }
        func_L01_003E2418(effect, vars);
        return 1;
    }
    target->position = *position;
    target->rotation = *rotation;
    func_0038D308(target->xC0, &target->rotation);
    target->x31 = 1;
    target->mode_flags &= ~1;
    return 0;
}
/* localdecomp:end func_L01_003E21C8 */

/* localdecomp:start func_L01_003E2418 */
#include "vu0.h"
typedef struct { f32 x, y, z, radius; f32 x2, y2, z2, kind; } Bound_003E2418;
/* Measures the target moby from its collision spheres and capsules: stores the largest vertical
   distance from its position (including radius) at pvars+0x10 and an approximate horizontal
   radius at pvars+0x14. */
void func_L01_003E2418(M_003E0480 *effect, V_003E0480 *vars) {
    extern s32 func_003C2B88(M_003E0480 *, s32);
    extern f32 func_L01_0040E570(void *, void *);
    vu0_v4 center;
    Bound_003E2418 *shape;
    s32 count;
    f32 max_height, max_radius_sq, extent, shape_radius;
    s32 left;
    *(f32 *)((u8 *)vars + 0x10) = 0.5f;
    *(f32 *)((u8 *)vars + 0x14) = 0.5f;
    count = func_003C2B88(effect->target, 0);
    if (count == 0) return;
    center = *(vu0_v4 *)&effect->target->position;
    /* func_003C2B88 left the shapes at the start of the scratchpad; kind 0 is a sphere,
       otherwise a second end point follows. */
    shape = (Bound_003E2418 *)0x70000000;
    max_radius_sq = 0.010000000707805f;
    max_height = 0.1f;
    if (count > 0) {
    left = count;
    do {
        if (shape->kind == 0.0f) {
            extent = func_L01_0040E570((void *)shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        } else {
            extent = func_L01_0040E570((void *)shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
            extent = func_L01_0040E570((u8 *)shape + 0x10, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z2 - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        }
        shape++;
    } while (--left);
    }
    *(f32 *)((u8 *)vars + 0x10) = max_height;
    *(f32 *)((u8 *)vars + 0x14) = sqrt_asm(max_radius_sq);
}
/* localdecomp:end func_L01_003E2418 */
