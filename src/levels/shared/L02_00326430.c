#include "common.h"

typedef struct {
    u8 pad0[0x18];
    f32 base_z;
    u8 pad1[0x60 - 0x1C];
    f32 spin_z;
    f32 spin_y;
    f32 spin_x;
} State_416A50;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class_416A50;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x24 - 0x21];
    Class_416A50 *cls;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x68 - 0x30];
    State_416A50 *st;
    u8 pad5[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} Obj_416A50;

typedef int Q_326878 __attribute__((mode(TI)));
typedef union { Q_326878 whole; float f[4]; } Vec_326878;
typedef struct { unsigned char prefix[0x80]; Vec_326878 position; unsigned char unused90[8]; float heading; } Hero_326878;

/* localdecomp:start func_L02_00326430 */
extern void func_L02_00326A80(Obj_416A50 *a0);
extern float D_L02_001DC8F0;
extern float D_L02_001DC8F4;
extern float D_L02_001DC8F8;
extern float D_L02_001DC908;
extern int D_L02_001DC91C;
__asm__(".extern D_L02_001DC8F0, 4");
__asm__(".extern D_L02_001DC8F4, 4");
__asm__(".extern D_L02_001DC8F8, 4");
__asm__(".extern D_L02_001DC908, 4");
__asm__(".extern D_L02_001DC91C, 4");
extern float func_0038D0B0(float);
extern float func_0038DAB8(float, float);
extern int func_00382468(int);
extern void func_L02_00326600(Obj_416A50 *);

/* Animates the bolt for one frame: scales it from its class, and in state 1 bobs it up and down
   and spins it. It then draws the glow and now and then spawns sparkles. */
void func_L02_00326430(Obj_416A50 *moby)
{
    State_416A50 *pvars = moby->st;
    float wave;
    moby->f2C = moby->cls->f24 * D_L02_001DC8F0;
    if (moby->b20 == 1) {
        wave = func_0038D0B0(moby->fFC);
        moby->f18 = pvars->base_z + D_L02_001DC8F4 + D_L02_001DC8F8 * wave;
        moby->fF0 = func_0038DAB8(moby->fF0, pvars->spin_x);
        moby->fF4 = func_0038DAB8(moby->fF4, pvars->spin_y);
        moby->fF8 = func_0038DAB8(moby->fF8, pvars->spin_z);
        moby->fFC = func_0038DAB8(moby->fFC, D_L02_001DC908 * 0.017453292f * 0.020000001f);
    }
    func_L02_00326600(moby);
    if (func_00382468(D_L02_001DC91C) == 0)
        func_L02_00326A80(moby);
}
/* localdecomp:end func_L02_00326430 */

/* localdecomp:start func_L02_00326520 */
/* Sets up the four glow layers of the bolt in its pvars: a random rotation, a rotation speed, a
   staggered pulse timer and a size for each. */
void func_L02_00326520(unsigned char *moby) {
    unsigned char *pvars = *(unsigned char **)(moby + 0x68);
    float *rotation;
    int *pulse_timer;
    int timer_start;
    int i;
    int divisor;

    i = 3;
    rotation = (float *)(pvars + 0x20);
    do {
        for (; i >= 0; i--) {
            *rotation++ = (float)func_00382468(0xFF);
        }
    } while (0);
    *(float *)(pvars + 0x30) = -1.0f;
    *(float *)(pvars + 0x34) = -2.25f;
    *(float *)(pvars + 0x38) = 1.25f;
    *(float *)(pvars + 0x3C) = 2.5f;
    divisor = 6;
    pulse_timer = (int *)(pvars + 0x40);
    timer_start = 0x13D;
    i = 3;
    for (; i >= 0; i--) {
        *pulse_timer++ = timer_start / divisor;
        timer_start += 0x140;
    }
    *(float *)(pvars + 0x50) = 2.5f;
    *(float *)(pvars + 0x54) = 3.0f;
    *(float *)(pvars + 0x58) = 3.0f;
    *(float *)(pvars + 0x5C) = 2.5f;
}
/* localdecomp:end func_L02_00326520 */

