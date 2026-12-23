#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066E378 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0066E378;

typedef struct {
    V_0066E378 r[4];
} M_0066E378;

typedef struct {
    u8 pad0[0x10];
    V_0066E378 pos;
    u8 pad20[0xC0 - 0x20];
    M_0066E378 mat;
} Mo_0066E378;

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern u8 *moby_damage_record(void *);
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
extern V_0066E378 vehicle_type0_muzzle_offsets[] __attribute__((section(".sdata")));
extern f32 vehicle_type0_bolt_damage;
extern f32 vehicle_type0_turret_bolt_damage;
extern s32 vehicle_type0_bolt_lifetime;
extern s32 vehicle_type0_turret_bolt_lifetime;
extern f32 vehicle_type0_shot_lead;
__asm__(".extern D_L39_0024AB3C, 4");

/* Replays a remote player's shot from its event record: launches the projectile or calls the
   firing routine that matches the event kind, aiming kinds 6 and 7 ahead of the target when
   there is one. */
void shot_event_replay(void *unused, u8 *shot, u8 *target) {
    V_0066E378 launch_pos;
    V_0066E378 forward;
    V_0066E378 launch_velocity;
    V_0066E378 muzzle;
    V_0066E378 velocity;
    M_0066E378 joint_matrix;
    Mo_0066E378 aim_point;
    V_0066E378 aim_at;
    V_0066E378 target_velocity;
    s32 flags;
    u8 *shooter;
    void *sound_source;
    s32 target_index;
    f32 distance;

    target_index = -1;
    shooter = *(u8 **)(shot + 0x4C);
    sound_source = *(void **)(shooter + 0x450);
    qzero(&forward);
    forward.x = 1.0f;
    flags = 0x80000000;
    vec_rotate_by_matrix(&forward, &forward, shooter + 0x20);
    if (sound_source == 0) {
        return;
    }
    switch ((s16)*(u16 *)(shot + 0x34)) {
    case 5: {
        u8 *g = *(u8 **)(shooter + 0x2528);

        if (g == 0) {
            break;
        }
        moby_joint_matrix(*(void **)(g + 0x2D0), 2, &joint_matrix);
        aim_point.pos = *(V_0066E378 *)(shot + 0x10);
        launch_pos = joint_matrix.r[3];
        aim_point.mat = joint_matrix;
        throw_velocity_solve_mp(0, &launch_velocity, &launch_pos, &aim_point, &aim_point, 0.0f, 0.0f, 0.94000006f, 0.008f);
        *(u8 **)(shot + 0x28) = deploy_canister_spawn_mp(*(s32 *)(*(u8 **)(shooter + 0x2528) + 0x2D0), &launch_pos, &launch_velocity,
                                                  *(s32 *)(shot + 0x58), *(s32 *)(shooter + 0x2524), (s32)shooter);
        moby_play_sound_mp(0, 0, sound_source);
        break;
    }
    case 6: {
        u8 *g = *(u8 **)(shooter + 0x2528);
        u8 *q;
        u8 *r;

        if (g == 0) {
            break;
        }
        q = *(u8 **)(g + 0x2D8);
        if (q != 0) {
            target_index = *(s32 *)(q + 0x2544);
        }
        vec_rotate_by_matrix(&muzzle, &vehicle_type0_muzzle_offsets[*(u8 *)(g + 0x2FE)], *(u8 **)(g + 0x2D0) + 0xC0);
        vec_add_ab(&muzzle, &muzzle, *(u8 **)(*(u8 **)(shooter + 0x2528) + 0x2D0) + 0x10);
        if (target != 0) {
            u8 *sz;
            u8 *t;
            u8 *x;

            distance = 0.1f;
            sz = moby_damage_record(target);
            if (sz != 0) {
                distance = *(f32 *)(sz + 0x10);
            }
            vec_scale(&aim_at, target + 0xE0, distance);
            vec_add_ba(&aim_at, target + 0x10, &aim_at);
            vec_sub_ab(&velocity, &aim_at, &muzzle);
            distance = vec_length(&velocity);
            qzero(&target_velocity);
            t = moby_get_guber(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                target_velocity = *(V_0066E378 *)(x + 0x140);
            } else if (*(s16 *)(target + 0xAA) == 0x107C) {
                target_velocity = *(V_0066E378 *)(vehicle_find_by_moby(target) + 0x270);
            }
            if (0.0f < distance) {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead / distance);
                vec_scale(&velocity, &velocity, (*(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f) / distance);
            } else {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead);
                vec_scale(&velocity, &velocity, *(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f);
            }
            vec_add_ab(&velocity, &velocity, &target_velocity);
        } else {
            u8 *h = *(u8 **)(shooter + 0x2528);
            u8 *m = *(u8 **)(h + 0x2D0);

            dir_from_angles(&velocity, *(f32 *)(h + 0x310) + 1.8000001f, *(f32 *)(m + 0xF8), -(*(f32 *)(m + 0xF4) + 0.03f));
        }
        moby_play_sound_mp(3, 0, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0));
        r = laser_bolt_spawn(&muzzle, &velocity, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), 1, &flags, target_index,
                              4.0f, vehicle_type0_bolt_damage, *(u32 *)(shot + 0x58));
        *(u8 **)(shot + 0x28) = r;
        if (r != 0) {
            s32 n = vehicle_type0_bolt_lifetime;

            *(s32 *)(r + 0x90) = *(s32 *)shooter;
            *(s32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x24) = (n * 5 + 2) / 6;
            *(f32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x28) = 1.0f / (f32)n;
        }
        *(u8 *)(*(u8 **)(shooter + 0x2528) + 0x2FE) ^= 1;
        break;
    }
    case 7: {
        u8 *g = *(u8 **)(shooter + 0x2528);
        u8 *q;
        u8 *r;

        if (g == 0) {
            break;
        }
        q = *(u8 **)(g + 0x2DC);
        if (q != 0) {
            target_index = *(s32 *)(q + 0x2544);
        }
        moby_point_position(*(void **)(g + 0x2D0), *(u8 *)(g + 0x2FF) ? 0x12 : 0x11, &muzzle);
        if (target != 0) {
            u8 *sz;
            u8 *t;
            u8 *x;

            distance = 0.1f;
            sz = moby_damage_record(target);
            if (sz != 0) {
                distance = *(f32 *)(sz + 0x10);
            }
            vec_scale(&aim_at, target + 0xE0, distance);
            vec_add_ba(&aim_at, target + 0x10, &aim_at);
            vec_sub_ab(&velocity, &aim_at, &muzzle);
            distance = vec_length(&velocity);
            qzero(&target_velocity);
            t = moby_get_guber(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                target_velocity = *(V_0066E378 *)(x + 0x140);
            } else if (*(s16 *)(target + 0xAA) == 0x107C) {
                target_velocity = *(V_0066E378 *)(vehicle_find_by_moby(target) + 0x270);
            }
            if (0.0f < distance) {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead / distance);
                vec_scale(&velocity, &velocity, (*(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f) / distance);
            } else {
                vec_scale(&target_velocity, &target_velocity, vehicle_type0_shot_lead);
                vec_scale(&velocity, &velocity, *(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f);
            }
            vec_add_ab(&velocity, &velocity, &target_velocity);
        } else {
            velocity = *(V_0066E378 *)(shot + 0x10);
        }
        moby_play_sound_mp(3, 0, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0));
        r = laser_bolt_spawn(&muzzle, &velocity, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), 1, &flags, target_index,
                              4.0f, vehicle_type0_turret_bolt_damage, *(u32 *)(shot + 0x58));
        *(u8 **)(shot + 0x28) = r;
        if (r != 0) {
            s32 n = vehicle_type0_turret_bolt_lifetime;

            *(s32 *)(r + 0x90) = *(s32 *)shooter;
            *(s32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x24) = (n * 5 + 2) / 6;
            *(f32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x28) = 1.0f / (f32)n;
        }
        *(u8 *)(*(u8 **)(shooter + 0x2528) + 0x2FF) ^= 1;
        break;
    }
    /* Kinds 8 and above hand the shot to the vehicle weapon routines. */
    case 8:
        if (*(u8 **)(shooter + 0x2528) != 0) {
            hover_vehicle_fire_missile(*(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), shot + 0x10, *(s32 *)(shot + 0x58));
        }
        break;
    case 9:
        if (*(u8 **)(shooter + 0x2528) != 0) {
            hover_vehicle_drop_bomb(*(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), shot + 0x10, *(s32 *)(shot + 0x58));
        }
        break;
    case 10:
    case 11:
        if (*(u8 **)(shooter + 0x2528) != 0) {
            vehicle_type2_shot_replay(*(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), shot + 0x10, *(s32 *)(shot + 0x58),
                              (s16)*(u16 *)(shot + 0x34), *(s32 *)(shooter + 0x2548), *(s32 *)shooter);
        }
        break;
    }
}
/* localdecomp:end func_L39_0066E378 */

