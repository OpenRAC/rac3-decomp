#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L09_003BE1C8 */
extern s32 anim_frame_reached_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern struct ParticleTextureLists particle_texture_lists_tyhrranosis_us;
extern struct CameraTransform camera_transform_tyhrranosis_us;

/* When the animation passes frame 13.7, shakes the camera and throws 30 gray flame-type particles
   (probably dust) around the boss. */
void boss_landing_dust_us(struct Moby *a0) {
    f32 vel[4];
    f32 pos[4];
    s32 i, n;
    f32 size;
    struct Particle *s;

    if (anim_frame_reached_us(a0, 16.0f)) {
        camera_transform_tyhrranosis_us.shake = 0.2f;
        camera_transform_tyhrranosis_us.timer_2C = 0;
        camera_transform_tyhrranosis_us.timer = 0x64;
        camera_transform_tyhrranosis_us.unk_48 = 0x64;
        camera_transform_tyhrranosis_us.unk_40 = 0.1f;
        for (i = 0; i < 30; i++) {
            size = rand_range_us(5.0f, 10.0f) * 210000.0f;
            vel[0] = rand_range_signed_us(0.0833333358168602f, 0.1666666716337204f);
            vel[1] = rand_range_signed_us(0.0833333358168602f, 0.1666666716337204f);
            vel[2] = rand_range_us(0.25f, 0.8f) * 0.01666666753590107f;
            *(vu0_q *)pos = *(vu0_q *)&a0->position;
            pos[0] += rand_range_signed_us(0.0f, 0.6f);
            pos[1] += rand_range_signed_us(0.0f, 0.6f);
            pos[2] += rand_range_signed_us(0.0f, 0.2f);
            n = rand_int_us(0x23, 0x78);
            s = particle_spawn_flame(pos, vel, n, 0x10909090, rand_below_us(2) ? 1 : -1, 50, 0, size, size, 0.0f, 0);
            if (s) {
                s->texture = *particle_texture_lists_tyhrranosis_us.unk_5C;
                s->blend = 0x44;
            }
        }
    }
}
/* localdecomp:end func_L09_003BE1C8 */
