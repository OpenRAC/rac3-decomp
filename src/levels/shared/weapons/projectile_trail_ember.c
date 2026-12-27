#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* declared by functions of L39_00528D28.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);

/* localdecomp:start func_L39_00528EE8 */
#include "vu0.h"
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 mp_rand(void);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *trail_ember_texture_mp[];
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 pos[4];
    /* 0x20 */ u8 pad20[0x68 - 0x20];
    /* 0x68 */ TrailEmberProjectileVars *pvars;
} TrailEmberProjectile;

/* Spawns one drifting ember behind a projectile, at a random point along its last movement; half
   the time dark and fast, otherwise colored. */
void projectile_trail_ember(void *moby, void *arg2) {
    TrailEmberProjectile *projectile = moby;
    f32 *move = arg2;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    TrailEmberProjectileVars *pvars = projectile->pvars;
    f32 speed;
    s32 n;
    s32 a;
    s32 color;
    s32 cnt;
    struct Particle *particle;

    speed = rand_range_mp(200.0f, 1000.0f);
    n = (s32)rand_range_signed_mp(1.0f, 3.0f);
    *(vu0_q *)point = 0;
    point[0] = rand_range_mp(-1.0f, 1.0f);
    point[1] = rand_range_mp(-1.0f, 1.0f);
    point[2] = rand_range_mp(-1.0f, 1.0f);
    *(vu0_q *)velocity = *(vu0_q *)point;
    vec_set_length(velocity, velocity, rand_range_mp(0.1f, 0.2f) * 0.020000001f);
    vec_set_length(point, move, -rand_range_mp(0.002f, 0.020000001f));
    vec_add_ab(velocity, velocity, point);
    vec_set_length(point, move, rand_range_mp(0.0f, 1.0f) * pvars->unk_38);
    vec_add_ab(point, point, projectile->pos);
    if (mp_rand() & 1) {
        a = 0x40;
        color = 0;
        speed += speed;
    } else {
        a = 0x7F;
        color = 0x406080;
    }
    cnt = rand_int_mp(0x1C, 0x28);
    particle = particle_spawn_ember(point, velocity, (cnt * 5 + 2) / 6, a, color, n, 273000.0f, speed, 1.0f, 0.0f, 0.0f);
    if (particle != 0) {
        particle->texture = *trail_ember_texture_mp[0];
        particle->blend = (a == 0x7F) ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L39_00528EE8 */

/* localdecomp:start func_L39_00529130 */
__asm__(".extern D_L39_0024CE1C, 16");
__asm__(".extern D_L39_0024112C, 16");
extern struct MpHero *mp_local_player;
extern s32 frame_count_mp;
extern struct CollResult coll_result;
__asm__(".extern D_001D5A10_sda, 4");
__asm__(".extern D_L39_0024AA78, 4");
__asm__(".extern D_L39_0024AA7C, 4");
__asm__(".extern D_L39_0024AA80, 4");
extern s32 *D_001D5A10_sda;
extern f32 homing_l39_turn_damping;
extern f32 homing_l39_turn_accel;
extern f32 homing_l39_turn_max_speed;
extern void vehicle_shot_l18_draw_glow(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring_step(f32, f32, f32, f32, f32, f32 *);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern void projectile_trail_ember(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void explosion_spawn_lod_mp(struct Moby *, void *, void *, f32, f32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);

/* Update of the homing projectile: grows it, eases its speed and turns it toward its target
   point, moves it and tests the path for a hit, exploding on a moby or a flagged surface. It is
   removed on impact, when a coordinate goes negative or when its timer runs out. */
void homing_l39_projectile_update(struct Moby *moby) {
    VehicleShotUpdateVars *pvars;
    vu0_q path[2];
    vu0_v4 v;
    HomingShotDamageInfo hit_record;
    vu0_v4 w;
    s32 hit;
    s32 a;
    struct Moby *t;
    struct Moby *tgt;
    struct Moby *t2;
    vu0_q *src;
    vu0_v4 *pw;
    vu0_q *pos;
    f32 k;

    if (moby == 0 || (pvars = moby->pvar) == 0) {
        return;
    }
    moby->scale += (moby->pclass->scale - moby->scale) * 0.0600000024f;
    pvars->length += (1.2f - pvars->length) * 0.120000005f * 1.44f;
    draw_callback_add(vehicle_shot_l18_draw_glow, moby);
    vec_sub_ba(&v, &pvars->unk_10, &moby->position);
    moby->rotation.z = angle_spring_step(moby->rotation.z, fast_atan2(v.x, v.y),
                               homing_l39_turn_accel, homing_l39_turn_damping, homing_l39_turn_max_speed, &pvars->unk_3C);
    moby->rotation.y = angle_spring_step(moby->rotation.y, -fast_atan2(vec_length_xy(&v), v.z),
                               homing_l39_turn_accel, homing_l39_turn_damping, homing_l39_turn_max_speed, &pvars->unk_40);
    vec_sub_ab(&v, &pvars->unk_10, &pvars->pos);
    if (vec_length(&v) < 6.0f) {
        pvars->unk_44 *= vec_length(&v) / 6.0f;
    } else {
        pvars->unk_44 += 0.120000005f;
    }
    dir_from_angles(&path[1], pvars->length, moby->rotation.z, -moby->rotation.y);
    if (moby->in_view != 0 && (*D_001D5A10_sda < 3 || (frame_count_mp & 1))) {
        projectile_trail_ember(moby, &path[1]);
    }
    pos = &moby->position;
    path[0] = *(vu0_q *)&moby->position;
    vec_add_ab(&pvars->pos, &pvars->pos, &path[1]);
    *(vu0_q *)&moby->position = pvars->pos;
    if (((vu0_v4 *) &moby->position)->x < 0.0f || ((vu0_v4 *) &moby->position)->y < 0.0f || ((vu0_v4 *) &moby->position)->z < 0.0f) {
        moby_remove(moby);
        return;
    }
    hit_record.moby = moby;
    hit_record.unk_14 = 0x1030001;
    hit_record.damage = pvars->damage;
    hit_record.unk_20 = 1;
    hit_record.unk_00 = path[1];
    set_vector_length_xy(&hit_record, &hit_record, 1.0f);
    ((vu0_v4 *) &hit_record.unk_00)->z = 1.0f;
    ((vu0_v4 *) &hit_record.unk_00)->w = 5627.9248f;
    hit_record.unk_18 = 3;
    hit_record.unk_19 = 3;
    hit_record.oclass = moby->oclass;
    hit_record.unk_28 = pvars->unk_60;
    a = -1;
    tgt = pvars->moby;
    if (mp_local_player != 0) {
        a = mp_local_player->team;
    }
    player_moby_lists_coll_on(a);
    hit = coll_line(path, pos, 0, tgt, (s32)&hit_record);
    player_moby_lists_coll_off();
    if (hit != 0) {
        t = coll_result.moby;
        if ((t != 0 && t != pvars->moby && t->oclass != 0x15A5) || coll_result.surface > 0) {
            src = &*(vu0_q *)&coll_result.pos;
            *(vu0_q *)&moby->position = *src;
            dir_from_angles(&path[1], pvars->length, moby->rotation.z, -moby->rotation.y);
            pw = &w;
            vec_reflect((f32 *)pw, (f32 *)&path[1], (f32 *)&*(vu0_q *)&coll_result.normal);
            vec_set_length(pw, pw, 0.0400000028f);
            k = 1.5f;
            t2 = coll_result.moby;
            if (t2 != 0 && t2 != pvars->moby && t2->oclass != 0x15A5) {
                k = 2.5f;
            }
            explosion_spawn_lod_mp(pvars->moby, pw, pos, k, pvars->damage);
            moby_remove(moby);
            return;
        }
    }
    if (timer_tick(pvars->unk_34) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L39_00529130 */