/* localdecomp:start func_L39_0066EAA8 */
#include "vu0.h"

typedef struct { u8 pad[0x20]; u8 b20; } Src_0066EAA8;
typedef struct { u8 pad[0x2524]; u8 *target; } OwnA_0066EAA8;
typedef struct { u8 pad[0x2D0]; u8 *target; } OwnB_0066EAA8;
typedef struct { u8 pad[0x1C]; u8 *target; } OwnC_0066EAA8;
typedef struct ShotEvent {
    u8 pad0[0x24];
    struct ShotEvent *next;
    Src_0066EAA8 *src;
    u8 pad2C[0x36 - 0x2C];
    s16 state;
    s32 timer;
    u8 pad3C[4];
    OwnA_0066EAA8 *ownA;
    OwnB_0066EAA8 *ownB;
    OwnC_0066EAA8 *ownC;
    u8 *moby;
    u8 pad50[0x64 - 0x50];
    s32 spawned;
} ShotEvent;

extern ShotEvent *shot_event_active_list;
extern ShotEvent *shot_event_free(ShotEvent *);

/* Updates every active shot event: counts down a local shot's lifetime, replays a remote one
   once, then waits for the projectile to disappear (or 251 frames) and frees the record. */
void shot_events_update(void)
{
    ShotEvent *shot;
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
                    muzzle = *(vu0_v4 *)(shot->moby + 0xA0);
                    vec_scale(&offset, shot->moby + 0x40, 0.5f);
                    vec_add_ab(&muzzle, &muzzle, &offset);
                    vec_scale(&offset, shot->moby + 0x20, 0.5f);
                    vec_add_ab(&muzzle, &muzzle, &offset);
                    target_moby = 0;
                    if (shot->ownA != 0) {
                        target_moby = shot->ownA->target;
                    }
                    if (shot->ownB != 0) {
                        target_moby = shot->ownB->target;
                    }
                    if (shot->ownC != 0) {
                        target_moby = shot->ownC->target;
                    }
                    shot_event_replay(&muzzle, (u8 *)shot, target_moby);
                }
                value = 2;
                shot->state = value;
            }
            shot = shot->next;
            break;
        case 2:
            if (++shot->timer >= 0xFB || shot->src == 0) {
                shot->state = done;
            } else if (shot->src->b20 == 0xFE) {
                shot->state = done;
            } else if (shot->src->b20 == 0xFD) {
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
