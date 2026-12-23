#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D4A80 */
#include "vu0.h"

typedef struct {
    u8 p0[4];
    u32 color;
    u8 roll;
    u8 p09;
    s16 life;
    u8 p0C[4];
    vu0_v4 pos;
    vu0_v4 vel;
} WobbleParticleMp;
typedef struct {
    u8 p0[8];
    f32 vz;
    f32 gravity;
    u8 p10[4];
    s16 fade_frames;
    u8 spin;
    u8 p17[5];
    f32 phase;
} WobbleParticleDataMp;

__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
extern f32 game_camera[];
extern void vec_copy_unless_flag_mp(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern void particle_free(void *);

/* Updates a type 121 particle: damps and pulls its velocity, wobbles it every tenth tick, fades
   it over the last frames of its life and spins it. Frees it when its lifetime ends. */
void particle_wobble_fade_update_mp(WobbleParticleMp *particle) {
    vu0_v4 wobble;
    f32 strength;
    WobbleParticleDataMp *data = (WobbleParticleDataMp *)&particle->vel;
    vu0_v4 *position = &particle->pos;

    vec_copy_unless_flag_mp(position, position);
    vec_scale(data, data, 0.9f);
    data->vz = data->vz - data->gravity;
    vec_add_ab(&particle->pos, &particle->pos, &particle->vel);
    vec_copy_unless_flag_mp(position, position);
    if (frame_count_mp % 10 == 0) {
        data->phase = angle_add(data->phase, 1.0f);
        strength = fast_sin(data->phase) * 0.0075f;
        vec_set_length(&wobble, game_camera, strength);
        vec_add_ab(&particle->vel, &particle->vel, &wobble);
    }
    if (particle->life < data->fade_frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->fade_frames * 128.0f) << 24) | 0x204040;
    } else {
        particle->color = 0x4F204040;
    }
    particle->roll += data->spin;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005D4A80 */
