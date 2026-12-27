#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"
#include "structs/globals_weapons.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0066E378 */
#include "vu0.h"


typedef struct {
    vu0_v4 r[4];
} M_0066E378;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    M_0066E378 mat;
} Mo_0066E378;

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
/* the spawn call: ABI-identical to the callee's (.., s32, u32, f32, f32); with the colour last the
   colour load is scheduled after the float arguments, as in retail */
extern u8 *laser_bolt_spawn(void *, void *, void *, s32, void *, s32, f32, f32, u32);
extern void throw_velocity_solve_mp(void *, void *, void *, void *, void *, f32, f32, f32, f32);
extern u8 *deploy_canister_spawn_mp(s32, void *, void *, s32, s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern u8 *moby_get_guber(void *);
extern u8 *vehicle_find_by_moby(void *);
extern void hover_vehicle_fire_missile(void *, void *, s32);
extern void hover_vehicle_drop_bomb(void *, void *, s32);
extern void vehicle_type2_shot_replay(void *, void *, s32, s32, s32, s32);
extern vu0_v4 vehicle_type0_muzzle_offsets[] __attribute__((section(".sdata")));
extern f32 vehicle_type0_bolt_damage;
extern f32 vehicle_type0_turret_bolt_damage;
extern s32 vehicle_type0_bolt_lifetime;
extern s32 vehicle_type0_turret_bolt_lifetime;
extern f32 vehicle_type0_shot_lead;


__asm__(".extern D_L39_0024AB3C, 4");

/* Replays a remote player's shot from its event record: launches the projectile or calls the
   firing routine that matches the event kind, aiming kinds 6 and 7 ahead of the target when
   there is one. */
void shot_event_replay(void *unused, struct ShotEventReplayRecord2 *shot, struct Moby *target) {
    vu0_v4 launch_pos;
    vu0_v4 forward;
    vu0_v4 launch_velocity;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    M_0066E378 joint_matrix;
    Mo_0066E378 aim_point;
    vu0_v4 aim_at;
    vu0_v4 target_velocity;
    s32 flags;
    struct ShotEventReplayShooter *shooter;
    void *sound_source;
    s32 target_index;
    f32 distance;

    target_index = -1;
    shooter = shot->shooter;
    sound_source = shooter->sound_source;
    qzero(&forward);
    forward.x = 1.0f;
    flags = 0x80000000;
    vec_rotate_by_matrix(&forward, &forward, &shooter->unk_20);
    if (sound_source == 0) {
        return;
    }
    switch ((s16)shot->state) {
    case 5: {
        struct ShotEventReplayRecord *g = shooter->unk_2528;

        if (g == 0) {
            break;
        }
        moby_joint_matrix(g->moby, 2, &joint_matrix);
        aim_point.pos = *(vu0_v4 *)&shot->velocity;
        launch_pos = joint_matrix.r[3];
        aim_point.mat = joint_matrix;
        throw_velocity_solve_mp(0, &launch_velocity, &launch_pos, &aim_point, &aim_point, 0.0f, 0.0f, 0.94000006f, 0.008f);
        shot->unk_28 = deploy_canister_spawn_mp((s32)((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby, &launch_pos, &launch_velocity,
                                                  shot->unk_58, shooter->thrower_moby, (s32)shooter);
        moby_play_sound_mp(0, 0, sound_source);
        break;
    }
    case 6: {
        struct ShotEventReplayRecord *g = shooter->unk_2528;
        u8 *q;
        struct Moby *r;

        if (g == 0) {
            break;
        }
        q = g->unk_2D8;
        if (q != 0) {
            target_index = ((ShotEventReplayData *)q)->unk_2544;
        }
        vec_rotate_by_matrix(&muzzle, &vehicle_type0_muzzle_offsets[g->unk_2FE], (u8 *)g->moby + 0xC0);
        vec_add_ab(&muzzle, &muzzle, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby + 0x10);
        if (target != 0) {
            struct DamageRecord *sz;
            u8 *t;
            u8 *x;

            distance = 0.1f;
            sz = moby_damage_record(target);
            if (sz != 0) {
                distance = sz->aim_height;
            }
            vec_scale(&aim_at, &target->matrix[2], distance);
            vec_add_ba(&aim_at, &target->position, &aim_at);
            vec_sub_ab(&velocity, &aim_at, &muzzle);
            distance = vec_length(&velocity);
            qzero(&target_velocity);
            t = moby_get_guber(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                target_velocity = ((ShotEventReplayDataView *)x)->target_velocity;
            } else if (target->oclass == 0x107C) {
                target_velocity = ((ShotEventReplayTarget *)vehicle_find_by_moby(target))->target_velocity;
            }
            if (0.0f < distance) {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead / distance);
                vec_scale(&velocity, &velocity, (((struct ShotEventReplayRecord4 *)shooter->unk_2528)->unk_310 + 1.8000001f) / distance);
            } else {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead);
                vec_scale(&velocity, &velocity, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->unk_310 + 1.8000001f);
            }
            vec_add_ab(&velocity, &velocity, &target_velocity);
        } else {
            struct ShotEventReplayRecord *h = shooter->unk_2528;
            struct ShotEventReplayRecord *m = h->moby;

            dir_from_angles(&velocity, h->unk_310 + 1.8000001f, m->yaw, -(m->unk_F4 + 0.03f));
        }
        moby_play_sound_mp(3, 0, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby);
        r = (struct Moby *)laser_bolt_spawn(&muzzle, &velocity, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby, 1, &flags, target_index,
                              4.0f, vehicle_type0_bolt_damage, shot->unk_58);
        shot->unk_28 = r;
        if (r != 0) {
            s32 n = vehicle_type0_bolt_lifetime;

            r->guber = shooter->ratchet;
            ((struct ShotEventReplayRecord3 *)((struct Moby *)shot->unk_28)->pvar)->unk_24 = (n * 5 + 2) / 6;
            ((struct ShotEventReplayRecord3 *)((struct Moby *)shot->unk_28)->pvar)->unk_28 = 1.0f / (f32)n;
        }
        ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->unk_2FE ^= 1;
        break;
    }
    case 7: {
        struct ShotEventReplayRecord *g = shooter->unk_2528;
        u8 *q;
        struct Moby *r;

        if (g == 0) {
            break;
        }
        q = g->unk_2DC;
        if (q != 0) {
            target_index = ((ShotEventReplayData *)q)->unk_2544;
        }
        moby_point_position(g->moby, g->unk_2FF ? 0x12 : 0x11, &muzzle);
        if (target != 0) {
            struct DamageRecord *sz;
            u8 *t;
            u8 *x;

            distance = 0.1f;
            sz = moby_damage_record(target);
            if (sz != 0) {
                distance = sz->aim_height;
            }
            vec_scale(&aim_at, &target->matrix[2], distance);
            vec_add_ba(&aim_at, &target->position, &aim_at);
            vec_sub_ab(&velocity, &aim_at, &muzzle);
            distance = vec_length(&velocity);
            qzero(&target_velocity);
            t = moby_get_guber(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                target_velocity = ((ShotEventReplayDataView *)x)->target_velocity;
            } else if (target->oclass == 0x107C) {
                target_velocity = ((ShotEventReplayTarget *)vehicle_find_by_moby(target))->target_velocity;
            }
            if (0.0f < distance) {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead / distance);
                vec_scale(&velocity, &velocity, (((struct ShotEventReplayRecord4 *)shooter->unk_2528)->unk_310 + 1.8000001f) / distance);
            } else {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead);
                vec_scale(&velocity, &velocity, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->unk_310 + 1.8000001f);
            }
            vec_add_ab(&velocity, &velocity, &target_velocity);
        } else {
            velocity = *(vu0_v4 *)&shot->velocity;
        }
        moby_play_sound_mp(3, 0, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby);
        r = (struct Moby *)laser_bolt_spawn(&muzzle, &velocity, ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby, 1, &flags, target_index,
                              4.0f, vehicle_type0_turret_bolt_damage, shot->unk_58);
        shot->unk_28 = r;
        if (r != 0) {
            s32 n = vehicle_type0_turret_bolt_lifetime;

            r->guber = shooter->ratchet;
            ((struct ShotEventReplayRecord3 *)((struct Moby *)shot->unk_28)->pvar)->unk_24 = (n * 5 + 2) / 6;
            ((struct ShotEventReplayRecord3 *)((struct Moby *)shot->unk_28)->pvar)->unk_28 = 1.0f / (f32)n;
        }
        ((struct ShotEventReplayRecord4 *)shooter->unk_2528)->unk_2FF ^= 1;
        break;
    }
    /* Kinds 8 and above hand the shot to the vehicle weapon routines. */
    case 8:
        if ((u8 *)shooter->unk_2528 != 0) {
            hover_vehicle_fire_missile(((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby, &shot->velocity, shot->unk_58);
        }
        break;
    case 9:
        if ((u8 *)shooter->unk_2528 != 0) {
            hover_vehicle_drop_bomb(((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby, &shot->velocity, shot->unk_58);
        }
        break;
    case 10:
    case 11:
        if ((u8 *)shooter->unk_2528 != 0) {
            vehicle_type2_shot_replay(((struct ShotEventReplayRecord4 *)shooter->unk_2528)->moby, &shot->velocity, shot->unk_58,
                              (s16)shot->state, shooter->style, shooter->ratchet);
        }
        break;
    }
}
/* localdecomp:end func_L39_0066E378 */

/* localdecomp:start func_L39_0066EAA8 */
#include "vu0.h"


extern struct ShotEventActiveList *shot_event_active_list;
extern struct ShotEventActiveList *shot_event_free(struct ShotEventActiveList *);

/* Updates every active shot event: counts down a local shot's lifetime, replays a remote one
   once, then waits for the projectile to disappear (or 251 frames) and frees the record. */
void shot_events_update(void)
{
    struct ShotEventActiveList *shot;
    vu0_v4 muzzle;
    vu0_v4 offset;
    u8 *target_moby;
    s32 value;
    long done = 3;

    shot = shot_event_active_list;
    while (shot != 0) {
        switch (shot->state) {
        case 0:
            if (--shot->timer <= 0) {
                shot->state = 1;
            }
            shot = shot->next;
            break;
        case 1:
            if (shot->moby != 0) {
                value = shot->spawned;
                if (value == 0) {
                    muzzle = *(vu0_v4 *)&((struct Moby *)shot->moby)->free_until;
                    vec_scale(&offset, shot->moby + 0x40, 0.5f);
                    vec_add_ab(&muzzle, &muzzle, &offset);
                    vec_scale(&offset, shot->moby + 0x20, 0.5f);
                    vec_add_ab(&muzzle, &muzzle, &offset);
                    target_moby = 0;
                    if (shot->own_a != 0) {
                        target_moby = shot->own_a->target;
                    }
                    if (shot->own_b != 0) {
                        target_moby = shot->own_b->target;
                    }
                    if (shot->own_c != 0) {
                        target_moby = shot->own_c->target;
                    }
                    shot_event_replay(&muzzle, (u8 *)shot, target_moby);
                }
                value = 2;
                shot->state = value;
            }
            shot = shot->next;
            break;
        case 2:
            if (++shot->timer >= 0xFB || shot->unk_28 == 0) {
                shot->state = done;
            } else if (shot->unk_28->unk_20 == 0xFE) {
                shot->state = done;
            } else if (shot->unk_28->unk_20 == 0xFD) {
                shot->state = done;
            }
            shot = shot->next;
            break;
        case 3:
            shot = shot_event_free(shot);
            break;
        }
    }
}
/* localdecomp:end func_L39_0066EAA8 */
