#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_0035E8F0 (src/levels/shared/L05_0035D560.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0035D6E0 */
typedef struct { s32 mask; s32 bits; s32 hit; f32 time; } BreakablePart;
typedef struct { s32 pad[0x90 / 4]; BreakablePart e[8]; } BreakablePartsVars;
extern void moby_set_state(void *, s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_L05_003F6048(void);
extern void func_003BF4F8(void *, void *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_00388830(void *, void *, f32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_003BD360(void *);
extern void moby_colour_pulse_update_us(void *, void *);

void breakable_parts_update(u8 *a0)
{
    u8 *q = *(u8 **)(a0 + 0x68);
    BreakablePartsVars *s = (BreakablePartsVars *)q;
    u8 *t;
    f32 f;
    s32 sh;
    s32 i;
    s32 j;
    s32 bit;
    vu0_v4 v;

    switch (a0[0x20]) {
    case 0:
        *(s32 *)(a0 + 0x9C) = 0;
        *(u16 *)(a0 + 0x7C) = 0;
        for (i = 0; i < q[0x80]; i++) {
            if (s->e[i].mask != 0 && 0.0f < s->e[i].time)
                *(u16 *)(a0 + 0x7C) |= 1 << i;
        }
        if (q[0x84] != 0)
            *(u16 *)(a0 + 0x34) |= 0x8000;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        t = damage_queue_get(a0, -1, 0);
        f = moby_hit_damage_us(a0, t);
        if (t != 0 && f != 0.0f) {
            sh = -1;
            if (coll_sphere_push(t, 0.1f, 1, *(void **)(t + 0x20)))
                sh = func_L05_003F6048();
            for (j = 0; j < q[0x80]; j++) {
                if (!((s->e[j].mask >> sh) & 1))
                    continue;
                if (s->e[j].hit & *(u16 *)(a0 + 0x7C))
                    continue;
                func_003BF4F8(a0, q + 0x70);
                s->e[j].time -= *(f32 *)(t + 0x2C);
                if (s->e[j].time <= 0.0f) {
                    s->e[j].time = 0.0f;
                    *(s32 *)(a0 + 0x9C) |= s->e[j].bits;
                    small_blast_spawn_us(a0, t, -1, 0.5f, 13.0f);
                    if ((s8)q[0x82] != -1)
                        func_0039FE80((s8)q[0x82], 0, a0);
                    func_00388830(&v, t + 0x10, 0.0666666701f);
                    bit = 1 << j;
                    func_L01_0044ED60(a0, bit, &v, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                    *(u16 *)(a0 + 0x7C) &= ~bit;
                    while (q[0x80] != 0 && s->e[q[0x80] - 1].time == 0.0f)
                        q[0x80]--;
                }
                a0[0xA8] = 0xFF;
                break;
            }
        }
        a0[0xA8] = 0xFF;
        if (q[0x80] == 0 && q[0x83] != 0) {
            if ((s8)q[0x81] != -1)
                func_0039FE80((s8)q[0x81], 0, a0);
            explosion_l04_spawn(a0 + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
            func_003BD360(a0);
            return;
        }
        break;
    case 2:
        break;
    }
    moby_colour_pulse_update_us(a0, q + 0x70);
}
/* localdecomp:end func_L05_0035D6E0 */
