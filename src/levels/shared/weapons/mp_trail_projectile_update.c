#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0051C768 */
#include "vu0.h"
typedef int Q_0051C768 __attribute__((mode(TI)));
typedef struct { s32 a; f32 b; s32 c; } MpTrailProjectileTurn;
typedef struct {
    f32 x, y, z, w;
    void *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
    s32 pad24;
    s32 f28;
    s32 pad2C;
} __attribute__((aligned(16))) C_0051C768;
extern MpTrailProjectileTurn mp_trail_projectile_turn_settings;
extern f32 mp_trail_projectile_damage;
__asm__(".extern D_L39_0024A848, 4");
extern u8 *mp_local_player;
extern Q_0051C768 coll_hit_point_mp;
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
extern void projectile_trail_free(u8 *, s32);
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
void mp_trail_projectile_update(u8 *moby) {
    vu0_v4 prev_pos;
    MpTrailProjectileTurn turn;
    C_0051C768 damage;
    vu0_v4 back_step;
    vu0_v4 trail_pos;
    vu0_v4 side;
    vu0_v4 spark_vel;
    u8 *position;
    vu0_v4 *prev;
    u8 *pvars;
    u8 *particle;
    s32 hit;
    s32 i;
    void *owner;
    s32 age;
    f32 spacing;
    f32 side_length;

    position = moby + 0x10;
    prev = &prev_pos;
    pvars = *(u8 **)(moby + 0x68);
    turn = mp_trail_projectile_turn_settings;
    *(Q_0051C768 *)prev = *(Q_0051C768 *)position;
    vec_add_ab(position, position, pvars);
    if (*(f32 *)(position) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        projectile_trail_free(moby, 0);
        moby_remove(moby);
        return;
    }
    damage.f10 = *(void **)(pvars + 0x18);
    damage.f1C = mp_trail_projectile_damage;
    damage.f14 = 0x10001;
    damage.f20 = 1;
    *(Q_0051C768 *)&damage = *(Q_0051C768 *)pvars;
    set_vector_length_xy(&damage, &damage, 1.0f);
    damage.z = 1.0f;
    damage.w = 5627.9248f;
    damage.f18 = 1;
    damage.f19 = 1;
    damage.f1A = *(u16 *)(moby + 0xAA);
    damage.f28 = *(s32 *)(pvars + 0x60);
    if (timer_tick(pvars + 0x10)) {
        projectile_trail_free(moby, 0);
        moby_remove(moby);
        return;
    }
    owner = *(void **)(pvars + 0x18);
    player_moby_lists_coll_on(mp_local_player ? *(s32 *)(mp_local_player + 0x2548) : -1);
    hit = coll_line(prev, position, 0, owner, &damage);
    player_moby_lists_coll_off();
    if (hit != 0) {
        if (collision_hit_material()) {
            *(Q_0051C768 *)(position) = coll_hit_point_mp;
            damage.f1C = mp_trail_projectile_damage * 0.5f;
            ball_damage(position, 0, *(void **)(pvars + 0x18), &damage, 2.0f);
            explosion_spawn(position, 0, 2, 3, 2, 4, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            projectile_trail_free(moby, 0);
            moby_remove(moby);
            return;
        }
        if (*(s32 *)(pvars + 0x10) > 2) {
            *(s32 *)(pvars + 0x10) = 2;
        }
    }
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), turn.b);
    age = *(s32 *)(pvars + 0x14) - *(s32 *)(pvars + 0x10);
    if (age < 11) {
        spacing = (f32)age / 11.0f * 0.15f;
    } else {
        spacing = 0.15f;
    }
    vec_sub_ab(&back_step, &prev_pos, moby + 0x10);
    vec_set_length(&back_step, &back_step, spacing);
    *(Q_0051C768 *)&trail_pos = *(Q_0051C768 *)(moby + 0x10);
    if (*(u8 **)(pvars + 0x1C)) {
        *(Q_0051C768 *)(*(u8 **)(pvars + 0x1C) + 0x10) = *(Q_0051C768 *)&trail_pos;
    }
    for (i = 0; i < 16; i++) {
        particle = ((u8 **)(pvars + 0x20))[i];
        if (particle) {
            vec_add_ab(particle + 0x10, &trail_pos, &back_step);
            *(Q_0051C768 *)&trail_pos = *(Q_0051C768 *)(particle + 0x10);
            *(f32 *)(particle + 0x10) += rand_range_signed_mp(0.0f, 0.125f);
            *(f32 *)(particle + 0x14) += rand_range_signed_mp(0.0f, 0.125f);
            *(f32 *)(particle + 0x18) += rand_range_signed_mp(0.0f, 0.125f);
            vec_scale(&back_step, &back_step, 1.05f);
        }
    }
    if (rand_below_mp(5) == 0) {
        vec3_cross(&side, &back_step, D_L39_0024DE40);
        vec_rotate_axis(&side, &side, &back_step, rand_range_signed_mp(0.0f, 3.1415927f));
        side_length = vec_length(&side);
        if (side_length != 0.0f) {
            vec_scale(&spark_vel, &side, rand_range_mp(0.010000001f, 0.040000003f) / side_length);
            particle_spawn_spark_mp(moby + 0x10, &spark_vel, 0x7F2F4F6F, rand_int_mp(8, 12), 70000.0f);
        }
    }
}
/* localdecomp:end func_L39_0051C768 */
