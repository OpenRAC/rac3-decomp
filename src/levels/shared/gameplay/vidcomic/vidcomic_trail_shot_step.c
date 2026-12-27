#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L32_0034A2D0 */

extern s32 vidcomic_trail_color_first;
extern s32 vidcomic_trail_color_second;
extern f32 D_L32_001DD020;
extern s32 D_L32_001DD024;
extern f32 vidcomic_trail_emit_rate;
extern f32 vidcomic_trail_z_spread;
extern f32 D_L32_001DD030;
extern f32 vidcomic_trail_speed_scale;
extern f32 vidcomic_trail_x_spread;
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(GatlingVec4 *, GatlingVec4 *, f32);
extern s32 rand_color_between(s32, s32);
extern void particle_spawn_sprite(GatlingVec4 *, GatlingVec4 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits a trail of sprites from a moby: adds the emit rate to the accumulator at pvars +0x1C
   and, for each whole unit, spawns one sprite near the moby's position, moving along the pvars
   velocity, with random color and spin. */
void vidcomic_trail_shot_emit_trail(struct Moby *moby) {
    GatlingVec4 pos;
    GatlingVec4 vel;
    struct VidcomicTrailShotEmitTrailVars *pvars;
    s32 color;
    s32 spin;

    pvars = moby->pvar;
    pvars->unk_1C += vidcomic_trail_emit_rate;
    while (pvars->unk_1C > 1.0f) {
        *(f32 *)&pvars->unk_1C -= 1.0f;
        pos.q = *(vu0_q *)&moby->position;
        pos.f[0] += rand_range(-vidcomic_trail_x_spread, 0.0f);
        pos.f[2] += rand_range(-vidcomic_trail_z_spread, vidcomic_trail_z_spread);
        vel.q = *(vu0_q *)&pvars->unk_00;
        vec_scale(&vel, &vel, vidcomic_trail_speed_scale);
        color = rand_color_between(vidcomic_trail_color_first, vidcomic_trail_color_second);
        spin = rand_int(-4, 4);
        particle_spawn_sprite(&pos, &vel, D_L32_001DD024, color, spin, 128, 0, D_L32_001DD030, 0.0f, rand_range(-D_L32_001DD020, D_L32_001DD020), 0);
    }
}
/* localdecomp:end func_L32_0034A2D0 */

/* localdecomp:start func_L32_0034A428 */
/* Clears the pvars words from +0x10 to +0x24. */
void vidcomic_trail_shot_clear_state(struct Moby *moby) {
    struct VidcomicTrailShotClearVars *pvars = moby->pvar;
    s32 i;
    for (i = 2; i >= 0; i--) {
        ((s32 *)pvars)[4 + i] = 0;
    }
    pvars->unk_1C = 0;
    pvars->unk_20 = 0;
    pvars->unk_24 = 0;
}
/* localdecomp:end func_L32_0034A428 */

/* localdecomp:start func_L32_0034A460 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x20];
    s32 flags;
    u8 pad24[0xC];
} VidcomicTrailShotDamage;
extern struct Hero hero;
extern f32 D_L32_001DD040;
/* the loop's three limits, reached through $gp (addiu $a3, $gp, 0x7E8): the default assembler
 * only does that for an extern it knows to be 8 bytes or less */
__asm__(".extern D_L32_001DD098, 8");
extern f32 D_L32_001DD098[] __attribute__((section(".sdata")));
extern GatlingVec4 vidcomic4_coll_hit_point;
extern void vec_set_length(GatlingVec4 *, GatlingVec4 *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
/* Moves the moby one step by the x and z velocity in its pvars, while three values at pvars
   +0x10 grow towards their limits. If the path hits something, puts the moby at the hit point
   and returns 1; otherwise returns 0. */
s32 vidcomic_trail_shot_step(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct VidcomicTrailShotStepVars *pvars = moby->pvar;
    GatlingVec4 start;
    GatlingVec4 end;
    GatlingVec4 direction;
    VidcomicTrailShotDamage damage;
    f32 *value;
    f32 *limit;
    f32 step;
    s32 i;

    qzero(&direction);
    direction.f[2] = pvars->unk_08;
    direction.f[0] = pvars->unk_00;
    vec_set_length(&direction, &direction, 1.0f);
    damage_info_fill(&damage, hero.body_moby, 0x10000, 1.0f, &direction);
    damage.flags |= 1;
    end.q = start.q = *(vu0_q *)&moby->position;
    end.f[2] += pvars->unk_08;
    end.f[0] += pvars->unk_00;
    step = D_L32_001DD040;
    value = (f32 *)((u8 *)pvars + 0x10);
    limit = D_L32_001DD098;
    for (i = 2; i >= 0; i--) {
        f32 t = *value + step;
        f32 l = *limit;
        f32 r;
        if (l > t) {
            r = t;
        } else {
            r = l;
        }
        *value = r;
        value++;
        limit++;
    }
    if (coll_line(&start, &end, 0x10, hero.body_moby, &damage) != 0) {
        *(vu0_q *)&moby->position = vidcomic4_coll_hit_point.q;
        return 1;
    }
    *(vu0_q *)&moby->position = end.q;
    return 0;
}
/* localdecomp:end func_L32_0034A460 */
