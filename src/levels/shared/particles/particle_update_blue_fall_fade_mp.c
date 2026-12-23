#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D59A8 */
#include "vu0.h"

typedef struct S_005D59A8_Q {
    u8 pad0[0x8];
    f32 vz;
    f32 gravity;
    f32 fade_rate;
    f32 floor_z;
    u8 pad18[0x1C - 0x18];
    u8 state;
} S_005D59A8_Q;

typedef struct BlueFallParticle {
    u8 pad0[0x4];
    s32 color;
    u8 pad8[0xA - 0x8];
    s16 timer;
    u8 padC[0x10 - 0xC];
    vu0_v4 pos;
    S_005D59A8_Q vel;
} BlueFallParticle;

extern void vec_copy_unless_flag_mp(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick_short(void *);
extern void particle_free(void *);

/* Updates a type 128 particle in three stages: it blends from gray toward blue, then falls until
   it reaches its floor height, then fades out and is freed. */
void particle_update_blue_fall_fade_mp(BlueFallParticle *particle)
{
    S_005D59A8_Q *data = &particle->vel;

    vec_copy_unless_flag_mp(&particle->pos, &particle->pos);
    if (data->state == 0) {
        particle->color = colour_lerp(0x4FBF2323, 0x4F202020, particle->timer * data->fade_rate);
    } else if (data->state == 1) {
        if (particle->pos.z > data->floor_z) {
            vec_add_ab(&particle->pos, &particle->pos, data);
            data->vz -= data->gravity;
        }
    } else if (data->state == 2) {
        particle->color = colour_lerp(0x232323, 0x7F232323, particle->timer * data->fade_rate);
    }
    if (timer_tick_short(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 0xFA;
    } else if (timer_tick_short(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 0x7D;
        data->fade_rate = 0.008f;
    } else if (timer_tick_short(&particle->timer) && data->state == 2) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005D59A8 */
