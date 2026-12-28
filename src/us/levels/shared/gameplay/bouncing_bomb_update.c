#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0031F6C8 */
extern void bouncing_bomb_move_us(struct Moby *);
extern struct Particle *particle_spawn_follow_sparkle(u8 *, s32, s32, s32);
extern void bouncing_bomb_tint_us(struct Moby *);
extern f32 func_L01_0040CEC8(f32, f32);

/*
 * Per-frame update that, while the object's byte 0x20 is 0, spawns a follow-sparkle particle at
 * its position (type 15), steps two angle fields toward 0, and calls two helpers.
 */
void bouncing_bomb_update_us(struct Moby *object) {
    struct Particle *effect;
    if (object->state == 0) {
        bouncing_bomb_move_us(object);
        effect = particle_spawn_follow_sparkle(&object->position, 15, 0, 0);
        if (effect != 0) {
            effect->size = 157500.0f;
        }
        object->rotation.x = func_L01_0040CEC8(object->rotation.x, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        object->rotation.y = func_L01_0040CEC8(object->rotation.y, DEG_TO_RAD(7.5f));
        bouncing_bomb_tint_us(object);
    }
}
/* localdecomp:end func_L01_0031F6C8 */
