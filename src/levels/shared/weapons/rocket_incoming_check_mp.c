#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"


/* localdecomp:start func_L39_0054C7E8 */
#include "vu0.h"
extern struct MpNetworkState mp_network_state;
extern s32 rocket_status_message_id_mp;
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* For a rocket aimed at a local hero: when the rocket is about to reach him, with a clear line,
   sends status 2 to the other players so that the owner's copy homes hard. */
void rocket_incoming_check_mp(struct Moby *rocket, vu0_v4 *target_pos, vu0_v4 *target_velocity, f32 range) {
    RocketIncomingVars *pvars = rocket->pvar;
    vu0_v4 tmp;
    vu0_v4 predicted_rocket;
    vu0_v4 predicted_target;
    RocketStatusMessage msg;
    f32 distance;
    s32 will_hit;

    if (pvars->unk_6D == 0 || pvars->unk_6C != 0) {
        return;
    }
    if (!(range <= pvars->scale * 2.9f)) {
        return;
    }
    vec_scale(&tmp, &pvars->unk_30, pvars->scale * 2.0f);
    vec_add_ba(&predicted_rocket, &rocket->position, &tmp);
    vec_scale(&tmp, target_velocity, 2.0f);
    vec_add_ba(&predicted_target, target_pos, &tmp);
    vec_add_ab(&predicted_target, &predicted_target, &pvars->unk_40);
    if (!(vec_distance(&predicted_target, &predicted_rocket) <= pvars->scale)) {
        return;
    }
    if (coll_line(&predicted_rocket, &predicted_target, 0x12, pvars->unk_58->unk_2524, 0) != 0) {
        return;
    }
    distance = vec_distance(target_pos, &predicted_rocket);
    if (coll_line(&predicted_rocket, target_pos, 0x12, pvars->unk_58->unk_2524, 0) != 0) {
        return;
    }
    will_hit = 0;
    if (distance <= pvars->scale) {
        will_hit = 1;
    } else {
        vec_scale(&tmp, &pvars->unk_30, pvars->scale);
        vec_add_ab(&predicted_rocket, &rocket->position, &tmp);
        if (vec_distance(target_pos, &predicted_rocket) <= pvars->scale) {
            will_hit = 1;
        }
    }
    if (will_hit) {
        msg.unk_00 = pvars->unk_64;
        msg.unk_02 = pvars->unk_68;
        msg.unk_01 = 2;
        if (mp_network_state.offline == 0) {
            dme_send_app(mp_network_state.reliable | 0xC0, mp_network_state.connection, -1, rocket_status_message_id_mp, 3, &msg);
        }
    }
}
/* localdecomp:end func_L39_0054C7E8 */

/* localdecomp:start func_L39_0054CA00 */
#include "vu0.h"



extern f32 bomb_bounce_damping_mp __attribute__((section(".sdata")));
extern f32 bomb_bounce_max_up_dot_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B080, 4");
__asm__(".extern D_L39_0024B084, 4");
extern f32 bomb_gravity_mp;
extern CanisterHitPoint coll_hit_point_mp;
extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));

