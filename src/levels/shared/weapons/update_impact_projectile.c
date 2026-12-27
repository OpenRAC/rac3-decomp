#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* declared by functions of L39_0053DA40.c, which this file was cut from */
extern void moby_remove(void *);

/* localdecomp:start func_L39_0053E740 */
#include "vu0.h"


extern s32 coll_hit_moby __attribute__((section(".data")));
extern f32 zero_vector[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AE20, 4");
__asm__(".extern D_L39_0024AE40, 4");
__asm__(".extern D_L39_0024AE44, 4");
extern f32 impact_projectile_spin_degrees;
extern s32 D_L39_0024AE40;
extern s32 D_L39_0024AE44;

extern void ball_damage_pushed(f32, f32, f32, void *, void *, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void gfx_draw_two_layered_sprites(void);

/* Update of a projectile: flies it by its velocity, explodes it with area damage when it hits
   something or after 240 frames, spins it, and in state 1 leaves sparkles and removes it. */
void update_impact_projectile(struct Moby *moby) {
    ImpactProjectileVars *pvars = *(ImpactProjectileVars **)&moby->pvar;
    vu0_v4 next_pos;
    ImpactDamageRecord damage_record;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 size;

    pvars->unk_24 = pvars->unk_24 + 1;
    if (pvars->unk_24 > 240) {
        ball_damage_pushed(0.6f, pvars->radius, 0.0f, moby, &moby->position, 0x10001, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        vec_add_ba(&next_pos, &moby->position, &pvars->unk_00);
        damage_info_fill(&damage_record, moby, 1, pvars->radius, pvars);
        damage_record.unk_1A = *(u16 *)&moby->oclass;
        if (coll_line(&moby->position, &next_pos, 0, moby, &damage_record) != 0 || coll_sphere_push(&moby->position, 0, moby, 0.3f) != 0) {
            if (coll_hit_moby == 0 || coll_hit_moby != pvars->unk_10) {
                ball_damage_pushed(0.6f, pvars->radius, 0.0f, moby, &moby->position, 0x10001, 0, 1, 0);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->position = next_pos;
        vec_scale(&v40, pvars, -0.5f);
        qzero(&v50);
        break;
    case 1:
        size = rand_range_mp(8.0f, 10.0f);
        particle_spawn_sparkle(&moby->position, 12, D_L39_0024AE40, 0, 10, zero_vector, size * 0.3f, size, 0.0f, 0);
        particle_spawn_sparkle(&moby->position, 12, D_L39_0024AE44, 1, -10, zero_vector, size * 0.04f, size * 0.4f, 0.0f, 0);
        moby_remove(moby);
        return;
    }
    vec_rotate_axis(&moby->matrix[2], &moby->matrix[2], &moby->matrix[1], impact_projectile_spin_degrees * 0.017453292f);
    vec_rotate_axis(&moby->matrix[0], &moby->matrix[0], &moby->matrix[1], impact_projectile_spin_degrees * 0.017453292f);
    draw_callback_add(gfx_draw_two_layered_sprites, moby);
}
/* localdecomp:end func_L39_0053E740 */
