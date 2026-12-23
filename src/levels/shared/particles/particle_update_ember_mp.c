#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D3CA0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005D3CA0;
typedef int U128_005D3CA0 __attribute__((mode(TI)));
typedef struct {
    V4_005D3CA0 v;
    s32 alpha;
} EmberMotion;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 roll;
    u8 pad9[3];
    f32 size;
    V4_005D3CA0 v10;
    EmberMotion t20;
} EmberParticle;

extern void vec_copy_unless_flag_mp(U128_005D3CA0 *, U128_005D3CA0 *);
extern void vec_scale(void *, void *, f32);
extern void gravity_up_mp(void *, void *, void *);
extern s32 colour_lerp(f32, s32, s32);
extern void particle_free(u8 *);

/* Updates a type 109 particle: it moves, grows, slows, is pushed up or down along the up
   direction depending on its red channel, darkens toward black, and is freed when its alpha
   counts down to 0. */
void particle_update_ember_mp(EmberParticle *particle) {
    V4_005D3CA0 up;
    s32 red;
    V4_005D3CA0 *position = &particle->v10;
    EmberMotion *data = &particle->t20;

    vec_copy_unless_flag_mp((U128_005D3CA0 *)position, (U128_005D3CA0 *)position);
    if (--data->alpha < 0) {
        data->alpha = 0;
    }
    particle->roll++;
    vec_add_ba(position, &data->v, position);
    particle->size += 1575.0f;
    vec_scale(data, data, 0.99f);
    gravity_up_mp(0, position, &up);
    red = *(u8 *)&particle->color;
    if (red < 0x20) {
        vec_scale(&up, &up, 0.0015f);
        vec_add_ab(&data->v, &data->v, &up);
    } else {
        vec_scale(&up, &up, -0.00075f);
        vec_add_ab(&data->v, &data->v, &up);
    }
    particle->color = colour_lerp(0.025f, particle->color & 0xFFFFFF, 0) | (data->alpha << 24);
    if (data->alpha == 0) {
        particle_free((u8 *)particle);
    }
}
/* localdecomp:end func_L39_005D3CA0 */