extern void gravity_up_at_mp(void *a0, void *a1, s32 a2);
extern void func_L19_003B1A70(s32, void *, s32);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 projectile_collide_step_mp(void *, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 moby_get_guber(void *a0);
extern void player_moby_lists_coll_on(s32 a0);
extern void player_moby_lists_coll_off(void);
extern s32 moby_play_sound_mp(s32 index, s32 a1, u8 *a2);
extern s32 mp_blast_spawn(void *, void *, s32, void *, void *);
extern s32 mp_level_has_class_106a(void);
extern u8 *shot_event_find(s32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern void blob_shadow_add(f32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 unk_28;
} RocketIncomingCheckMpData;


/* Per-frame update of a thrown bomb: moves it under gravity, tests for collisions, and in state
   2 explodes it and removes it. It is also removed when it leaves the level bounds (2 to 1021). */
void bomb_update_mp(struct Moby *bomb) {
    BombUpdateBombVars *pvars = *(BombUpdateBombVars **)&bomb->pvar;
    vu0_v4 old_pos[1];
    BombHitFilter filter;
    u8 tmp[16] __attribute__((aligned(16)));
    BombSweep sweep __attribute__((aligned(16)));
    vu0_v4 splash_from[1];
    vu0_v4 normal[1];
    vu0_v4 height_offset[1];
    vu0_q qa, qb;
    s32 restore;
    s32 r;
    struct Moby *hit_moby;
    struct DamageRecord *damage_record;
    u8 *guber;
    u8 *hit_hero;
    vu0_v4 *d;
    struct MpHero *w;
    s32 result;
    s32 id;
    vu0_v4 *opos;

    switch (bomb->state) {
    case 0:
        bomb->state = 1;
    case 1:
        old_pos[0] = bomb->position;
        gravity_up_at_mp(old_pos, tmp, 1);
        opos = &bomb->position;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(pvars->vel));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(bomb->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(bomb->position) : "j"(qa));
        func_L19_003B1A70(pvars->unk_44, pvars, 0);
        restore = 0;
        gravity_up_mp(pvars->unk_50, opos, &pvars->normal);
        vec_scale(&pvars->normal, &pvars->normal, -(bomb_gravity_mp * 0.00040000002f));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->vel));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(pvars->normal));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->vel) : "j"(qa));
        filter.a = 0;
        filter.b = 0x108A;
        sweep.start = old_pos[0];
        sweep.end = bomb->position;
        sweep.vel = pvars->vel;
        sweep.hit = (struct Moby *)bomb;
        sweep.filter = &filter;
        sweep.unk_38 = 2;
        sweep.unk_3C = 0.25f;
        sweep.bomb_bounce_damping = bomb_bounce_damping_mp;
        sweep.bomb_bounce_max_up_dot = bomb_bounce_max_up_dot_mp;
        sweep.unk_48 = 0;
        sweep.unk_4C = 0;
        sweep.unk_58 = 0;
        if (pvars->unk_4C->collision != 0) {
            pvars->unk_4C->collision = 0;
            restore = 1;
        }
        r = projectile_collide_step_mp(&sweep, pvars->unk_50->player_index);
        if (restore) {
            pvars->unk_4C->collision = ((BombHitClass *)pvars->unk_4C->pclass)->collision;
        }
        if (sweep.hit != 0 && sweep.hit == pvars->unk_4C) {
            sweep.start = old_pos[0];
            sweep.end = bomb->position;
            sweep.vel = pvars->vel;
            sweep.filter = &filter;
            sweep.unk_38 = 2;
            sweep.unk_3C = 0.25f;
            sweep.bomb_bounce_damping = bomb_bounce_damping_mp;
            sweep.bomb_bounce_max_up_dot = bomb_bounce_max_up_dot_mp;
            sweep.hit = 0;
            sweep.unk_48 = 0;
            sweep.unk_4C = 0;
            sweep.unk_58 = 0;
        } else if (r == 2) {
            bomb->state = r;
        }
        bomb->position = sweep.end;
        pvars->vel = sweep.vel;
        pvars->velocity = sweep.start;
        if (sweep.hit == 0 || sweep.hit == pvars->unk_4C) {
            break;
        }
        if (((BombHitClass *)sweep.hit->pclass)->unk_46 != 5 && ((BombHitClass *)sweep.hit->pclass)->unk_46 != 9 && !(sweep.hit->mode_flags & 0x4000)) {
            break;
        }
        damage_record = moby_damage_record(sweep.hit);
        guber = (u8 *)moby_get_guber(sweep.hit);
        hit_hero = 0;
        if (guber != 0 && (guber[3] & 0xF) == 0) {
            hit_hero = guber;
        }
        if (hit_hero != 0) {
            gravity_up_mp(hit_hero, &sweep.hit->position, normal);
            d = normal;
        } else {
            vec_set_length(normal, &pvars->normal, -1.0f);
            d = normal;
        }
        splash_from[0] = bomb->position;
        if (damage_record != 0) {
            vec_scale(height_offset, d, damage_record->aim_height);
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(splash_from[0]));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(height_offset[0]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(splash_from[0]) : "j"(qa));
        }
        vec_scale(d, d, -3.0f);
        bomb->state = 2;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(normal[0]));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(splash_from[0]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(normal[0]) : "j"(qa));
        bomb->position = *(vu0_v4 *)&coll_hit_point_mp.pos;
        pvars->velocity = *(vu0_v4 *)&coll_hit_point_mp.dir;
        vec_set_length(&pvars->velocity, &pvars->velocity, 1.0f);
        id = pvars->unk_50->player_index;
        w = mp_player_objects[id];
        hit_moby = sweep.hit;
        id = w != 0 ? w->team : -1;
        player_moby_lists_coll_on(id);
        result = coll_line(splash_from, d, 6, hit_moby, 0);
        player_moby_lists_coll_off();
        if (result != 0) {
            bomb->position = *(vu0_v4 *)&coll_hit_point_mp.pos;
            pvars->velocity = *(vu0_v4 *)&coll_hit_point_mp.dir;
            vec_set_length(&pvars->velocity, &pvars->velocity, 1.0f);
        }
        break;
    case 2:
        moby_play_sound_mp(0, 0, (u8 *)bomb);
        result = mp_blast_spawn(&bomb->position, &pvars->velocity, pvars->damage, pvars->unk_50, &pvars->normal);
        if (result != 0 && mp_level_has_class_106a() != 0) {
            RocketIncomingCheckMpData *t = shot_event_find(pvars->damage);
            if (t != 0) {
                t->unk_28 = result;
            }
        }
        projectile_curve_release(pvars->unk_44);
        moby_remove(bomb);
        return;
    }
    bomb->rotation.x = angle_add(bomb->rotation.x, pvars->angle);
    bomb->rotation.y = angle_add(bomb->rotation.y, pvars->angle2);
    blob_shadow_add(0.2f, bomb);
    if (bomb->position.x < 2.0f || 1021.0f < bomb->position.x ||
        bomb->position.y < 2.0f || 1021.0f < bomb->position.y ||
        bomb->position.z < 2.0f || 1021.0f < bomb->position.z) {
        projectile_curve_release(pvars->unk_44);
        moby_remove(bomb);
    }
}
/* localdecomp:end func_L39_0054CA00 */
