#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_003D04E8 */
__asm__(".extern D_L19_001DEB90, 4");
__asm__(".extern D_L19_001DEB94, 4");
__asm__(".extern D_L19_001DEB98, 4");
__asm__(".extern D_L19_001DEB9C, 4");
__asm__(".extern D_L19_001DEBA0_003D04E8, 4");
__asm__(".extern D_L19_001DEBC0_003D04E8, 4");
__asm__(".extern D_L19_001DEBE0_003D04E8, 4");
__asm__(".extern D_L19_001DEC00_003D04E8, 4");
extern f32 thran_shot_ray_width_us;
extern f32 thran_shot_ray_tail_width_us;
extern f32 thran_shot_ray_length_us;
extern f32 thran_shot_ray_start_width_factor_us;
extern s32 D_L19_001DEBA0_003D04E8;
extern s32 D_L19_001DEBA0_2[] __attribute__((section(".sdata")));
extern f32 D_L19_001DEBC0_003D04E8;
extern f32 D_L19_001DEBE0_003D04E8;
extern s32 D_L19_001DEC00_003D04E8;
extern u8 D_L19_001D66F0_003D04E8[8];
extern void gravity_direction_us(void *, void *, s32);
extern u8 *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Spawns a shot (class 0x1DE0) at pos flying along dir, with its muzzle particles. Stores the
   owner, the damage and a flag that, when zero, halves the push on whatever it hits. Returns the
   moby, or 0. */
struct Moby *shot_spawn_us(void *owner, u8 *pos, vu0_v4 *dir, f32 f, s32 a3) {
    vu0_v4 m;
    vu0_v4 v;
    vu0_v4 r;
    struct Moby *p;
    ThranShotVars *d;
    s32 i;

    gravity_direction_us(pos, &m, 1);
    p = (struct Moby *)moby_spawn_us(0x1DE0, 0x30);
    if (p != 0) {
        d = *(ThranShotVars **)&p->pvar;
        d->unk_10 = 0x190;
        p->update_dist = 0xFF;
        p->draw_dist = 0xFF;
        p->state = 0;
        p->position = *(vu0_v4 *)pos;
        d->dir = *dir;
        d->damage = f;
        d->unk_18 = 0;
        d->unk_14 = 0;
        vec_set_length_us(&v, dir, 1.0f);
        p->matrix[0] = v;
        vec3_cross_us(&p->matrix[1], &p->matrix[0], &m);
        vec_set_length_us(&p->matrix[1], &p->matrix[1], 1.0f);
        vec3_cross_us(&p->matrix[2], &p->matrix[1], &p->matrix[0]);
        p->matrix[0].w = p->matrix[1].w = p->matrix[2].w = 0.0f;
        d->owner = owner;
        d->full_push = a3;
        for (i = 0; i < 10; i++) {
            rand_direction_us(&r, 0.0833333358168602f, 0.1666666716337204f);
            particle_spawn_moving_ray(pos, &r, rand_int_us(10, 0x19), thran_shot_ray_width_us, thran_shot_ray_tail_width_us,
                              thran_shot_ray_length_us, thran_shot_ray_start_width_factor_us, D_L19_001DEBA0_003D04E8, D_L19_001DEBA0_2[1], 0, 0);
        }
        for (i = 0; i < 4; i++)
            particle_spawn_sparkle(pos, 0xE, (&D_L19_001DEBC0_003D04E8)[i], (&D_L19_001DEBE0_003D04E8)[i], (&D_L19_001DEBA0_003D04E8)[i],
                              2, 1, D_L19_001D66F0_003D04E8, 0.0f, 1);
        for (; i < 7; i++)
            particle_spawn_burst(pos, 0x14, (&D_L19_001DEBC0_003D04E8)[i], (&D_L19_001DEBE0_003D04E8)[i], (&D_L19_001DEBA0_003D04E8)[i], 2, 2,
                              D_L19_001D66F0_003D04E8, 0, (&D_L19_001DEC00_003D04E8)[i - 4], 6, 1);
    }
    return p;
}
/* localdecomp:end func_L19_003D04E8 */
