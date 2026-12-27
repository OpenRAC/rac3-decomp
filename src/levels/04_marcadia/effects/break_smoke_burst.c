#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L04_003ECC40 */
extern SmokeBurstTextureLists particle_type_textures;
extern void rand_direction(void *, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws 15 pairs of spinning smoke-like particles from pos + off, in random directions on the
   negative y side of the moby's own axes: one short drift and one faster, faint puff each. */
void break_smoke_burst(void *moby, void *pos, void *offset) {
    vu0_v4 center;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 *pv;
    vu0_v4 *pw;
    vu0_v4 *pv2;
    vu0_v4 *pw2;
    struct Particle *particle;
    s32 i;

    vec_add_ab(&center, pos, offset);
    for (i = 0; i < 15; i++) {
        pv2 = &point;
        pw2 = &velocity;
        pv = &point;
        pw = &velocity;
        rand_direction(pv2, 0.3f, 1.5f);
        point.y = -fabs_asm(point.y);
        vec_rotate_by_matrix(pv2, pv2, ((struct Moby *)moby)->matrix);
        velocity = point;
        vec_set_length(pw2, pw2, rand_range(0.75f, 1.5f) * 0.020000001f);
        vec_add_ab(&point, &point, &center);
        particle = particle_spawn_spinning_sprite(pv2, pw2, 0x25, rand_int(-2, 2), 0x7F202B31, 0x202B31, 315000.0f, 420000.0f, -1.5f, 0);
        if (particle != 0) {
            particle->texture = particle_type_textures.unk_10[0];
        }
        vec_set_length(pw, pw, rand_range(3.0f, 5.0f) * 0.020000001f);
        particle = particle_spawn_spinning_sprite(pv, pw, 0x25, rand_int(-2, 2), 0x7F171F23, 0x171F23, 42000.0f, 42000.0f, 20.0f, 0);
        if (particle != 0) {
            particle->texture = particle_type_textures.unk_170[1];
        }
    }
}
/* localdecomp:end func_L04_003ECC40 */

/* localdecomp:start func_L04_003ECE58 */

extern u8 zero_vector[8];
__asm__(".extern D_L04_001D66B0, 16");
extern f32 D_001DF400_sda;
__asm__(".extern D_001DF400_sda, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern s32 moby_spawn_at_moby(void *, s32, s32);
extern void break_smoke_burst(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of
   class 0x1F22, bursts smoke above it, drops bolts and removes itself. */
void breakable_smoke_burst_update_marcadia(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 up;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x1F, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 2.0f, 4.0f, 2.0f, 5.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1F22, 0);
        *(vu0_q *)&up = 0;
        up.z = D_001DF400_sda;
        offset = up;
        break_smoke_burst(moby, &moby->position, &offset);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003ECE58 */

/* localdecomp:start func_L04_003ECF50 */
__asm__(".extern D_L04_001DF404, 4");
__asm__(".extern D_L04_001DF408, 4");
__asm__(".extern D_L04_001DF40C, 4");
extern f32 break_smoke_spread_radius;
extern f32 break_smoke_drift_speed;
extern f32 break_smoke_puff_speed;
extern s32 rand_below(s32);

/* Throws 15 pairs of spinning particles from pos + off in random directions, with their
   distances and speeds scaled by the moby's size. The first of each pair picks one of two blend
   values at random. */
void break_smoke_burst_scaled(struct Moby *moby, void *pos, void *offset) {
    vu0_v4 center;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 *pw;
    struct Particle *particle;
    f32 size_ratio;
    s32 i;

    vec_add_ab(&center, pos, offset);
    for (i = 0; i < 15; i++) {
        pw = &velocity;
        size_ratio = moby->scale / 0.080859996f;
        rand_direction(&point, break_smoke_spread_radius * size_ratio * 0.2f, break_smoke_spread_radius * size_ratio);
        velocity = point;
        vec_set_length(&velocity, &velocity, rand_range(size_ratio * break_smoke_drift_speed * 0.5f, size_ratio * break_smoke_drift_speed) * 0.020000001f);
        vec_add_ab(&point, &point, &center);
        particle = particle_spawn_spinning_sprite(&point, pw, 0x36, rand_int(-2, 2), 0x7F202B31, 0x202B31, 315000.0f, 420000.0f, -1.5f, 0);
        if (particle != 0) {
            particle->texture = particle_type_textures.unk_10[0];
            particle->blend = rand_below(2) != 0 ? 0x48 : 0x44;
        }
        vec_set_length(&velocity, &velocity, rand_range(size_ratio * break_smoke_puff_speed * 0.6f, size_ratio * break_smoke_puff_speed) * 0.020000001f);
        particle = particle_spawn_spinning_sprite(&point, &velocity, 0x25, rand_int(-2, 2), 0x7F171F23, 0x171F23, 42000.0f, 42000.0f, 20.0f, 0);
        if (particle != 0) {
            particle->texture = particle_type_textures.unk_170[1];
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L04_003ECF50 */

/* localdecomp:start func_L04_003ED190 */
__asm__(".extern D_L04_001D66B0, 16");
extern f32 D_001DF410_sda;
__asm__(".extern D_001DF410_sda, 4");
extern void break_smoke_burst_scaled(struct Moby *, void *, void *);


/* Update for a breakable object: on any hit it plays a sound, throws debris, bursts smoke above
   it (scaled to its size), drops bolts and removes itself. */
void breakable_scaled_smoke_burst_update_marcadia(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 up;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 31, zero_vector, 255, 180, 0, 0, 35, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        *(vu0_q *)&up = 0;
        up.z = D_001DF410_sda;
        offset = up;
        break_smoke_burst_scaled(moby, &moby->position, &offset);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003ED190 */
