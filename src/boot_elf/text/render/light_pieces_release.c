#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/light_pieces_release.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void light_pieces_release();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D11B8 */
extern void light_pieces_release_tfrags(s32, s32, s32);
extern s32 light_pieces_release_ties(s32, s32, s32);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern u8 point_light_caches[];
/* Releases the pieces listed for one point light: passes each of the three runs in its buffer to
   the matching removal routine and empties the run. */
void light_pieces_release(s32 light_index) {
    s32 buffer;
    s32 first_run;
    s32 second_run;
    s32 third_run;
    struct LightPiecesReleaseCache *cache;

    cache = (light_index * 0x30) + point_light_caches;
    buffer = (cache->buffer);
    if (buffer != 0) {
        first_run = buffer + ((cache->unk_00) * 2);
        light_pieces_release_ties(first_run, first_run + ((cache->unk_02) * 2), light_index);
        second_run = (cache->buffer) + ((cache->unk_04) * 2);
        (cache->unk_00) = 0;
        (cache->unk_02) = 0;
        light_pieces_release_shrubs(second_run, second_run + ((cache->unk_06) * 2), light_index);
        third_run = (cache->buffer) + ((cache->unk_08) * 2);
        (cache->unk_04) = 0;
        (cache->unk_06) = 0;
        light_pieces_release_tfrags(third_run, third_run + ((cache->unk_0A) * 2), light_index);
        (cache->unk_08) = 0;
        (cache->unk_0A) = 0;
    }
}
/* localdecomp:end func_003D11B8 */

extern u8 shadow_direction[8];
extern f32 shadow_basis_axis;
extern f32 D_001DA6C4;
extern volatile f32 D_001DA6C8;
extern void vec4_abs(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(s32, s32, f32);
/* localdecomp:start func_003D1280 */
__asm__(".extern D_001DA6B0, 16");
__asm__(".extern D_001DA6C0, 16");
__asm__(".extern D_001DA6C4, 16");
__asm__(".extern D_001DA6C8, 16");
extern f32 shadow_basis_axis_003D1280;
__asm__(".extern D_001DA6C0_003D1280, 4");
extern u8 shadow_scaled_direction[] __attribute__((section(".sdata")));
/* Sets up the projection axes for a shadow along a direction: keeps the direction in `shadow_direction`
   and a copy scaled by scale in `shadow_scaled_direction`, and builds in `shadow_basis_axis` a unit vector perpendicular
   to it. */
void shadow_set_light_direction(void *direction, f32 scale) {
    f32 abs_direction[4];
    *(vu0_q *)shadow_direction = *(vu0_q *)direction;
    vec4_abs(abs_direction, direction);
    vec_scale((f32 *)shadow_scaled_direction, shadow_direction, scale);
    /* Reorder the absolute components to get a vector that cannot be parallel to the direction. */
    if (abs_direction[0] < abs_direction[1]) {
        if (abs_direction[0] < abs_direction[2]) {
            shadow_basis_axis = abs_direction[0];
            D_001DA6C4 = abs_direction[2];
            D_001DA6C8 = abs_direction[1];
        } else {
            shadow_basis_axis_003D1280 = abs_direction[1];
            D_001DA6C4 = abs_direction[0];
            D_001DA6C8 = abs_direction[2];
        }
    } else if (abs_direction[1] < abs_direction[2]) {
        shadow_basis_axis = abs_direction[2];
        D_001DA6C4 = abs_direction[1];
        D_001DA6C8 = abs_direction[0];
    } else {
        shadow_basis_axis_003D1280 = abs_direction[1];
        D_001DA6C4 = abs_direction[0];
        D_001DA6C8 = abs_direction[2];
    }
    vec3_cross(&shadow_basis_axis, &shadow_basis_axis, shadow_direction);
    vec_set_length((s32)&shadow_basis_axis, (s32)&shadow_basis_axis, 1.0f);
}
/* localdecomp:end func_003D1280 */

/* localdecomp:start func_003D1390 */
void build_shadow_sphere_outline(s16 *);
void build_shadow_capsule_outline(s16 *);
/* Builds the outline of one shadow caster shape (type 0 or type 1) and returns the address of
   the next record: 0x20 bytes on for type 0, 0x30 for type 1. */
char *shadow_shape_build(s16 *shape) {
    char *next = (char *)shape;
    if (*shape == 0) { build_shadow_sphere_outline(shape); next += 0x20; }
    else if (*shape == 1) { build_shadow_capsule_outline(shape); next += 0x30; }
    return next;
}
/* localdecomp:end func_003D1390 */
