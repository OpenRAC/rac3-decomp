#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"


/* declared by functions of L09_003BF2F8.c, which this file was cut from */

/* localdecomp:start func_L09_003BFA48 */
extern s32 anim_frame_reached(void *, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern struct ParticleTextureLists particle_texture_lists_tyhrranosis;
extern struct CameraTransform camera_transform_tyhrranosis;

/* When the animation passes frame 13.7, shakes the camera and throws 30 gray flame-type
   particles (probably dust) around the boss. */
void boss_landing_dust(struct Moby *boss) {
    f32 velocity[4];
    f32 position[4];
    s32 i, n;
    f32 size;
    struct Particle *s;

    if (anim_frame_reached(boss, 13.666667f)) {
        camera_transform_tyhrranosis.shake = 0.2f;
        camera_transform_tyhrranosis.timer_2C = 0;
        camera_transform_tyhrranosis.timer = 0x53;
        camera_transform_tyhrranosis.unk_48 = 0x53;
        camera_transform_tyhrranosis.unk_40 = 0.1f;
        for (i = 0; i < 30; i++) {
            size = rand_range(5.0f, 10.0f) * 210000.0f;
            velocity[0] = rand_range_signed(0.10000001f, 0.20000002f);
            velocity[1] = rand_range_signed(0.10000001f, 0.20000002f);
            velocity[2] = rand_range(0.25f, 0.8f) * 0.020000001f;
            *(vu0_q *)position = *(vu0_q *)&boss->position;
            position[0] += rand_range_signed(0.0f, 0.6f);
            position[1] += rand_range_signed(0.0f, 0.6f);
            position[2] += rand_range_signed(0.0f, 0.2f);
            n = (rand_int(0x23, 0x78) * 5 + 2) / 6;
            s = particle_spawn_flame(position, velocity, n, 0x10909090, rand_below(2) ? 1 : -1, 50, 0, size, size, 0.0f, 0);
            if (s) {
                s->texture = *particle_texture_lists_tyhrranosis.unk_5C;
                s->blend = 0x44;
            }
        }
    }
}
/* localdecomp:end func_L09_003BFA48 */
