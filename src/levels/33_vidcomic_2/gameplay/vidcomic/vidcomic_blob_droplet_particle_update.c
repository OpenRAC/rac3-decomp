#include "common.h"

/* localdecomp:start func_L33_003523C0 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef struct {
    u8 pad0[0x60];
    f32 velocity_x;
    u8 pad64[4];
    f32 velocity_z;
    u8 pad6C[0x3C];
    s32 fA8;
} Vars_003523C0;

typedef struct {
    u8 pad0[0xC];
    f32 fC;
    u8 pad10[0x10];
    u8 state;
    u8 pad21[0x47];
    Vars_003523C0 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} Moby_003523C0;

typedef struct {
    u8 pad0[4];
    s32 color;
    s8 roll;
    u8 pad9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} Part_003523C0;

typedef struct {
    Moby_003523C0 *owner;
    s32 active;
    s16 lifetime;
    u16 flags;
    s16 fC;
    u16 roll_params;
    f32 velocity_x;
    f32 velocity_z;
} Src_003523C0;

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_L33_001DDAE0[2];
__asm__(".extern D_L33_001DDAE0, 8");
extern f32 D_L33_001DD964;
__asm__(".extern D_L33_001DD964, 4");
extern f32 D_L33_001DDB98;
__asm__(".extern D_L33_001DDB98, 4");
extern f32 D_L33_001DDB9C;
__asm__(".extern D_L33_001DDB9C, 4");
extern s32 D_L33_001DDBA0;
__asm__(".extern D_L33_001DDBA0, 4");
extern s32 D_L33_001DDBA4;
__asm__(".extern D_L33_001DDBA4, 4");
extern f32 D_L33_001DDBA8;
__asm__(".extern D_L33_001DDBA8, 4");
extern f32 D_L33_001DDBAC;
__asm__(".extern D_L33_001DDBAC, 4");
extern f32 D_L33_001DDBB0_003523C0;
__asm__(".extern D_L33_001DDBB0_003523C0, 4");
extern f32 D_L33_001DDBBC;
__asm__(".extern D_L33_001DDBBC, 4");
extern f32 D_L33_001DDBC8;
__asm__(".extern D_L33_001DDBC8, 4");
extern f32 D_L33_001DDBCC;
__asm__(".extern D_L33_001DDBCC, 4");

/* Particle update for droplets coming off a splitting blob: on the first frame starts around its
   joint 2, taking the blob's motion when it is hit or dying or flying outward when it bursts;
   then falls, fades in with age, rolls and shrinks. */
void func_L33_003523C0(Part_003523C0 *particle, Src_003523C0 *data) {
    vu0_v4 offset;
    vu0_v4 burst_velocity;
    Moby_003523C0 *owner;
    Vars_003523C0 *pvars;
    s32 active;
    u16 roll_params;
    f32 base_roll;
    f32 end_roll;

    if (data == 0) return;
    owner = data->owner;
    pvars = owner->vars;
    active = data->active;
    if (owner == 0) return;
    if (active == 0) return;

    if (data->flags & 1) {
        f32 angle;
        f32 radius;
        u8 state;

        angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        radius = D_L33_001DDB98 * owner->fC * func_003824E0(0.0f, 1.0f) * 0.0009765625f;
        func_003C2F58(owner, 2, &particle->pos);
        offset.x = func_0038D098(angle) * radius;
        offset.z = func_0038D0B0(angle) * radius;
        offset.y = 0.0f;
        vec_add_ab(&particle->pos, &particle->pos, &offset);
        particle->pos.y += func_003824E0(-D_L33_001DDBCC, D_L33_001DDBCC);
        state = owner->state;
        if (state == 2 || state == 4) {
            data->velocity_x = pvars->velocity_x * D_L33_001DDB9C * func_003824E0(1.0f - D_L33_001DDBC8, D_L33_001DDBC8 + 1.0f);
            data->velocity_z = pvars->velocity_z * D_L33_001DDB9C * func_003824E0(1.0f - D_L33_001DDBC8, D_L33_001DDBC8 + 1.0f);
        } else if (state == 0x42) {
            f32 k;
            func_0038CF68(&burst_velocity, &offset, D_L33_001DDAE0[0x1761 - owner->oclass]
                * func_003824E0(1.0f - D_L33_001DDBC8, D_L33_001DDBC8 + 1.0f));
            k = D_L33_001DD964;
            data->velocity_x = burst_velocity.x + k * pvars->velocity_x;
            data->velocity_z = burst_velocity.z + k * pvars->velocity_z;
        }
        if (pvars->fA8 == 0) {
            particle->color = func_L30_0034DBA0(D_L33_001DDBA0, D_L33_001DDBA4);
        } else {
            particle->color = 0x80000000;
        }
        particle->size = func_003824E0(D_L33_001DDBB0_003523C0, D_L33_001DDBAC);
    }

    data->velocity_z -= D_L33_001DDBBC * ((f32)((data->fC & 0xFF00) >> 8) * 0.00390625f);
    particle->pos.x += data->velocity_x;
    particle->pos.z += data->velocity_z;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->frames_left * 128.0f / (f32)data->lifetime) << 24);
    roll_params = data->roll_params;
    base_roll = (f32)(roll_params & 0xFF);
    end_roll = base_roll + D_L33_001DDBA8 * (f32)data->lifetime * (f32)(roll_params >> 8) * 0.00390625f;
    particle->roll = (s32)func_003C4088(base_roll, end_roll, func_L03_0034B148(particle->frames_left, data->lifetime, 0.0f)) % 256;
    particle->size = particle->size * ((f32)particle->frames_left / (f32)(particle->frames_left + 1));
}
/* localdecomp:end func_L33_003523C0 */
