#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/mp_hero.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0051C768 */
#include "vu0.h"
extern MpTrailProjectileTurn mp_trail_projectile_turn_settings;
extern f32 mp_trail_projectile_damage;
__asm__(".extern D_L39_0024A848, 4");
extern struct MpHero *mp_local_player;
extern vu0_q coll_hit_point_mp;
extern u8 D_L39_0024DE40[];
extern void set_vector_length_xy(void *, void *, f32);
extern s32 timer_tick(void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern s32 collision_hit_material(void);
extern void ball_damage(void *, s32, void *, void *, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void projectile_trail_free(struct Moby *, s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_below_mp(s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_spark_mp(void *, void *, s32, s32, f32);


/* Update of a projectile with a trail: moves it by its velocity, does a line test for damage and
   impact (with an explosion when it hits a surface), and removes it when it times out or leaves
   the world. Then turns it, drags the 16 trail particles behind it with jitter and sometimes
   throws off a spark. Carried over from rac2-decomp's func_PAL_L04_003FD8F0. */
void mp_trail_projectile_update(struct Moby *moby) {
    vu0_v4 prev_pos;
    MpTrailProjectileTurn turn;
    MpTrailProjectileUpdateView damage;
    vu0_v4 back_step;
    vu0_v4 trail_pos;
    vu0_v4 side;
    vu0_v4 spark_vel;
    u8 *position;
    vu0_v4 *prev;
    struct MpTrailProjectileVars *pvars;
    struct MpTrailProjectileParticle *particle;
    s32 hit;
    s32 i;
    void *owner;
    s32 age;
    f32 spacing;
    f32 side_length;

    position = &moby->position;
    prev = &prev_pos;
    pvars = moby->pvar;
    turn = mp_trail_projectile_turn_settings;
    *(vu0_q *)prev = *(vu0_q *)position;
    vec_add_ab(position, position, pvars);
    if (*(f32 *)(position) < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        projectile_trail_free(moby, 0);
        moby_remove(moby);
        return;
    }
    damage.owner = pvars->owner;
    damage.unk_1C = mp_trail_projectile_damage;
    damage.unk_14 = 0x10001;
    damage.unk_20 = 1;
    *(vu0_q *)&damage = *(vu0_q *)&pvars->unk_00;
    set_vector_length_xy(&damage, &damage, 1.0f);
    damage.z = 1.0f;
    damage.w = 5627.9248f;
    damage.unk_18 = 1;
    damage.unk_19 = 1;
    damage.oclass = moby->oclass;
    damage.unk_28 = pvars->unk_60;
    if (timer_tick(&pvars->timer)) {
        projectile_trail_free(moby, 0);
        moby_remove(moby);
        return;
    }
    owner = pvars->owner;
    player_moby_lists_coll_on(mp_local_player ? mp_local_player->team : -1);
    hit = coll_line(prev, position, 0, owner, &damage);
    player_moby_lists_coll_off();
    if (hit != 0) {
        if (collision_hit_material()) {
            *(vu0_q *)(position) = coll_hit_point_mp;
            damage.unk_1C = mp_trail_projectile_damage * 0.5f;
            ball_damage(position, 0, pvars->owner, &damage, 2.0f);
            explosion_spawn(position, 0, 2, 3, 2, 4, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            projectile_trail_free(moby, 0);
            moby_remove(moby);
            return;
        }
        if (pvars->timer > 2) {
            pvars->timer = 2;
        }
    }
    moby->rotation.y = angle_add(moby->rotation.y, turn.b);
    age = pvars->unk_14 - pvars->timer;
    if (age < 11) {
        spacing = (f32)age / 11.0f * 0.15f;
    } else {
        spacing = 0.15f;
    }
    vec_sub_ab(&back_step, &prev_pos, &moby->position);
    vec_set_length(&back_step, &back_step, spacing);
    trail_pos = moby->position;
    if (pvars->unk_1C) {
        ((MpTrailProjectileVarsUnk1C *)pvars->unk_1C)->unk_10 = *(vu0_q *)&trail_pos;
    }
    for (i = 0; i < 16; i++) {
        particle = ((u8 **)pvars->unk_20)[i];
        if (particle) {
            vec_add_ab(&particle->trail_pos, &trail_pos, &back_step);
            trail_pos = particle->trail_pos;
            particle->trail_pos.x += rand_range_signed_mp(0.0f, 0.125f);
            particle->trail_pos.y += rand_range_signed_mp(0.0f, 0.125f);
            particle->trail_pos.z += rand_range_signed_mp(0.0f, 0.125f);
            vec_scale(&back_step, &back_step, 1.05f);
        }
    }
    if (rand_below_mp(5) == 0) {
        vec3_cross(&side, &back_step, D_L39_0024DE40);
        vec_rotate_axis(&side, &side, &back_step, rand_range_signed_mp(0.0f, 3.1415927f));
        side_length = vec_length(&side);
        if (side_length != 0.0f) {
            vec_scale(&spark_vel, &side, rand_range_mp(0.010000001f, 0.040000003f) / side_length);
            particle_spawn_spark_mp(&moby->position, &spark_vel, 0x7F2F4F6F, rand_int_mp(8, 12), 70000.0f);
        }
    }
}
/* localdecomp:end func_L39_0051C768 */
