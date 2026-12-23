#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00524380 (src/levels/shared/L39_00523B68.c) */
/* localdecomp:start func_L39_00523ED8 */
typedef int u128_t_00524380 __attribute__((mode(TI)));
extern void fx_quad_init_upright(void *);
extern f32 rand_range_mp_us(f32, f32);
extern s32 func_0019D650();

/* Finds the first free record of ten in the moby's array and starts it: sets up two tapered quads
 * with random scale, offset, velocity and phase around the given point, copies in the two vectors,
 * and returns. */
void spawn_random_tapered_quad_pair_us(u8 *self, f32 *p, void *a2, void *a3) {
    s32 i, j, off;
    u8 *rec;
    u8 *sub;
    u8 *obj = *(u8 **)(self + 0x68);
    f32 f, g;
    f32 *vec, *vel, *pos;
    s32 *rnd;

    for (i = 0; i < 10; i++) {
        rec = (u8 *)(i * 0x530 + *(s32 *)(obj + 0x60));
        if (*(s32 *)(rec + 0x514) != 0)
            continue;
        rnd = (s32 *)(rec + 0x4E0);
        pos = (f32 *)(rec + 0x500);
        vel = (f32 *)(rec + 0x4F0);
        vec = (f32 *)rec;
        for (j = 0; j < 2; j++) {
            off = j * 0x90;
            sub = rec + off;
            fx_quad_init_upright(rec + (off + 0x2A0));
            fx_quad_init_upright(rec + (off + 0x60));
            f = rand_range_mp_us(0.3f, 0.5f);
            *(f32 *)(sub + 0x64) *= f;
            *(f32 *)(sub + 0x74) *= f;
            *(f32 *)(sub + 0x84) *= f;
            *(f32 *)(sub + 0x94) *= f;
            g = rand_range_mp_us(0.9f, 1.0f);
            *(f32 *)(sub + 0x78) *= g;
            *(f32 *)(sub + 0x98) *= g;
            *(f32 *)(sub + 0x74) *= 0.4f;
            *(f32 *)(sub + 0x94) *= 0.4f;
            vec[0x20 / 4 + j * 4] = p[0] + rand_range_mp_us(-0.1f, 0.1f);
            vec[0x24 / 4 + j * 4] = p[1] + rand_range_mp_us(-0.1f, 0.1f);
            vec[0x28 / 4 + j * 4] = p[2];
            vec[0x2C / 4 + j * 4] = 1.0f;
            vel[j] = rand_range_mp_us(-0.02f, -0.01f);
            pos[j] = rand_range_mp_us(-7.99f, 0.0f);
            rnd[j] = func_0019D650() % 2;
        }
        *(s32 *)(rec + 0x510) = 0;
        *(s32 *)(rec + 0x514) = 1;
        *(s32 *)(rec + 0x518) = 0;
        *(s32 *)(rec + 0x51C) = 0;
        *(u128_t_00524380 *)(rec + 0x10) = *(u128_t_00524380 *)a3;
        *(u128_t_00524380 *)rec = *(u128_t_00524380 *)a2;
        return;
    }
}
/* localdecomp:end func_L39_00523ED8 */
