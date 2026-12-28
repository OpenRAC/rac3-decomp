#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_00389198 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00389198;
extern u8 *particle_type_textures_us[];

/* Throws 15 ember particles from the given point in random directions, spread up to 80 degrees
   either side of the direction to the camera. */
void shock_cannon_hit_sparks_us(void *p) {
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 *origin = p;
    vu0_v4 delta, velocity, position;
    f32 angle, speed, tilt, yaw;
    f32 life;
    s32 type, i;
    struct Particle *particle;

    vec_sub_ab(&delta, &D_L01_001E2A40_00389198, origin);
    angle = fast_atan2_us(delta.x, delta.y);
    for (i = 14; i >= 0; i--) {
        speed = rand_range_us(0.5f, 1.0f);
        type = rand_range_signed_us(1.0f, 2.0f);
        rand_range_us(0.05f, 0.2f);
        life = 210000.0f;
        tilt = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = angle_add_us(angle, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(&velocity, speed * NTSC_FRAME_TIME, yaw, tilt);
        position.x = origin->x + rand_range_signed_us(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed_us(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed_us(0.0f, 0.1f);
        particle = particle_spawn_ember_us(&position, &velocity, 30, 127, 0x7F7F7F, type,
            rand_range_us(0.05f, 0.2f) * life, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) {
            particle->texture = particle_type_textures_us[0x5B][1];
        }
    }
}
/* localdecomp:end func_L01_00389198 */
