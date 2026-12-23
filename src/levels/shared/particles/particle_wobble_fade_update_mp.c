#include "common.h"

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
} S_005D4A80;
typedef struct {
    u8 p0[8];
    f32 vz;
    f32 gravity;
    u8 p10[4];
    s16 fade_frames;
    u8 spin;
    u8 p17[5];
    f32 phase;
} V_005D4A80;

__asm__(".extern D_L39_0024112C, 16");
extern s32 D_L39_0024112C;
extern f32 D_L39_0024DCC0[];
extern void func_L39_005FFB48(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CB00(void *);
extern void func_003CD250(void *);

/* Updates a type 121 particle: damps and pulls its velocity, wobbles it every tenth tick, fades
   it over the last frames of its life and spins it. Frees it when its lifetime ends. */
void func_L39_005D4A80(S_005D4A80 *particle) {
    vu0_v4 wobble;
    f32 strength;
    V_005D4A80 *data = (V_005D4A80 *)&particle->vel;
    vu0_v4 *position = &particle->pos;

    func_L39_005FFB48(position, position);
    func_0038CE20(data, data, 0.9f);
    data->vz = data->vz - data->gravity;
    vec_add_ab(&particle->pos, &particle->pos, &particle->vel);
    func_L39_005FFB48(position, position);
    if (D_L39_0024112C % 10 == 0) {
        data->phase = func_0038DAB8(data->phase, 1.0f);
        strength = func_0038D0B0(data->phase) * 0.0075f;
        func_0038CF68(&wobble, D_L39_0024DCC0, strength);
        vec_add_ab(&particle->vel, &particle->vel, &wobble);
    }
    if (particle->life < data->fade_frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->fade_frames * 128.0f) << 24) | 0x204040;
    } else {
        particle->color = 0x4F204040;
    }
    particle->roll += data->spin;
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250(particle);
    }
}
/* localdecomp:end func_L39_005D4A80 */
