#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/insomniac_museum_records.h"

/*
 * NTSC-U version of `side_fighter_spawn_block_sparks` in
 * src/levels/24_insomniac_museum/gameplay/side_fighter_face_attack_dir.c. Constants changed from
 * PAL to NTSC-U: 0.00288 -> 0.002; 150 -> 180.
 */
#include "vu0.h"
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L24_00356D18 */
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/*
 * Spawns four sparkle particles near joint 7 of the moby, each with a random offset and a velocity
 * based on the moby's vector plus random jitter.
 */
void side_fighter_spawn_block_sparks_us(struct SideFighterSpawnRecord *obj) {
    f32 d[4];
    f32 a[4];
    f32 c[4];
    f32 f;
    s32 n;
    s32 r;

    n = 3;
    do {
        moby_point_position_us(obj, 7, a);
        n--;
        a[0] += rand_range_us(-0.15f, 0.15f);
        a[1] += rand_range_us(-0.15f, 0.15f);
        a[2] += rand_range_us(-0.15f, 0.15f);
        *(vu0_q *)c = *(vu0_q *)&obj->unk_C0;
        vec_set_length_us(c, c, 0.5f);
        vec_add_ab(a, a, c);
        *(vu0_q *)d = *(vu0_q *)&obj->unk_C0;
        d[0] += rand_range_us(-0.07f, 0.07f);
        d[1] += rand_range_us(-0.07f, 0.07f);
        d[2] += rand_range_us(0.0f, 0.3f);
        vec_set_length_us(d, d, rand_range_us(0.05f, 0.2f));
        f = rand_range_us(0.15f, 0.3f);
        r = rand_below_us(2);
        if (r == 0)
            r = r - 1;
        particle_spawn_sparkle(a, 0xB4, 0x7F007FFF, 0, r, d, f * 0.1f, f, 0.00200000009f, 0);
    } while (n >= 0);
}
/* localdecomp:end func_L24_00356D18 */
