#include "common.h"

/* localdecomp:start func_L32_003A0370 */
#include "vu0.h"

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 D_L32_001DE70C;
extern s32 D_L32_001DE710;
extern f32 D_L32_001DE728;
extern f32 D_L32_001DE724;
extern f32 D_L32_001DE714;
extern s32 D_L32_001DE708;
extern f32 D_L32_001DE720;
extern s32 D_L32_001DE6DC;
extern s32 D_L32_001DE6E8;

__asm__(".extern D_L32_001DE70C, 4");
__asm__(".extern D_L32_001DE710, 4");
__asm__(".extern D_L32_001DE728, 4");
__asm__(".extern D_L32_001DE724, 4");
__asm__(".extern D_L32_001DE714, 4");
__asm__(".extern D_L32_001DE708, 4");
__asm__(".extern D_L32_001DE720, 4");
__asm__(".extern D_L32_001DE6DC, 4");
__asm__(".extern D_L32_001DE6E8, 4");

typedef struct {
    u8 pad0[0x78];
    s32 f78;
    u8 pad7C[0x200 - 0x7C];
    void *orbiters[7];
    s32 ring_state;
} Vars_003A0370;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x68 - 0x20];
    Vars_003A0370 *vars;
} Moby_003A0370;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    s16 fA;
    f32 size;
    vu0_q pos;
} Dst_003A0370;

/* Particle update for the ring boss: a new particle is tied to one of the six orbiters or to the
   boss itself, then each frame it is placed there with a color and size that change as it ages. */
void func_L32_003A0370(Dst_003A0370 *particle, u8 *data) {
    Moby_003A0370 *moby;
    Vars_003A0370 *vars;
    f32 age;
    f32 size;
    s32 active;
    vu0_v4 joint_a;
    vu0_v4 joint_b;

    if (data == 0) {
        return;
    }
    moby = *(Moby_003A0370 **)(data + 0x0);
    active = *(s32 *)(data + 0x4);
    vars = moby->vars;
    if (moby == 0 || active == 0) {
        return;
    }
    if (*(u16 *)(data + 0xA) & 1) {
        if ((u32)(vars->ring_state - 2) < 2 && func_003824E0(0.0f, 1.0f) < 0.5f) {
            *(s16 *)(data + 0xC) = 6;
        } else {
            *(s16 *)(data + 0xC) = func_00382498(0, 5);
        }
        *(s32 *)(data + 0x18) = func_L30_0034DBA0(D_L32_001DE70C, D_L32_001DE710);
        *(f32 *)(data + 0x1C) = func_003824E0(D_L32_001DE728, D_L32_001DE724);
    }
    if (vars->orbiters[*(s16 *)(data + 0xC)] == 0) {
        return;
    }
    age = func_L03_0034B148(particle->fA, *(s16 *)(data + 0x8), 0.0f);
    if (*(s16 *)(data + 0xC) == 6) {
        particle->pos = moby->pos;
    } else {
        func_003C2F58(vars->orbiters[*(s16 *)(data + 0xC)], 0, &joint_a);
        func_003C2F58(vars->orbiters[*(s16 *)(data + 0xC)], 1, &joint_b);
        vec_add_ab(&particle->pos, &joint_a, &joint_b);
        func_0038CE20(&particle->pos, &particle->pos, 0.5f);
    }
    particle->f4 = func_0038DBD8(func_L03_0034B148(particle->fA, *(s16 *)(data + 0x8), D_L32_001DE714), *(s32 *)(data + 0x18), D_L32_001DE708);
    particle->f8 = *(u8 *)(data + 0xE);
    size = func_003C4088(*(f32 *)(data + 0x1C), D_L32_001DE720, age);
    particle->size = size;
    if (vars->ring_state == 0 && *(s16 *)(data + 0xC) == 6) {
        particle->size = size * ((1.0f - (f32)vars->f78 / (f32)D_L32_001DE6DC) * 0.5f);
    }
    if (vars->ring_state == 3 && *(s16 *)(data + 0xC) == 6) {
        particle->size = particle->size * ((1.0f - (f32)vars->f78 / (f32)D_L32_001DE6E8) * 0.5f + 0.5f);
    }
}
/* localdecomp:end func_L32_003A0370 */
