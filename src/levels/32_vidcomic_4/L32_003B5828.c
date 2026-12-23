#include "common.h"

/* localdecomp:start func_L32_003B5828 */
typedef int u128_t __attribute__((mode(TI)));

extern void func_L32_003B6C88(void *);
extern void func_L32_003B6408(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L32_003B6DD0(void *);
extern void func_L32_003B70F8(void *);
extern void func_L32_003B7190(void *, void *);

/* Update of a large moving platform the hero can ride: runs the handler for its state (0 init, 1
   falling, 2 to 4 moving, 5 waiting), then applies this frame's movement to what travels with
   it. */
void func_L32_003B5828(void *moby) {
    u8 previous_pos[16] __attribute__((aligned(16)));

    *(u128_t *)previous_pos = *(u128_t *)((u8 *)moby + 0x10);
    switch (*(u8 *)((u8 *)moby + 0x20)) {
    case 1:
        func_L32_003B6C88(moby);
        break;
    case 0:
        func_L32_003B6408(moby);
        func_L01_004450F0(moby, 5, -1);
        break;
    case 2:
    case 3:
    case 4:
        func_L32_003B6DD0(moby);
        break;
    case 5:
        func_L32_003B70F8(moby);
        break;
    }
    func_L32_003B7190(moby, previous_pos);
}
/* localdecomp:end func_L32_003B5828 */

/* localdecomp:start func_L32_003B58D0 */
#include "vu0.h"
extern f32 D_L32_001DEEC0;
__asm__(".extern D_L32_001DEEC0, 4");
extern f32 D_L32_001DEEC4;
__asm__(".extern D_L32_001DEEC4, 4");
extern s32 D_L32_001DEEC8[2];
__asm__(".extern D_L32_001DEEC8, 8");
extern f32 D_L32_001DEED4;
__asm__(".extern D_L32_001DEED4, 4");
extern f32 D_L32_001DEED8;
__asm__(".extern D_L32_001DEED8, 4");
extern f32 D_L32_001DEEDC;
__asm__(".extern D_L32_001DEEDC, 4");
extern s32 D_L32_001DEE90;
__asm__(".extern D_L32_001DEE90, 4");
extern s32 D_L32_001DEE94;
__asm__(".extern D_L32_001DEE94, 4");
extern s32 D_L32_001DEE98;
__asm__(".extern D_L32_001DEE98, 4");
extern f32 D_L32_001DEEB0;
__asm__(".extern D_L32_001DEEB0, 4");
extern f32 D_L32_001DEEB4;
__asm__(".extern D_L32_001DEEB4, 4");
extern f32 D_L32_001DEEAC;
__asm__(".extern D_L32_001DEEAC, 4");
extern u8 *D_0021FAEC[];
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_003B58D0;

typedef struct { u8 b0, b1, b2, b3; s32 color; u8 alpha; u8 pad9; s16 age; f32 size; f32 x, y, z, w; } P_003B58D0;
/* Particle update for the platform's exhaust or debris. A new particle starts at a random one of
   the platform's damage points reached so far and drifts, mostly with the platform's velocity;
   then it shifts color, spins and shrinks. */
void func_L32_003B58D0(P_003B58D0 *particle, u8 *info) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_L32_003B6618(void *);
    extern void func_003C2F58(void *, s32, void *);
    extern f32 func_0038CEA8(f32 *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern s32 func_L30_0034DBA0(s32, s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_0038DBD8(f32, s32, s32);
    extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    extern f32 func_003C4088(f32, f32, f32);
    f32 offset[4] __attribute__((aligned(16)));
    u8 *moby;
    u8 *emitter;
    u8 *pvars;
    f32 end_rotation;
    f32 start_rotation;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 cur;
    f32 age_fraction;
    s32 point;
    f32 roll;

    if (info != 0) {
        moby = *(u8 **)info;
        emitter = *(u8 **)(info + 4);
        pvars = *(u8 **)(moby + 0x68);
        if (moby != 0 && pvars != 0 && emitter != 0) {
            if (*(u16 *)(info + 0xA) & 1) {
                radius = func_003824E0(0.0f, D_L32_001DEEC0);
                angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
                offset[0] = func_0038D098(angle) * radius;
                offset[2] = func_0038D0B0(angle) * radius;
                offset[1] = 0.0f;
                point = func_L32_003B6618(moby);
                if (point == -2) {
                    particle->age = 0;
                    return;
                }
                if (point == -1) {
                    func_003C2F58(moby, 1, &particle->x);
                } else {
                    func_003C2F58(moby, point % 8 + 2, &particle->x);
                }
                vec_add_ab(&particle->x, &particle->x, offset);
                particle->y = particle->y + D_L32_001DEEDC;
                roll = func_003824E0(0.0f, 1.0f);
                if (D_L32_001DEEC4 < roll) {
                    roll = func_003824E0(D_L32_001DEED8, D_L32_001DEED4);
                    *(f32 *)(info + 0x10) = roll * *(f32 *)(pvars + 0x140);
                    *(f32 *)(info + 0x14) = roll * *(f32 *)(pvars + 0x148);
                } else {
                    speed = func_0038CEA8((f32 *)(pvars + 0x140));
                    func_0038CF68(offset, offset, speed * func_003824E0(0.0f, 0.2f));
                    *(f32 *)(info + 0x10) = *(f32 *)(pvars + 0x140) + offset[0];
                    *(f32 *)(info + 0x14) = *(f32 *)(pvars + 0x148) + offset[2];
                }
                *(s32 *)(info + 0x18) = func_L30_0034DBA0(D_L32_001DEE94, D_L32_001DEE98);
                particle->size = func_003824E0(D_L32_001DEEB4, D_L32_001DEEB0);
                particle->b3 = emitter[0x10];
                point = D_L32_001DEEC8[func_00382498(0, 2)];
                particle->b2 = *(D_0021FAEC[0] + point);
                if (func_003824E0(0.0f, 1.0f) < 0.5f) {
                    particle->b3 = 0x48;
                    particle->size = particle->size * 1.5f;
                } else {
                    particle->b3 = 0x44;
                }
            }
            age_fraction = func_L03_0034B440((f32)particle->age, (f32)*(s16 *)(info + 8), 1.0f, 1, 0, 0);
            particle->x = particle->x + *(f32 *)(info + 0x10);
            particle->z = particle->z + *(f32 *)(info + 0x14);
            particle->color = func_0038DBD8(age_fraction, *(s32 *)(info + 0x18), D_L32_001DEE90);
            start_rotation = (f32)(*(u16 *)(info + 0xE) & 0xFF);
            end_rotation = start_rotation + D_L32_001DEEAC * (f32)*(s16 *)(info + 8) * (f32)(*(u16 *)(info + 0xE) >> 8) * 0.00390625f;
            roll = func_L03_0034B148(particle->age, *(s16 *)(info + 8), 0.0f);
            particle->alpha = (s32)func_003C4088(start_rotation, end_rotation, roll) % 256;
            particle->size = particle->size * ((f32)particle->age / (f32)(particle->age + 1));
        }
    }
}
/* localdecomp:end func_L32_003B58D0 */
