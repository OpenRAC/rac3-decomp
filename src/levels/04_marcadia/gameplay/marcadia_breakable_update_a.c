#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L04_003EBDB8 */
extern u8 zero_vector[8];
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of
   class 0x1CC9, sprays particles with an explosion above it, drops bolts and removes itself. */
void marcadia_breakable_update_a(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 velocity;
    f32 size_ratio;
    struct Moby *spawned;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x7FF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        spawned = moby_spawn_at_moby(moby, 0x1CC9, 0);
        if (spawned != 0) {
            spawned->collision = spawned->pclass->collision;
        }
        size_ratio = moby->scale / 0.14969000f;
        *(vu0_q *)&velocity = 0;
        velocity.z = size_ratio + size_ratio;
        offset = velocity;
        *(vu0_q *)&velocity = 0;
        velocity.z = -0.14000001f;
        moby_particle_spray(moby, &offset, 0.1f, &velocity, 0x50, 3, 0.18f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&offset, &offset, &moby->position);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, size_ratio, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003EBDB8 */

/* localdecomp:start func_L04_003EC000 */

/* Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of
   class 0x1F25, sprays particles with an explosion just off it along its own axes, drops bolts
   and removes itself. */
void marcadia_breakable_update_b(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 velocity;
    f32 size_ratio;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1F25, 0);
        size_ratio = moby->scale / 0.03721f;
        *(vu0_q *)&offset = 0;
        offset.y = -0.3f;
        offset.z = size_ratio * 0.2f;
        vec_rotate_by_matrix(&offset, &offset, moby->matrix);
        *(vu0_q *)&velocity = 0;
        velocity.z = -0.14000001f;
        moby_particle_spray(moby, &offset, 0.1f, &velocity, 0x50, 3, 0.18f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&offset, &offset, &moby->position);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, size_ratio * 0.6f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003EC000 */

/* localdecomp:start func_L04_003EC268 */

/* Update for a small breakable object: on any hit it plays a sound, throws debris, drops bolts
   and removes itself. */
void marcadia_small_breakable_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 15, zero_vector, 2.0f, 4.0f, 2.0f, 4.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003EC268 */
