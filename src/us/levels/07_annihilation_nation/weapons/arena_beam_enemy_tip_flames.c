#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
extern void moby_point_position_us(u8 *a, s32 b, f32 *out);

/* localdecomp:start func_L07_003A9E38 */
typedef struct {
    /* 0x000 */ u8 pad0[0x164];
    /* 0x164 */ u8 *texture;
} BeamFlameTextures;
extern BeamFlameTextures D_L07_0021EC98_003A9E38;

/* Spawns up to one or two flame particles at the tip of the beam, each as a colored flame with a
   smaller white core. */
void arena_beam_enemy_tip_flames_us(struct Moby *object) {
    extern void vec_scale_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void vec_jitter_us(void *, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, f32, f32, s32, f32);
    vu0_v4 origin;
    vu0_v4 position;
    vu0_v4 velocity;
    struct ArenaBeamEnemyRecord *state = object->pvar;
    f32 speed;
    f32 angle;
    f32 size;
    s32 n;
    s32 i;
    s32 duration;
    u8 kind;
    u8 frame;
    struct Particle *effect;

    if (state->fraction == 1.0f) {
        origin = state->unk_520;
    } else {
        moby_point_position_us(object, state->unk_533, (f32 *)&position);
        vec_sub_ba(&origin, &state->unk_520, &position);
        vec_scale_us(&origin, &origin, state->fraction);
        vec_add_ab(&origin, &position, &origin);
    }
    n = rand_int_us(0, 2);
    for (i = 0; i < n; i++) {
        position = origin;
        vec_jitter_us(&position, 0.3f);
        speed = rand_range_us(3.0f, 5.5f) * NTSC_FRAME_TIME;
        angle = rand_angle_us();
        dir_from_angles_us(&velocity, speed, angle, rand_range_us(DEG_TO_RAD(60.0f), 3.1415927f));
        kind = 253;
        if (rand_below_us(2) == 0) {
            kind = 3;
        }
        frame = rand_below_us(256);
        duration = rand_int_us(20, 40);
        size = rand_range_us(0.25f, 0.75f) * 210000.0f;
        effect = particle_spawn_flame(&position, &velocity, duration, 0x806020, kind, 127, 0, size, size, 0, 0.0027222224f);
        if (effect) {
            effect->texture = *D_L07_0021EC98_003A9E38.texture;
            frame = effect->spin + 32;
        }
        size *= 0.3f;
        effect = particle_spawn_flame(&position, &velocity, duration, 0xFFFFFF, kind, 127, 64, size, size, 0, 0.0027222224f);
        if (effect) {
            effect->spin = frame;
            effect->texture = *D_L07_0021EC98_003A9E38.texture;
        }
    }
}
/* localdecomp:end func_L07_003A9E38 */
