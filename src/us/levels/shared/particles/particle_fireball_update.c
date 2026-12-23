#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00464910 (src/levels/shared/L01_00463538.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_004613A8 */
typedef struct {
    vu0_v4 velocity;
    u32 color0, color1;
    u8 spin, flags, generation, duration;
    f32 endsize;
} FireballData;
typedef struct {
    u8 type, flags, texture, render;
    u32 color;
    u8 spin, render2;
    s16 life;
    f32 size;
    vu0_v4 position;
    FireballData vars;
} FireballParticle;
extern vu0_v4 D_L01_001E2A40_004613A8;
__asm__(".extern D_L01_001DFBCC, 16");
extern f32 frame_load_ratio_l01_us;
void particle_fireball_update_us(u8 *self) {
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_L01_004408C0_004613A8(f32, f32);
    extern s32 func_L01_00440878_004613A8(s32, s32);
    extern void func_L01_00461128_004613A8(void *, void *, u32, u32, s32, s32, s32, f32, s32, f32);
    extern f32 func_003887C8(void *, void *);
    extern u32 func_003894A0(u32, u32, f32);
    extern void fast_subtract_rotations_cf(void *);
    extern void func_00388830(void *, void *, f32);
    FireballParticle *p = (FireballParticle *)self;
    FireballData *s = &p->vars;
    s32 i, second, first;
    u8 *life_pointer;
    u8 *spin_pointer;
    f32 a, b, c, age, root1, root0, discriminant, distance;
    p->spin++;
    if (((s->flags ^ 1) & 1)) {
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(p->position) : "m"(s->velocity) : "vf1", "vf2");
        if (s->flags & 4) s->velocity.z += 0.00272222236f;
        func_003886E8(s, s, (s->flags & 2) ? 0.6f : 0.8f);
        spin_pointer = &s->spin;
        life_pointer = (u8 *)&p->life;
        if (p->life == (s32)(s->duration * 0.85f) && s->generation < 2 && !(s->flags & 4)) {
            vu0_v4 *position = &p->position;
            for (i = 4; i >= 0; i--) {
                s32 life, spin;
                f32 scale, size;
                u8 flags;
                life = (s32)(s->duration * func_L01_004408C0_004613A8(0.9f, 1.1f));
                spin = s->spin;
                scale = func_L01_004408C0_004613A8(0.85f, 1.0f);
                size = s->endsize;
                flags = s->flags;
                func_L01_00461128_004613A8(position, s, s->color0, s->color1, life, spin,
                    s->generation + 1, size, flags, s->velocity.w * scale);
            }
        }
        if (!(s->flags & 4)) {
            f32 size = s->endsize;
            f32 duration = s->duration;
            b = (duration * 8.0f - duration * 3.0f * size) / ((size * 8.0f) * size + size * 8.0f);
            a = (duration * 3.0f + b * 8.0f * size) / (size * -8.0f);
            age = duration - p->life;
            discriminant = sqrt_asm(b * b - a * 4.0f * age);
            root1 = -b + discriminant;
            root0 = -b - discriminant;
            root0 /= a + a;
            root1 /= a + a;
            if (root0 < root1) p->size = root1;
            else p->size = root0;
            distance = func_003887C8(&p->position, &D_L01_001E2A40_004613A8);
            if (distance < 10.0f) p->size *= distance * 0.075f + 0.25f;
        }
        if (s->flags & 2) {
            p->color = func_003894A0(s->color0, 0x0FFFFFFF, (f32)p->life / (f32)s->duration);
        } else {
            p->color = func_003894A0(s->color1, s->color0, (f32)p->life / (f32)s->duration);
        }
        fast_subtract_rotations_cf(spin_pointer);
        if (func_003883C8(life_pointer)) {
            if (s->flags & 2) {
                s32 duration = s->duration * 3;
                p->life = duration;
                s->duration = duration;
                s->flags = (s->flags & ~2) | 4;
                func_00388830(s, s, s->velocity.w * func_L01_004408C0_004613A8(1.6f, 2.0f));
            } else {
                s32 life;
                s->color0 = s->color1;
                s->color1 = p->render == 0x48 ? 0 : 0x0F2F3F3F;
                s->flags |= 1;
                life = func_L01_00440878_004613A8(s->duration * 2, s->duration * 3);
                if (s->flags & 8) life *= 5;
                s->duration = life;
                p->life = (u8)life;
            }
        }
    } else {
        second = (s32)(s->duration * 0.75f) + 1;
        first = (s32)(s->duration * 0.25f) + 1;
        s->velocity.z += 0.000833333354f;
        vec_add_ab(&p->position, &p->position, &s->velocity);
        func_003886E8(s, s, 0.9800000190734863f);
        if (second < p->life) {
            p->color = func_003894A0(s->color1, s->color0, (f32)(p->life - second) / (f32)first);
        } else if (p->render == 0x48) {
            p->life = 0;
        } else {
            p->color = (p->color & 0xFFFFFF) | ((p->life * 15 / second) << 24);
        }
        life_pointer = (u8 *)&p->life;
        if (frame_load_ratio_l01_us > 1.0f) func_003883C8(life_pointer);
        if (func_003883C8(life_pointer)) func_003C7CE0(self);
    }
}
/* localdecomp:end func_L01_004613A8 */
