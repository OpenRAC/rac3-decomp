#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L05_003DB1C0 */


extern struct Moby *moby_spawn(s32, s32);
extern s32 rand_below(s32);
extern void matrix_from_angles(void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(void *);

/*
 * Spawns a moby of class arg1 at the source's position with matching relative scale and the
 * source's rotation, half the time flipped about its first axis. Stores arg2 and returns the new
 * moby, or 0.
 */
WreckCopyMoby *moby_spawn_wreck_copy(struct Moby *source, s32 oclass, s32 value_30) {
    struct Moby *copy;
    vu0_v4 axis_x, axis_y, axis_z;
    unsigned long value_38;
    char buf[0x10];

    copy = moby_spawn(oclass, 0x80);
    if (copy != 0) {
        copy->draw_dist = 0xFF;
        copy->in_view = 1;
        copy->scale = copy->scale * (source->scale / source->pclass->scale);
        *(vu0_q *)&copy->position = *(vu0_q *)&source->position;
        if (rand_below(2)) {
            matrix_from_angles(&axis_x, &source->rotation);
            vec_rotate_axis(&axis_y, &axis_y, &axis_x, 3.1415927f);
            vec_rotate_axis(&axis_z, &axis_z, &axis_x, 3.1415927f);
            matrix_to_angles(&axis_x, &copy->rotation);
        } else {
            *(vu0_q *)&copy->rotation = *(vu0_q *)&source->rotation;
        }
        value_38 = source->light;
        copy->update_dist = value_30;
        copy->mode_flags = 0;
        copy->light = value_38;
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
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);
extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Destroys a breakable object: sound, debris, a copy of class 0x1E42 left in its place, a spray
   of particles, an explosion and bolts, then removes the original. */
void breakable_wreck_1e42_destroy(struct Moby *moby) {
    vu0_v4 velocity;
    vu0_v4 axis;
    vu0_v4 scaled;
    vu0_v4 *debris_velocity;
    struct Moby *wreck;
    s32 i;

    debris_velocity = &velocity;
    velocity = moby->matrix[0];
    vec_scale(&velocity, &velocity, breakable_wreck_1e42_debris_speed * 0.020000001f);
    moby_play_sound(0, 0, moby);
    crate_debris_spawn(moby, 0x1FF, debris_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    wreck = moby_spawn_wreck_copy((WreckCopyMoby *)moby, 0x1E42, 0);
    moby->collision = 0;
    moby->in_view = 0;
    moby->mode_flags |= 1;
    if (wreck != 0) {
        wreck->collision = wreck->pclass->collision;
    }
    *(vu0_q *)&axis = 0;
    axis.x = 1.0f;
    for (i = 0; i < 10; i++) {
        rand_direction(&velocity, 0.020000001f, 0.040000003f);
        vec_scale(&scaled, &axis, 0.10000001f);
        vec_add_ab(&velocity, &scaled, &velocity);
        moby_particle_spray(moby, triple_beam_aim_offset_from, 0.0f, &velocity, rand_int(3, 6), 0.0f, 3, 0, 1.5f, 20.0f, 1.0f);
    }
    explosion_spawn(&moby->position, 0, 0, 0, 0, 2, 5, 0, breakable_wreck_1e42_blast_scale, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0,
                      0x7F60A0FF, 0x280000FF, 0, 0);
    bolts_drop_level(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L05_003DB2D0 */

/* localdecomp:start func_L05_003DB580 */
s32 damage_queue_get(s32, s32, s32);
void breakable_wreck_1e42_destroy(struct Moby *);

/* Update of that breakable object: destroys it when a hit is queued on it. */
void breakable_wreck_1e42_update(s32 moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        breakable_wreck_1e42_destroy(moby);
    }
}
/* localdecomp:end func_L05_003DB580 */

/* localdecomp:start func_L05_003DB5C0 */
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Sprays two particles from a random offset of up to half a unit in x and z, then stores a
   random wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word. */
void scatter_jet_emitter_spray(struct Moby *moby) {
    vu0_v4 offset, axis, random, scaled;
    struct ScatterJetEmitterSprayVars *timer = moby->pvar;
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
    timer->unk_00 = (rand_int(90, 180) * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DB5C0 */
