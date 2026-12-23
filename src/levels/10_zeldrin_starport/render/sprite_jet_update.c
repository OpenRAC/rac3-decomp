#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C6B68 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C6B68;
__asm__(".extern D_L10_001DE8AC, 4");
__asm__(".extern D_L10_001DE8D8, 4");
extern s32 sprite_jet_lifetime_ticks;
extern f32 sprite_jet_reference_scale;
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void sprite_jet_emit(void *, void *, void *);
extern s32 timer_tick(void *);

/* A spinning-sprite emitter with a limited life: picks a base velocity on its first frame, then
   emits from a point offset along its third axis until the timer runs out, and idles after that. */
void sprite_jet_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C6B68 point;
    V4_3C6B68 offset;
    s32 state;
    s32 lifetime;
    f32 reach;

    state = moby[0x20];
    switch (state) {
    case 0:
        rand_direction(pvars, 1.0f, 1.0f);
        vec_scale(&point, moby + 0xE0, -1.0f);
        vec_add_ab(pvars, &point, pvars);
        vec_set_length(pvars, pvars, 1.0f);
        lifetime = (sprite_jet_lifetime_ticks * 5 + 2) / 6;
        reach = *(f32 *)(moby + 0x2C) / sprite_jet_reference_scale;
        *(f32 *)(pvars + 0x14) = reach;
        *(s32 *)(pvars + 0x10) = lifetime;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        vec_scale(&offset, moby + 0xE0, -*(f32 *)(pvars + 0x14));
        vec_add_ab(&point, &offset, moby + 0x10);
        sprite_jet_emit(moby, &point, pvars);
        if (timer_tick(pvars + 0x10) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C6B68 */

/* localdecomp:start func_L10_003C6CB8 */
__asm__(".extern D_L10_001DE8DC, 4");
__asm__(".extern D_L10_001DE8E0, 4");
extern f32 spraying_breakable_reference_scale;
extern s32 spraying_breakable_jet_ticks;
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern u8 zero_vector_zeldrin[8];
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update for a breakable that sprays when broken: on damage it throws debris, hides itself and
   drops bolts, then emits spinning sprites in a random horizontal direction until its timer ends
   and removes itself. */
void spraying_breakable_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;
    s32 lifetime;
    f32 reference_scale;

    switch (moby[0x20]) {
    case 0:
        angle = rand_angle();
        *(f32 *)(pvars + 0) = fast_cos(angle);
        *(f32 *)(pvars + 4) = fast_sin(angle);
        *(f32 *)(pvars + 8) = rand_range(-0.5f, 0.5f);
        *(f32 *)(pvars + 0xC) = 0.0f;
        vec_set_length(pvars, pvars, 1.0f);
        lifetime = (spraying_breakable_jet_ticks * 5 + 2) / 6;
        reference_scale = spraying_breakable_reference_scale;
        *(s32 *)(pvars + 0x10) = lifetime;
        *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0x2C) / reference_scale;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_play_sound(0, 0, moby);
            func_L01_00451FE0(moby, 0xF, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                              3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_L01_00451E78(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        sprite_jet_emit(moby, moby + 0x10, pvars);
        if (timer_tick(pvars + 0x10) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        moby_remove(moby);
        return;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C6CB8 */

/* localdecomp:start func_L10_003C6ED0 */
typedef int u128_t_3C6ED0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C6ED0;
__asm__(".extern D_L10_001DE8E4, 4");
__asm__(".extern D_L10_001DE8E8, 4");
__asm__(".extern D_L10_001DE8EC, 4");
extern f32 breakable_swap_blast_offset_y;
extern f32 breakable_swap_blast_offset_z;
extern f32 breakable_swap_explosion_scale;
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

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EBA moby in its
   place, sprays particles, sets off a small explosion, drops bolts and removes itself. */
void breakable_swap_explode_update(u8 *moby) {
    V4_3C6ED0 offset;
    V4_3C6ED0 temp;
    u128_t_3C6ED0 zero;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_spawn_at_moby(moby, 0x1EBA, 0);
        zero = 0;
        *(u128_t_3C6ED0 *)&temp = zero;
        temp.y = breakable_swap_blast_offset_y;
        temp.z = breakable_swap_blast_offset_z;
        offset = temp;
        vec_scale(&offset, &offset, 3.2523499f);
        *(u128_t_3C6ED0 *)&temp = zero;
        temp.z = -0.14000002f;
        moby_particle_spray(moby, &offset, 0.1f, &temp, 0x14, 0, 0.18000001f, 1.6261749f, 20.0f, 1.0f, 0);
        vec_scale(&offset, &offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, breakable_swap_explosion_scale * 3.2523499f * 0.30747f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C6ED0 */

/* localdecomp:start func_L10_003C7148 */
typedef int u128_t_3C7148 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7148;
__asm__(".extern D_L10_001DE8F0, 4");
__asm__(".extern D_L10_001DE8F4, 4");
extern f32 particle_burst_pair_offset_y;
extern f32 particle_burst_pair_offset_z;
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two particle bursts from a fixed point on the moby with random velocities biased upward
   and along its first axis, then stores a random delay of 75 to 150 frames at pvars+0. */
void particle_burst_pair_emit(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3C7148 point;
    V4_3C7148 velocity;
    V4_3C7148 temp;
    f32 scale;
    s32 i;
    s32 count;

    *(u128_t_3C7148 *)&velocity = 0;
    velocity.y = particle_burst_pair_offset_y;
    velocity.z = particle_burst_pair_offset_z;
    point = velocity;
    scale = 3.2523499f;
    vec_scale(&point, &point, scale);
    for (i = 0; i < 2; i++) {
        *(u128_t_3C7148 *)&temp = 0;
        temp.x = rand_range(-1.0f, 1.0f);
        temp.y = rand_range(-1.0f, 1.0f);
        temp.z = rand_range(0.0f, 2.0f);
        velocity = temp;
        vec_add_ba(&velocity, &velocity, moby + 0xC0);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.020000001f);
        count = rand_int(3, 6);
        moby_particle_spray(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.040000003f, scale * 0.5f, 15.0f, 1.0f, 0);
    }
    *pvars = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L10_003C7148 */
