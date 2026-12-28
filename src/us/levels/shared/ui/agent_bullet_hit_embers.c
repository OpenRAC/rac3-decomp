#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0035DDD0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0035DDD0;
/* Twenty embers thrown from where an agent's bullet hit. */
void agent_bullet_hit_embers_us(vu0_v4 *origin) {
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 direction;
    vu0_v4 velocity;
    vu0_v4 position;
    f32 heading;
    f32 factor, elevation, yaw;
    s32 kind;
    s32 i;
    f32 lifetime_scale;
    vec_sub_ab(&direction, &D_L01_001E2A40_0035DDD0, origin);
    heading = fast_atan2_us(direction.x, direction.y);
    for (i = 19; i >= 0; i--) {
        factor = rand_range_us(0.5f, 1.0f);
        kind = (s32)rand_range_signed_us(1.0f, 2.0f);
        rand_range_us(0.05f, 0.2f);
        lifetime_scale = 210000.0f;
        elevation = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(&velocity, factor * NTSC_FRAME_TIME, yaw, elevation);
        position.x = origin->x + rand_range_signed_us(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed_us(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed_us(0.0f, 0.1f);
        particle_spawn_ember_us(&position, &velocity, 30, 127, 0x7F7F7F, kind,
                         rand_range_us(0.05f, 0.2f) * lifetime_scale, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L01_0035DDD0 */
