#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `scene_smoke_puff_update`. Constants changed from PAL to NTSC-U: 0.08 ->
 * 0.0666667.
 */
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_004210F0 */
extern struct Moby *moby_array_base_veldin_us;
extern struct Moby *moby_array_end_veldin_us;
extern u32 veldin_scene_mobys_us[];
__asm__(".extern D_L01_001E6FA0, 16");
extern struct Moby *D_001E00A0_sda;
__asm__(".extern D_001E00A0_sda, 4");
extern u8 D_001D6AC0_sda_004210F0;
__asm__(".extern D_001D6AC0_sda_004210F0, 4");
extern f32 vec_distance_xy_us(void *, void *);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);

/* Finds the nearest moby of class 0x19B1 to the hero and, if there is one, spawns a smoke puff
 * particle just below it with randomized parameters. */
void scene_smoke_puff_update_us(void) {
    struct Moby *p = moby_array_base_veldin_us;
    u8 *hero = (u8 *)veldin_scene_mobys_us[0];
    struct Moby *best = 0;
    f32 bd = 9999.0f;
    SmokePuffParams a;
    vu0_v4 va;
    vu0_v4 vb;
    s32 r;
    if (p < moby_array_end_veldin_us) {
        do {
            if (p->oclass == 0x19B1) {
                f32 d = vec_distance_xy_us(hero + 0x10, &p->position);
                if (d < bd) { bd = d; best = p; }
            }
            p++;
        } while (p < D_001E00A0_sda);
    }
    if (best != 0) {
        a = *(SmokePuffParams *)&D_001D6AC0_sda_004210F0;
        a.rgba = 0x20406070;
        a.end_rgba = 0x152030;
        a.life = 0x50;
        a.unk_04 = 120.0f;
        a.unk_08 = 80.0f;
        a.unk_0C = 0.0666666701f;
        r = rand_below_us(0x32);
        va = best->position;
        va.z -= 2.8f;
        qzero(&vb);
        vec_jitter_us(&vb, a.unk_0C);
        vb.z = 0;
        particle_spawn_smoke_puff(&va, &vb, a.rgba, a.end_rgba, a.life, (s32)(a.unk_08 + r), (s32)(a.unk_04 + r), rand_below_us(2));
    }
}
/* localdecomp:end func_L01_004210F0 */
