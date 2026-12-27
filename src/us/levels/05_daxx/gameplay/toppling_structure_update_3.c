#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/globals_gameplay.h"
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L05_0032AD10 */
#include "vu0.h"
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
} TopplingSegmentPosView;
extern struct ParticleTextureLists particle_texture_lists_l05_us;
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 12 to 15 flame particles around the given object with random lifetimes, sizes and a random
 * sign, each with a small outward velocity from a jittered position at height 20.85. */
void toppling_structure_segment_burst_us(TopplingSegmentPosView *p) {
    vu0_v4 a;
    vu0_v4 b;
    s32 n;
    s32 cnt;
    f32 s;
    s32 r;
    struct Particle *q;
    n = rand_int_us(12, 15);
    if (n > 0) {
        cnt = n;
        do {
            a = p->pos;
            vec_jitter_us(&a, 1.85f);
            vec_sub_ba(&b, &a, &p->pos);
            vec_set_length_us(&b, &b, 0.0333333351f);
            vec_jitter_us(&b, 0.0050000004f);
            a.z = 20.85f;
            s = rand_range_us(1.0f, 2.0f) * 210000.0f;
            r = rand_int_us(35, 60);
            q = particle_spawn_flame(&a, &b, r, 0x40B4B4B4, rand_below_us(2) != 0 ? 1 : -1, 12, 0, 0, s, s * 0.5f, 0.003f);
            if (q != 0) {
                q->texture = *particle_texture_lists_l05_us.unk_5C;
                q->blend = 0x44;
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L05_0032AD10 */
