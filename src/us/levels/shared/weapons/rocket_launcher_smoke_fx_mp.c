#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00548E60 (src/levels/shared/L39_00548E60.c): 7 -> 8; 0.12 -> 0.1 */
/* localdecomp:start func_L39_00548548 */
#include "vu0.h"
extern void fast_subtract_rotations_cf(void *);
extern void func_003886E8(void *, void *, f32);
extern s32 rand_below_mp_us(s32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* When the moby's byte at 0xBC is set, spawns four short-lived smoke particles with
 * particle_spawn_smoke and three more of decreasing size at a point ahead of it along its direction
 * vectors. */
void rocket_launcher_smoke_fx_mp(u8 *self) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 vel;
    s32 i;
    s32 j;
    s32 k;
    s32 life;
    f32 size;

    if (self[0xBC] == 0) {
        return;
    }
    fast_subtract_rotations_cf(self + 0xBC);
    func_003886E8(&pos, self + 0xD0, 0.1f);
    vec_add_ba(&pos, &pos, self + 0x10);
    func_003886E8(&off, self + 0xC0, 0.275f);
    vec_add_ab(&pos, &pos, &off);
    func_003886E8(&vel, self + 0xD0, 0.100000009f);
    for (i = 0; i < 4; i++) {
        u8 *p;
        k = rand_below_mp_us(0x10);
        if (rand_below_mp_us(2) != 0) {
            k = -k;
        }
        p = particle_spawn_smoke_us(&pos, 0.04f, 1.0f, 0.9f, k, &vel, 52500.0f, 0x7F204080, 0);
        if (p != 0) {
            u8 *t = p + 0x20;
            *(s16 *)(p + 0xA) = 8;
            p[9] = ((*(s16 *)(self + 0x32) >> 5) << 4) + 4;
            *(s32 *)(t + 4) = 2;
            t[0xA] = 0x7F;
            t[0xB] = p[0xA];
        }
    }
    k = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        u8 *p;
        p = particle_spawn_smoke_us(&pos, 0.02f, 1.0f, 1.0f, k, &vel, size, 0x7FFFFFFF, 0);
        if (p != 0) {
            u8 *t = p + 0x20;
            p[9] = ((*(s16 *)(self + 0x32) >> 5) << 4) + 4;
            *(s16 *)(p + 0xA) = life;
            p[8] = rand_below_mp_us(0xFF);
            *(s32 *)(t + 4) = 2;
            t[0xA] = 0x7F;
            t[0xB] = p[0xA];
        }
        k = -k;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L39_00548548 */
