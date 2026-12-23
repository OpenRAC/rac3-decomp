#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DB1C0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3DB1C0;

struct WreckSourceClass {
    u8 pad[0x24];
    f32 f24;
};

typedef struct WreckCopyMoby {
    u8 pad0[0x10];
    u128_t v10;
    u8 pad1[4];
    struct WreckSourceClass *p24;
    u8 pad2[4];
    f32 f2c;
    u8 f30;
    u8 f31;
    u16 f32h;
    u16 f34;
    u8 pad3[2];
    unsigned long f38;
    u8 pad4[0xB0];
    u128_t vF0;
} WreckCopyMoby;

extern WreckCopyMoby *moby_spawn(s32, s32);
extern s32 rand_below(s32);
extern void matrix_from_angles(void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(void *);

/* Spawns a moby of class arg1 at the source's position with matching relative scale and the
   source's rotation, half the time flipped about its first axis. Stores arg2 at +0x30 and
   returns the new moby, or 0. */
WreckCopyMoby *moby_spawn_wreck_copy(WreckCopyMoby *source, s32 oclass, s32 value_30) {
    WreckCopyMoby *copy;
    V4_3DB1C0 axis_x, axis_y, axis_z;
    unsigned long value_38;
    char buf[0x10];

    copy = moby_spawn(oclass, 0x80);
    if (copy != 0) {
        copy->f32h = 0xFF;
        copy->f31 = 1;
        copy->f2c = copy->f2c * (source->f2c / source->p24->f24);
        copy->v10 = source->v10;
        if (rand_below(2)) {
            matrix_from_angles(&axis_x, &source->vF0);
            vec_rotate_axis(&axis_y, &axis_y, &axis_x, 3.1415927f);
            vec_rotate_axis(&axis_z, &axis_z, &axis_x, 3.1415927f);
            matrix_to_angles(&axis_x, &copy->vF0);
        } else {
            copy->vF0 = source->vF0;
        }
        value_38 = source->f38;
        copy->f30 = value_30;
        copy->f34 = 0;
        copy->f38 = value_38;
        moby_update_bounds(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L05_003DB1C0 */

/* localdecomp:start func_L05_003DB2D0 */
extern f32 breakable_wreck_1e42_debris_speed;
__asm__(".extern D_L05_001DF150, 4");
extern f32 breakable_wreck_1e42_blast_scale;
__asm__(".extern D_L05_001DF154, 4");
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern void vec_scale(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Destroys a breakable object: sound, debris, a copy of class 0x1E42 left in its place, a spray
   of particles, an explosion and bolts, then removes the original. */
void breakable_wreck_1e42_destroy(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 axis;
    vu0_v4 scaled;
    vu0_v4 *debris_velocity;
    u8 *wreck;
    s32 i;

    debris_velocity = &velocity;
    velocity = *(vu0_v4 *)(moby + 0xC0);
    vec_scale(&velocity, &velocity, breakable_wreck_1e42_debris_speed * 0.020000001f);
    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, 0x1FF, debris_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    wreck = (u8 *)moby_spawn_wreck_copy((WreckCopyMoby *)moby, 0x1E42, 0);
    *(s32 *)(moby + 0x98) = 0;
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    if (wreck != 0) {
        *(s32 *)(wreck + 0x98) = *(s32 *)(*(u8 **)(wreck + 0x24) + 0x10);
    }
    *(vu0_q *)&axis = 0;
    axis.x = 1.0f;
    for (i = 0; i < 10; i++) {
        rand_direction(&velocity, 0.020000001f, 0.040000003f);
        vec_scale(&scaled, &axis, 0.10000001f);
        vec_add_ab(&velocity, &scaled, &velocity);
        moby_particle_spray(moby, triple_beam_aim_offset_from, 0.0f, &velocity, rand_int(3, 6), 0.0f, 3, 0, 1.5f, 20.0f, 1.0f);
    }
    explosion_spawn(moby + 0x10, 0, 0, 0, 0, 2, 5, 0, breakable_wreck_1e42_blast_scale, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0,
                      0x7F60A0FF, 0x280000FF, 0, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L05_003DB2D0 */

/* localdecomp:start func_L05_003DB580 */
s32 damage_queue_get(s32, s32, s32);
void breakable_wreck_1e42_destroy(u8 *);

/* Update of that breakable object: destroys it when a hit is queued on it. */
void breakable_wreck_1e42_update(s32 moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        breakable_wreck_1e42_destroy((u8 *)moby);
    }
}
/* localdecomp:end func_L05_003DB580 */

/* localdecomp:start func_L05_003DB5C0 */
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);

/* Sprays two particles from a random offset of up to half a unit in x and z, then stores a
   random wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word. */
void scatter_jet_emitter_spray(u8 *moby) {
    vu0_v4 offset, axis, random, scaled;
    s32 *timer = *(s32 **)(moby + 0x68);
    s32 i = 0;
    f32 angle = rand_angle();
    f32 radius = rand_range(0.0f, 0.5f);
    qzero(&offset);
    offset.x = fast_cos(angle) * radius;
    offset.z = fast_sin(angle) * radius;
    *(vu0_q *)&axis = 0;
    axis.x = 1.0f;
    do {
        rand_direction(&random, 0.020000001f, 0.040000003f);
        vec_scale(&scaled, &axis, 0.10000001f);
        vec_add_ab(&random, &scaled, &random);
        moby_particle_spray(moby, &offset, 0.0f, &random, rand_int(3, 6), 0.0f, i & 1, 0, 1.5f, 15.0f, 1.0f);
        i++;
    } while (i < 2);
    timer[0] = (rand_int(90, 180) * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DB5C0 */
