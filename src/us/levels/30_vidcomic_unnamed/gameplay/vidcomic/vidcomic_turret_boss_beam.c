#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

extern u8 hero_position_us[];
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L30_00347EC0 */
#include "vu0.h"
extern vu0_v4 D_L30_001E9020_00347EC0;
extern f32 vidcomic_turret_boss_beam_length_us;
__asm__(".extern D_L30_001DD348, 4");
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vidcomic_turret_boss_aim_direction(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void vec_jitter_us(void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Fires the boss's beam for one frame: from joint 4 along the head's current aim, in the hero's
   depth plane. Where it hits something it throws flames; it then draws the beam as two quads of
   different widths. */
void vidcomic_turret_boss_beam_us(struct Moby *a0) {
    vu0_v4 dir;
    vu0_v4 from;
    VidcomicBeamDamage s;
    vu0_v4 mtx[4];
    vu0_v4 hit;
    vu0_v4 vel;
    s32 i;
    f32 r;

    moby_joint_matrix_us(a0, 4, mtx);
    from = mtx[3];
    vidcomic_turret_boss_aim_direction(a0, &dir);
    damage_info_fill(&s, a0, 1, 1.0f, &dir);
    s.oclass = a0->oclass;
    vec_set_length_us(&dir, &dir, vidcomic_turret_boss_beam_length_us);
    vec_add_ab(&dir, &dir, &from);
    from.y = ((vu0_v4 *) hero_position_us)->y;
    dir.y = ((vu0_v4 *) hero_position_us)->y;
    if (coll_line_us(&from, &dir, 0, a0, &s)) {
        for (i = 0; i < 2; i++) {
            hit = D_L30_001E9020_00347EC0;
            vec_jitter_us(&hit, 0.3f);
            vel.x = rand_range_us(0.0f, 1.0f * (1.0f / 60.0f));
            vel.y = rand_range_us(0.0f, 1.0f * (1.0f / 60.0f));
            vel.z = rand_range_us(2.0f * (1.0f / 60.0f), 2.0f * (1.0f / 60.0f) + 5.0f * (1.0f / 60.0f));
            {
                s32 n = rand_int_us(0, 2) - 1;

                r = rand_range_us(0.25f, 1.25f) * 210000.0f;
                particle_spawn_flame(&hit, &vel, 0x2D, 0x808080, n, 0x60, 0, 0, r, r * 0.1f, 0.002f);
            }
        }
    }
    fx_beam(&from, &hit, 0x15, 1, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0.3f, 1.0f, 0.0f);
    fx_beam(&from, &hit, 0x15, 1, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0.1f, 1.0f, 0.0f);
}
/* localdecomp:end func_L30_00347EC0 */
