#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/light_pieces_release.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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
    void *lists;

    lists = (light_index * 0x30) + point_light_piece_lists;
    buffer = (*(s32 *)((u8 *)lists + 0xC));
    if (buffer != 0) {
        first_list = buffer + ((*(s16 *)((u8 *)lists + 0)) * 2);
        light_pieces_release_ties(first_list, first_list + ((*(s16 *)((u8 *)lists + 2)) * 2), light_index);
        second_list = (*(s32 *)((u8 *)lists + 0xC)) + ((*(s16 *)((u8 *)lists + 4)) * 2);
        (*(s16 *)((u8 *)lists + 0)) = 0;
        (*(s16 *)((u8 *)lists + 2)) = 0;
        light_pieces_release_shrubs(second_list, second_list + ((*(s16 *)((u8 *)lists + 6)) * 2), light_index);
        third_list = (*(s32 *)((u8 *)lists + 0xC)) + ((*(s16 *)((u8 *)lists + 8)) * 2);
        (*(s16 *)((u8 *)lists + 4)) = 0;
        (*(s16 *)((u8 *)lists + 6)) = 0;
        light_pieces_release_tfrags(third_list, third_list + ((*(s16 *)((u8 *)lists + 0xA)) * 2), light_index);
        (*(s16 *)((u8 *)lists + 8)) = 0;
        (*(s16 *)((u8 *)lists + 0xA)) = 0;
    }
}
/* localdecomp:end func_003D0E00 */

typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 shadow_light_dir[8];
extern f32 shadow_light_side;
extern f32 shadow_light_side_y;
extern volatile f32 shadow_light_side_z;
extern u8 shadow_light_extrude[];
extern void vec4_abs(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(s32, s32, f32);
/* localdecomp:start func_003D0EC8 */
/* from boot_elf's twin func_003D1280 (names through config/frontend_pairs.tsv) */
__asm__(".extern D_001DA6B0, 16");
__asm__(".extern D_001DA6C0, 16");
__asm__(".extern D_001DA6C4, 16");
__asm__(".extern D_001DA6C8, 16");
extern f32 shadow_light_side_003D0EC8;
__asm__(".extern D_001DA6C0_003D0EC8, 4");
extern u8 shadow_light_extrude_003D0EC8[] __attribute__((section(".sdata")));
/* Stores direction and direction times length, and builds a unit vector at right angles to it in
   `shadow_light_side` by reordering components so the smallest comes first and taking a cross product. */
void shadow_set_light_direction(void *direction, f32 length) {
    f32 v[4];
    *(u128_3CB958 *)shadow_light_dir = *(u128_3CB958 *)direction;
    vec4_abs(v, direction);
    vec_scale((f32 *)shadow_light_extrude_003D0EC8, shadow_light_dir, length);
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
