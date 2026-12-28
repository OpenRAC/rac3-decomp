#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003C62A8 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, u8 *);
extern void moby_lights_from_hero(struct Moby *);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);

/* Spawns a projectile (class 0x1EA5) from parent at pos, flying along velocity rot with a random
   extra pitch of 2 to 25 degrees. Returns the moby, or 0 if it could not be spawned. */
struct Moby *tyhrranoid_missile_spawn(u8 *parent, vu0_v4 *pos, vu0_v4 *direction) {
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    struct Moby *moby;
    struct TyhrranoidMissile2Vars *pvars;
    vu0_v4 *velocity_ptr = &velocity;

    spawn_pos = *pos;
    velocity = *direction;
    moby = moby_spawn(0x1EA5, 0x70);
    if (moby != 0) {
        moby_follow_parent(moby, parent);
        *(vu0_v4 *)&moby->position = spawn_pos;
        moby_lights_from_hero(moby);
        pvars = moby->pvar;
        *(vu0_v4 *)&pvars->velocity_0 = velocity;
        *(vu0_v4 *)&pvars->velocity_10 = velocity;
        pvars->velocity_0.z = angle_add(pvars->velocity_0.z, rand_range_signed(2.0f, 25.0f) * DEG_TO_RAD(1.0f));
        moby->rotation.y = -fast_atan2(vec_length_xy(velocity_ptr), velocity_ptr->z);
        moby->rotation.z = fast_atan2(velocity.x, velocity_ptr->y);
        moby->scale = moby->pclass->scale * 1.75f;
    }
    return moby;
}
/* localdecomp:end func_L13_003C62A8 */

/* localdecomp:start func_L13_003C63A8 */
#include "vu0.h"
extern u8 zero_vector;
__asm__(".extern D_L13_001DEBA8, 4");
__asm__(".extern D_L13_001DEBAC, 4");
__asm__(".extern D_L13_001DEBB0, 4");
extern f32 breakable_l13_spray_height;
extern f32 breakable_l13_explosion_scale;
extern f32 breakable_l13_particle_size;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: any damage plays its break sound, throws debris, particles and
   an explosion, drops bolts and removes it. */
void breakable_l13_update(struct Moby *moby) {
    vu0_v4 spray_dir;
    vu0_v4 spray_gravity;
    f32 inverse_scale;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x3F, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / moby->pclass->scale;
        *(vu0_q *)&spray_gravity = 0;
        spray_gravity.z = breakable_l13_spray_height;
        spray_dir = spray_gravity;
        vec_scale(&spray_dir, &spray_dir, inverse_scale);
        *(vu0_q *)&spray_gravity = 0;
        spray_gravity.z = -0.14000002f;
        moby_particle_spray(moby, &spray_dir, 0.1f, &spray_gravity, 0x14, 0, 0.18f, breakable_l13_particle_size * inverse_scale * moby->scale, 20.0f, 1.0f, 0);
        vec_scale(&spray_dir, &spray_dir, moby->scale);
        vec_rotate_by_matrix(&spray_dir, &spray_dir, moby->matrix);
        vec_add_ab(&spray_dir, &spray_dir, &moby->position);
        explosion_spawn(&spray_dir, 0, 0, 0, 0, 2, 5, 0, breakable_l13_explosion_scale * inverse_scale * moby->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L13_003C63A8 */
