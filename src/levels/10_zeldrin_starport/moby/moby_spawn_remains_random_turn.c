#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C64B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C64B0;
extern u8 *moby_spawn(s32, s32);
extern void matrix_from_angles(void *, void *);
extern s32 rand_int(s32, s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(u8 *);

/* Spawns a moby of class class_id as a stand-in for src: same position, relative scale and
   color, turned about its own up axis by a random multiple of 45 degrees. Returns it, or 0 if
   the spawn fails. */
u8 *moby_spawn_remains_random_turn(u8 *src, s32 class_id, s32 a2) {
    V4_3C64B0 basis[2];
    V4_3C64B0 up_axis[2];
    u8 *copy;
    f32 angle;

    copy = moby_spawn(class_id, 0x80);
    if (copy != 0) {
        *(s16 *)(copy + 0x32) = 0xFF;
        copy[0x31] = 1;
        *(f32 *)(copy + 0x2C) = *(f32 *)(copy + 0x2C) * (*(f32 *)(src + 0x2C) / *(f32 *)(*(u8 **)(src + 0x24) + 0x24));
        *(V4_3C64B0 *)(copy + 0x10) = *(V4_3C64B0 *)(src + 0x10);
        matrix_from_angles(basis, src + 0xF0);
        angle = (f32)rand_int(0, 7) * 3.1415927f * 0.25f;
        vec_rotate_axis(&basis[0], &basis[0], up_axis, angle);
        vec_rotate_axis(&basis[1], &basis[1], up_axis, angle);
        matrix_to_angles(basis, copy + 0xF0);
        *(unsigned long *)(copy + 0x38) = *(unsigned long *)(src + 0x38);
        copy[0x30] = a2;
        *(s16 *)(copy + 0x34) = 0;
        moby_update_bounds(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L10_003C64B0 */

/* localdecomp:start func_L10_003C65D8 */
typedef int u128_t_3C65D8 __attribute__((mode(TI)));
__asm__(".extern D_L10_001DE8A4, 4");
extern f32 breakable_remains_explosion_height_zeldrin;
extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EB2 moby turned at
   random in its place, sets off a small explosion above it, drops bolts and removes itself. */
void breakable_leave_remains_update_zeldrin(u8 *moby) {
    V4_3C64B0 point;
    V4_3C64B0 temp;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_spawn_remains_random_turn(moby, 0x1EB2, 0);
        *(u128_t_3C65D8 *)&temp = 0;
        temp.z = breakable_remains_explosion_height_zeldrin * 29.976019f * *(f32 *)(moby + 0x2C);
        point = temp;
        vec_rotate_by_matrix(&point, &point, moby + 0xC0);
        vec_add_ab(&point, &point, moby + 0x10);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, *(f32 *)(moby + 0x2C) * 10.491607f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C65D8 */
