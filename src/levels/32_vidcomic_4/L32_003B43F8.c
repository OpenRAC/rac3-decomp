#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L32_003B41E8.c, which this file was cut from */
extern s32 D_L32_001DED54;
extern u8 D_L32_001E2440[] __attribute__((section(".sdata")));
extern void func_L32_003B43F8(u8 *, u8 *);

/* localdecomp:start func_L32_003B43F8 */
extern f32 D_L32_001DED60;
__asm__(".extern D_L32_001DED60, 4");
extern f32 D_L32_001DED74;
__asm__(".extern D_L32_001DED74, 4");
extern s32 D_L32_001DED1C;
__asm__(".extern D_L32_001DED1C, 4");
extern s32 D_L32_001DED20;
__asm__(".extern D_L32_001DED20, 4");
extern s32 D_L32_001DED50;
__asm__(".extern D_L32_001DED50, 4");
extern f32 D_L32_001DED8C;
__asm__(".extern D_L32_001DED8C, 4");
extern f32 D_L32_001DED88;
__asm__(".extern D_L32_001DED88, 4");
__asm__(".extern D_L32_001DED54, 4");
extern f32 D_L32_001DED7C;
__asm__(".extern D_L32_001DED7C, 4");
extern f32 D_L32_001DED78;
__asm__(".extern D_L32_001DED78, 4");
extern f32 D_L32_001DED84;
__asm__(".extern D_L32_001DED84, 4");
extern f32 D_L32_001DED80;
__asm__(".extern D_L32_001DED80, 4");
extern f32 D_L32_001DEDC8;
__asm__(".extern D_L32_001DEDC8, 4");
extern f32 D_L32_001DECF0;
__asm__(".extern D_L32_001DECF0, 4");
extern f32 D_L32_001DED70;
__asm__(".extern D_L32_001DED70, 4");
extern f32 D_L32_001DED6C;
__asm__(".extern D_L32_001DED6C, 4");
/* func_L32_003B41E8 with its pointer parameter before the floats (the EABI registers are the same) */
extern void func_L32_003B41E8_003B43F8(void *, void *, f32 *, f32, f32);
extern void func_00382580(void *, f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);

typedef struct {
    u8 *moby;
    s32 pad_4;
    s16 life;
    u16 flags;
    s16 pad_c;
    u16 color;
    f32 t;
    f32 u;
    f32 size;
} P_003B43F8;

typedef struct {
    u8 pad_0[3];
    u8 blend;
    u32 rgba;
    u8 rotation;
    u8 pad_9;
    s16 age;
    f32 size;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S_003B43F8;

/* Particle update for the projectile's trail. On the first frame it places the particle near the
   trail's tail; after that it moves it forward along the arc and animates its size, rotation and
   fade. */
void func_L32_003B43F8(u8 *particle, u8 *info) {
    S_003B43F8 *s = (S_003B43F8 *)particle;
    P_003B43F8 *state = (P_003B43F8 *)info;
    u8 *moby;
    u8 *pvars;
    u8 *emitter;
    f32 size;
    f32 t;
    f32 size_scale;
    f32 speed_scale;
    f32 start_rotation;
    f32 end_rotation;
    u16 spin;
    vu0_v4 arc_pos;
    vu0_v4 next_arc_pos;
    vu0_v4 step;

    if (state == 0)
        return;
    moby = state->moby;
    emitter = D_L32_001E2440;
    if (moby == 0 || emitter == 0)
        return;
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0)
        return;
    if (state->flags & 1) {
        state->t = (*(f32 *)(pvars + 0x34) - *(f32 *)(pvars + 0x3C) * 0.3f < 0.0f) ? 0.0f : *(f32 *)(pvars + 0x34) - *(f32 *)(pvars + 0x3C) * 0.3f;
        func_L32_003B41E8_003B43F8(moby, &arc_pos, &state->t, -1.0f, 0.01f);
        func_00382580(&s->x, 0.0f, D_L32_001DED60);
        vec_add_ab(&s->x, &s->x, &arc_pos);
        s->y += D_L32_001DED74;
        state->u = func_003824E0(0.0f, 1.0f);
        s->rgba = func_0038DBD8(D_L32_001DED50, *(s32 *)(pvars + 0x40) ? D_L32_001DED1C : D_L32_001DED20, func_003824E0(0.0f, 1.0f));
        size = func_003824E0(D_L32_001DED8C, D_L32_001DED88);
        state->size = size;
        s->size = size;
        s->blend = D_L32_001DED54;
    }
    t = func_L03_0034B440(1, 0, 0, (f32)s->age, (f32)state->life, 1.0f);
    size_scale = (1.0f < (1.0f - t) / (1.0f - func_003C4088(D_L32_001DED7C, D_L32_001DED78, state->u)))
        ? 1.0f : (1.0f - t) / (1.0f - func_003C4088(D_L32_001DED7C, D_L32_001DED78, state->u));
    speed_scale = (1.0f < (1.0f - t) / (1.0f - func_003C4088(D_L32_001DED84, D_L32_001DED80, state->u)))
        ? 1.0f : (1.0f - t) / (1.0f - func_003C4088(D_L32_001DED84, D_L32_001DED80, state->u));
    func_L32_003B41E8_003B43F8(moby, &arc_pos, &state->t, -1.0f, 0.01f);
    state->t = (1.0f < state->t + D_L32_001DEDC8 * speed_scale * D_L32_001DECF0) ? 1.0f : state->t + D_L32_001DEDC8 * speed_scale * D_L32_001DECF0;
    func_L32_003B41E8_003B43F8(moby, &next_arc_pos, &state->t, -1.0f, 0.01f);
    vec_sub_ba(&step, &next_arc_pos, &arc_pos);
    vec_add_ab(&s->x, &s->x, &step);
    spin = state->color;
    start_rotation = (f32)(spin & 0xFF);
    end_rotation = start_rotation + (start_rotation + D_L32_001DED70 * (f32)state->life * (f32)(spin >> 8) * 0.00390625f);
    s->rotation = func_003C4088(start_rotation, end_rotation, func_L03_0034B148(s->age, state->life, 0.0f));
    s->size = state->size * size_scale;
    s->rgba = (s->rgba & 0xFFFFFF) | ((s32)(D_L32_001DED6C * size_scale) << 24);
}
/* localdecomp:end func_L32_003B43F8 */