/* localdecomp:start func_L02_00326600 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_326600;
typedef struct { u8 p0[0x20]; f32 rotation[4]; f32 rotation_speed[4]; s32 pulse_timer[4]; f32 size[4]; } S_326600;

extern V4_326600 D_L02_001E1280;
extern s32 D_L02_001DC90C;
__asm__(".extern D_L02_001DC90C, 4");
extern s32 D_L02_001DC910;
__asm__(".extern D_L02_001DC910, 4");
extern s32 D_L02_001DC914;
__asm__(".extern D_L02_001DC914, 4");
extern s32 D_L02_001DC918;
__asm__(".extern D_L02_001DC918, 4");
extern void func_0038CE20(void *, void *, float);
extern void func_003C2F58(void *, int, void *);
extern float func_L01_004395E0(void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0046C2E8(void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Draws the bolt's four glow sprites on a line pointing away from the camera, turning each one
   and pulsing its color between two values. Outside state 1 the glow shrinks as the moby's
   animation advances. */
void func_L02_00326600(Obj_416A50 *moby) {
    V4_326600 glow_pos;
    V4_326600 center;
    V4_326600 glow_step;
    S_326600 *pvars;
    f32 size_scale;
    s32 i;

    size_scale = 1.0f;
    pvars = (S_326600 *)moby->st;
    if (moby->b20 == 1) {
        func_0038CE20(&center, moby, 0.0009765625f);
    } else {
        func_003C2F58(moby, 0, &center);
        size_scale = (160.0f - func_L01_004395E0(moby)) / 160.0f * 5.0f;
        if (1.0f < size_scale) {
            size_scale = 1.0f;
        }
    }
    vec_sub_ba(&glow_pos, &D_L02_001E1280, &center);
    func_0038CF68(&glow_pos, &glow_pos, -0.3f);
    func_0038CF68(&glow_step, &glow_pos, 0.1f);
    vec_add_ab(&glow_pos, &glow_pos, &center);
    for (i = 0; i < 4; i++) {
        pvars->rotation[i] = pvars->rotation[i] + pvars->rotation_speed[i];
        if (pvars->rotation[i] >= 255.0f) {
            pvars->rotation[i] = pvars->rotation[i] - 255.0f;
        } else if (pvars->rotation[i] <= 0.0f) {
            pvars->rotation[i] = pvars->rotation[i] + 255.0f;
        }
        if (func_0038CAD0(&pvars->pulse_timer[i]) != 0) {
            pvars->pulse_timer[i] = 0xD4;
        }
        func_L01_0046C2E8(&glow_pos, func_0038DBD8(D_L02_001DC90C, D_L02_001DC910, fabs_asm(0.5f - (f32)(0xD4 - pvars->pulse_timer[i]) / 212.0f)),
                          (s32)pvars->rotation[i] & 0xFF, D_L02_001DC918, D_L02_001DC914, 2, 0, 0, pvars->size[i] * size_scale);
        vec_add_ab(&glow_pos, &glow_pos, &glow_step);
    }
}
/* localdecomp:end func_L02_00326600 */

/* localdecomp:start func_L02_00326878 */
#include "vu0.h"

extern float func_L01_004395E0(void *);
extern float func_0038DB00(float, float);
extern float func_0038D098(float);
extern void func_0038CDF8(void *, void *, void *, float);
extern void func_L01_003EB350(int, void *), func_L01_003EB3C0(int, void *);

extern Hero_326878 D_001A4BE0;
extern char *D_L02_001DEA80 __attribute__((section(".sdata")));

/* Places the scripted camera for the collection sequence. With two cuboids set in the pvars it
   interpolates between them as the animation plays; otherwise it looks back at the hero from 5
   units away, swinging slightly. */
