#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/light_pieces_release.h"
#include "structs/frontbin_records.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void light_pieces_release();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D0E00 */
extern void light_pieces_release_tfrags(s32, s32, s32);
extern s32 light_pieces_release_ties(s32, s32, s32);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern u8 point_light_piece_lists[];
/* Calls the removal routine of each kind on a point light's three piece lists, then empties the
   lists. Does nothing without a buffer. */
void light_pieces_release(s32 light_index) {
    s32 buffer;
    s32 first_list;
    s32 second_list;
    s32 third_list;
    struct LightPiecesReleaseLists *lists;

    lists = (light_index * 0x30) + point_light_piece_lists;
    buffer = (lists->buffer);
    if (buffer != 0) {
        first_list = buffer + ((lists->unk_00) * 2);
        light_pieces_release_ties(first_list, first_list + ((lists->unk_02) * 2), light_index);
        second_list = (lists->buffer) + ((lists->unk_04) * 2);
        (lists->unk_00) = 0;
        (lists->unk_02) = 0;
        light_pieces_release_shrubs(second_list, second_list + ((lists->unk_06) * 2), light_index);
        third_list = (lists->buffer) + ((lists->unk_08) * 2);
        (lists->unk_04) = 0;
        (lists->unk_06) = 0;
        light_pieces_release_tfrags(third_list, third_list + ((lists->unk_0A) * 2), light_index);
        (lists->unk_08) = 0;
        (lists->unk_0A) = 0;
    }
}
/* localdecomp:end func_003D0E00 */

extern u8 shadow_light_dir[8];
extern f32 shadow_light_side;
extern f32 shadow_light_side_y;
extern volatile f32 shadow_light_side_z;
extern void vec4_abs(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(s32, s32, f32);
/* localdecomp:start func_003D0EC8 */
/* from boot_elf's twin `shadow_set_light_direction` (names through config/frontend_pairs.tsv) */
__asm__(".extern D_001DA6B0, 16");
__asm__(".extern D_001DA6C0, 16");
__asm__(".extern D_001DA6C4, 16");
__asm__(".extern D_001DA6C8, 16");
extern f32 shadow_light_side_003D0EC8;
__asm__(".extern D_001DA6C0_003D0EC8, 4");
extern u8 shadow_light_extrude[] __attribute__((section(".sdata")));
/* Stores direction and direction times length, and builds a unit vector at right angles to it in
   `shadow_light_side` by reordering components so the smallest comes first and taking a cross product. */
void shadow_set_light_direction(void *direction, f32 length) {
    f32 v[4];
    *(vu0_q *)shadow_light_dir = *(vu0_q *)direction;
    vec4_abs(v, direction);
    vec_scale((f32 *)shadow_light_extrude, shadow_light_dir, length);
    if (v[0] < v[1]) {
        if (v[0] < v[2]) {
            shadow_light_side = v[0];
            shadow_light_side_y = v[2];
            shadow_light_side_z = v[1];
        } else {
            shadow_light_side_003D0EC8 = v[1];
            shadow_light_side_y = v[0];
            shadow_light_side_z = v[2];
        }
    } else if (v[1] < v[2]) {
        shadow_light_side = v[2];
        shadow_light_side_y = v[1];
        shadow_light_side_z = v[0];
    } else {
        shadow_light_side_003D0EC8 = v[1];
        shadow_light_side_y = v[0];
        shadow_light_side_z = v[2];
    }
    vec3_cross(&shadow_light_side, &shadow_light_side, shadow_light_dir);
    vec_set_length((s32)&shadow_light_side, (s32)&shadow_light_side, 1.0f);
}
/* localdecomp:end func_003D0EC8 */

/* localdecomp:start func_003D0FD8 */
void build_shadow_sphere_outline(s16 *);
void build_shadow_capsule_outline(s16 *);
/* Processes one shadow shape record of type 0 or 1 with the matching routine and returns the
   address after it (0x20 or 0x30 bytes on). */
char *shadow_shape_build(s16 *shape) {
    char *next = (char *)shape;
    if (*shape == 0) { build_shadow_sphere_outline(shape); next += 0x20; }
    else if (*shape == 1) { build_shadow_capsule_outline(shape); next += 0x30; }
    return next;
}
/* localdecomp:end func_003D0FD8 */
