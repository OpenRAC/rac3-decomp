#include "common.h"

/* localdecomp:start func_L39_005D3CA0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005D3CA0;
typedef int U128_005D3CA0 __attribute__((mode(TI)));
typedef struct {
    V4_005D3CA0 v;
    s32 alpha;
} T_005D3CA0;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 roll;
    u8 pad9[3];
    f32 size;
    V4_005D3CA0 v10;
    T_005D3CA0 t20;
} S_005D3CA0;

extern void func_L39_005FFB48(U128_005D3CA0 *, U128_005D3CA0 *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L39_005FF198(void *, void *, void *);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_003CD250(u8 *);

/* Updates a type 109 particle: it moves, grows, slows, is pushed up or down along the up
   direction depending on its red channel, darkens toward black, and is freed when its alpha
   counts down to 0. */
void func_L39_005D3CA0(S_005D3CA0 *particle) {
    V4_005D3CA0 up;
    s32 red;
    V4_005D3CA0 *position = &particle->v10;
    T_005D3CA0 *data = &particle->t20;

    func_L39_005FFB48((U128_005D3CA0 *)position, (U128_005D3CA0 *)position);
    if (--data->alpha < 0) {
        data->alpha = 0;
    }
    particle->roll++;
    vec_add_ba(position, &data->v, position);
    particle->size += 1575.0f;
    func_0038CE20(data, data, 0.99f);
    func_L39_005FF198(0, position, &up);
    red = *(u8 *)&particle->color;
    if (red < 0x20) {
        func_0038CE20(&up, &up, 0.0015f);
        vec_add_ab(&data->v, &data->v, &up);
    } else {
        func_0038CE20(&up, &up, -0.00075f);
        vec_add_ab(&data->v, &data->v, &up);
    }
    particle->color = func_0038DBD8(0.025f, particle->color & 0xFFFFFF, 0) | (data->alpha << 24);
    if (data->alpha == 0) {
        func_003CD250((u8 *)particle);
    }
}
/* localdecomp:end func_L39_005D3CA0 */
