#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C5FE8 */
typedef int u128_t_3C5FE8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C5FE8;
__asm__(".extern D_L10_001DE898, 4");
__asm__(".extern D_L10_001DE89C, 4");
extern f32 breakable_1eab_debris_height;
extern f32 breakable_1eab_explosion_size;
extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EAB moby in its
   place, sprays particles, sets off a small explosion, drops bolts and removes itself. */
void breakable_prop_remains_1eab_update(u8 *moby) {
    V4_3C5FE8 offset;
    V4_3C5FE8 temp;
    u128_t_3C5FE8 zero;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_spawn_at_moby(moby, 0x1EAB, 0);
        zero = 0;
        *(u128_t_3C5FE8 *)&temp = zero;
        temp.z = breakable_1eab_debris_height;
        offset = temp;
        vec_scale(&offset, &offset, 21.810249f);
        *(u128_t_3C5FE8 *)&temp = zero;
        temp.z = -0.14000002f;
        moby_particle_spray(moby, &offset, 0.1f, &temp, 0x14, 0, 0.18000001f, *(f32 *)(moby + 0x2C) * 32.715374f, 20.0f, 1.0f, 0);
        vec_scale(&offset, &offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, breakable_1eab_explosion_size * 21.810249f * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF, 0x9090FF, 0, 0, 0, 0, 0x5186FF, 0x2A5CFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C5FE8 */

/* localdecomp:start func_L10_003C6250 */
typedef int u128_t_3C6250 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C6250;
__asm__(".extern D_L10_001DE8A0, 4");
extern f32 breakable_1eab_spray_height;
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two particle bursts from random points along the moby's first axis, moving roughly
   along its third, then stores a random delay of 75 to 150 frames at pvars+0. */
void breakable_prop_spray_first_axis(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3C6250 base_offset;
    V4_3C6250 point;
    V4_3C6250 velocity;
    V4_3C6250 temp;
    f32 scale;
    s32 i;
    s32 count;

    *(u128_t_3C6250 *)&point = 0;
    point.z = breakable_1eab_spray_height;
    base_offset = point;
    scale = 21.848372f;
    vec_scale(&base_offset, &base_offset, scale);
    for (i = 0; i < 2; i++) {
        vec_scale(&velocity, moby + 0xC0, rand_range(-1.0f, 1.0f) * scale);
        vec_add_ab(&point, &velocity, &base_offset);
        *(u128_t_3C6250 *)&temp = 0;
        temp.x = rand_range(-1.0f, 1.0f);
        temp.y = rand_range(-1.0f, 1.0f);
        temp.z = rand_range(0.0f, 2.0f);
        velocity = temp;
        vec_scale(&temp, moby + 0xE0, 1.0f);
        vec_add_ab(&velocity, &temp, &velocity);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.020000001f);
        count = rand_int(3, 6);
        moby_particle_spray(moby, &point, 0.0f, &velocity, count, i & 1, 0.040000003f, scale * 1.5f * *(f32 *)(moby + 0x2C), 15.0f, 1.0f, 0);
    }
    *pvars = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L10_003C6250 */