void func_L02_00326878(Obj_416A50 *moby)
{
    char *object = (char *)moby;
    int *pvars = *(int **)(object + 0x68);
    Vec_326878 position, rotation, start_angles, end_angles;
    float progress, heading, frame;
    if (*(unsigned char *)(object + 0x42) == 1)
        frame = func_L01_004395E0(object);
    else
        frame = 170.0f;
    progress = frame / 170.0f;
    if (pvars[1] == -1 || pvars[2] == -1) {
        heading = func_0038DAB8(progress * 0.6981316804885864f - 0.3490658402442932f, D_001A4BE0.heading);
        position.f[0] = func_0038D098(heading) * 5.0f;
        position.f[1] = func_0038D0B0(heading) * 5.0f;
        position.f[2] = 0;
        vec_add_ab(&position, &position, &D_001A4BE0.position);
        position.f[2] += 1.0f;
        qzero(&rotation);
        rotation.f[2] = func_0038DAB8(heading, 3.141590118408203125f);
        rotation.f[1] = progress * -0.17000000178813934326f;
    } else {
        func_0038CDF8(&position, D_L02_001DEA80 + pvars[1] * 0x80 + 0x30, D_L02_001DEA80 + pvars[2] * 0x80 + 0x30, progress);
        start_angles.whole = ((Vec_326878 *)(D_L02_001DEA80 + pvars[1] * 0x80 + 0x70))->whole;
        end_angles.whole = ((Vec_326878 *)(D_L02_001DEA80 + pvars[2] * 0x80 + 0x70))->whole;
        rotation.f[2] = func_0038DAB8(func_0038DB00(end_angles.f[2], start_angles.f[2]) * progress, start_angles.f[2]);
        rotation.f[1] = func_0038DAB8(func_0038DB00(end_angles.f[1], start_angles.f[1]) * progress, start_angles.f[1]);
        rotation.f[0] = func_0038DAB8(func_0038DB00(end_angles.f[0], start_angles.f[0]) * progress, start_angles.f[0]);
    }
    func_L01_003EB350(0, &position);
    func_L01_003EB3C0(0, &rotation);
}
/* localdecomp:end func_L02_00326878 */

/* localdecomp:start func_L02_00326A80 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, float);
extern void func_003C2F58(void *, int, void *);
extern void func_L01_00443B88(void *, float, float);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern float D_001A4CC8 __attribute__((section(".data")));
extern float D_L02_001DC924;
extern float D_L02_001DC928;
extern float D_L02_001DC92C;
extern float D_L02_001DC930;
extern int D_L02_001DC934;
extern int D_L02_001DC938;
extern int D_L02_001DC93C;
extern float D_L02_001DC940;
extern float D_L02_001DC944;
__asm__(".extern D_L02_001DC924, 4");
__asm__(".extern D_L02_001DC928, 4");
__asm__(".extern D_L02_001DC92C, 4");
__asm__(".extern D_L02_001DC930, 4");
__asm__(".extern D_L02_001DC934, 4");
__asm__(".extern D_L02_001DC938, 4");
__asm__(".extern D_L02_001DC93C, 4");
__asm__(".extern D_L02_001DC940, 4");
__asm__(".extern D_L02_001DC944, 4");

/* Spawns four sparkle particles at the bolt: one with a random velocity and three more that each
   add some jitter to it. Outside state 1 nothing spawns below the height in D_001A4CC8. */
void func_L02_00326A80(Obj_416A50 *moby)
{
    vu0_v4 center, velocity, jitter;
    int i;

    if (moby->b20 == 1) {
        func_0038CE20(&center, moby, 0.0009765625f);
    } else {
        func_003C2F58(moby, 0, &center);
        if (center.z < D_001A4CC8) return;
    }

    func_L01_00443B88(&velocity, D_L02_001DC924 * 0.020000001f, D_L02_001DC928 * 0.020000001f);
    i = 2;
    func_L01_0046C470(&center, &velocity, D_L02_001DC938, D_L02_001DC940, D_L02_001DC934, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
    do {
        i--;
        func_L01_00443B88(&jitter, D_L02_001DC92C * 0.020000001f, D_L02_001DC930 * 0.020000001f);
        vec_add_ab(&velocity, &velocity, &jitter);
        func_L01_0046C470(&center, &velocity, D_L02_001DC93C, D_L02_001DC944, D_L02_001DC934, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
    } while (i >= 0);
}
/* localdecomp:end func_L02_00326A80 */
