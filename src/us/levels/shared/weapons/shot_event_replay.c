#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0066BA58 */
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

extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
/* the spawn call: ABI-identical to the callee's (.., s32, u32, f32, f32); with the colour last the
   colour load is scheduled after the float arguments, as in retail */
extern u8 *laser_bolt_spawn_us(void *, void *, void *, s32, void *, s32, f32, f32, u32);
extern void throw_velocity_solve_mp(void *, void *, void *, void *, void *, f32, f32, f32, f32);
extern u8 *moby_1090_piece_spawn_us(s32, void *, void *, s32, s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern u8 *moby_get_guber(void *);
extern u8 *vehicle_find_by_moby(void *);
extern void hover_vehicle_fire_missile_us(void *, void *, s32);
extern void hover_vehicle_drop_bomb_us(void *, void *, s32);
extern void vehicle_type2_shot_replay(void *, void *, s32, s32, s32, s32);
extern vu0_v4 D_L39_0024AD00_0066BA58[] __attribute__((section(".sdata")));
extern f32 D_L39_0024ACE4_0066BA58;
extern f32 D_L39_0024ACEC_0066BA58;
extern s32 D_L39_0024ACF0_0066BA58;
extern s32 D_L39_0024ACF4_0066BA58;
extern f32 vehicle_type0_shot_lead_us;


__asm__(".extern D_L39_0024AC4C, 4");

/* Replays a remote player's shot from its event record: launches the projectile or calls the
   firing routine that matches the event kind, aiming kinds 6 and 7 ahead of the target when there
   is one. */
void shot_event_replay_us(void *a0, struct Moby *moby, struct Moby *target) {
    vu0_v4 tgt;
    vu0_v4 v10;
    vu0_v4 out;
    vu0_v4 v30;
    vu0_v4 v40;
    M_0066E378 mat;
    Mo_0066E378 mo;
    vu0_v4 v190;
    vu0_v4 v1A0;
    s32 flags;
    struct ShotEventReplayShooter *p;
    void *list;
    s32 id;
    f32 len;

    id = -1;
    p = *(u8 **)&moby->anim_step;
    list = p->sound_source;
    qzero(&v10);
    v10.x = 1.0f;
    flags = 0x80000000;
    vec_rotate_by_matrix_us(&v10, &v10, &p->unk_20);
    if (list == 0) {
        return;
    }
    switch ((s16)moby->mode_flags) {
    case 5: {
        struct ShotEventReplayRecord *g = p->unk_2528;

        if (g == 0) {
            break;
        }
        moby_joint_matrix_us(g->moby, 2, &mat);
        mo.pos = *(vu0_v4 *)&moby->position;
        tgt = mat.r[3];
        mo.mat = mat;
        throw_velocity_solve_mp(0, &out, &tgt, &mo, &mo, 0.0f, 0.0f, 0.78333336f, 0.0055555557f);
        moby->next = moby_1090_piece_spawn_us((s32)((struct ShotEventReplayRecord4 *)p->unk_2528)->moby, &tgt, &out,
                                                  (s32)moby->prev_keyframe, p->thrower_moby, (s32)p);
        moby_play_sound_mp(0, 0, list);
        break;
    }
    case 6: {
        struct ShotEventReplayRecord *g = p->unk_2528;
        u8 *q;
        struct Moby *r;

        if (g == 0) {
            break;
        }
        q = g->unk_2D8;
        if (q != 0) {
            id = ((ShotEventReplayData *)q)->unk_2544;
        }
        vec_rotate_by_matrix_us(&v30, &D_L39_0024AD00_0066BA58[g->unk_2FE], (u8 *)g->moby + 0xC0);
        vec_add_ab(&v30, &v30, ((struct ShotEventReplayRecord4 *)p->unk_2528)->moby + 0x10);
        if (target != 0) {
            struct DamageRecord *sz;
            u8 *t;
            u8 *x;

            len = 0.1f;
            sz = moby_damage_record_us(target);
            if (sz != 0) {
                len = sz->aim_height;
            }
            vec_scale_us(&v190, &target->matrix[2], len);
            vec_add_ba(&v190, &target->position, &v190);
            vec_sub_ab(&v40, &v190, &v30);
            len = vec_length_us(&v40);
            qzero(&v1A0);
            t = moby_get_guber(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                v1A0 = ((ShotEventReplayDataView *)x)->target_velocity;
            } else if (target->oclass == 0x107C) {
                v1A0 = ((ShotEventReplayTarget *)vehicle_find_by_moby(target))->target_velocity;
            }
            if (0.0f < len) {
                vec_scale_us(&v1A0, &v1A0, vehicle_type0_shot_lead_us / len);
                vec_scale_us(&v40, &v40, (((struct ShotEventReplayRecord4 *)p->unk_2528)->unk_310 + 1.5000001f) / len);
            } else {
                vec_scale_us(&v1A0, &v1A0, vehicle_type0_shot_lead_us);
                vec_scale_us(&v40, &v40, ((struct ShotEventReplayRecord4 *)p->unk_2528)->unk_310 + 1.5000001f);
            }
            vec_add_ab(&v40, &v40, &v1A0);
        } else {
            struct ShotEventReplayRecord *h = p->unk_2528;
            struct ShotEventReplayRecord *m = (struct ShotEventReplayRecord *)h->moby;

            dir_from_angles_us(&v40, h->unk_310 + 1.5000001f, m->yaw, -(m->unk_F4 + 0.03f));
        }
        moby_play_sound_mp(3, 0, ((struct ShotEventReplayRecord4 *)p->unk_2528)->moby);
        r = (struct Moby *)laser_bolt_spawn_us(&v30, &v40, ((struct ShotEventReplayRecord4 *)p->unk_2528)->moby, 1, &flags, id,
                              4.0f, D_L39_0024ACE4_0066BA58, (u32)moby->prev_keyframe);
        moby->next = r;
        if (r != 0) {
            s32 n = D_L39_0024ACF0_0066BA58;

            r->guber = p->ratchet;
            ((struct ShotEventReplayVars *)moby->next->pvar)->unk_24 = n;
            ((struct ShotEventReplayVars *)moby->next->pvar)->unk_28 = 1.0f / (f32)n;
        }
        ((struct ShotEventReplayRecord4 *)p->unk_2528)->unk_2FE ^= 1;
        break;
    }
    case 7: {
        struct ShotEventReplayRecord *g = p->unk_2528;
        u8 *q;
        struct Moby *r;

        if (g == 0) {
            break;
        }
        q = g->unk_2DC;
        if (q != 0) {
            id = ((ShotEventReplayData *)q)->unk_2544;
        }
        moby_point_position_us(g->moby, g->unk_2FF ? 0x12 : 0x11, &v30);
        if (target != 0) {
            struct DamageRecord *sz;
            u8 *t;
            u8 *x;

            len = 0.1f;
            sz = moby_damage_record_us(target);
            if (sz != 0) {
                len = sz->aim_height;
            }
            vec_scale_us(&v190, &target->matrix[2], len);
            vec_add_ba(&v190, &target->position, &v190);
            vec_sub_ab(&v40, &v190, &v30);
            len = vec_length_us(&v40);
            qzero(&v1A0);
            t = moby_get_guber(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                v1A0 = ((ShotEventReplayDataView *)x)->target_velocity;
            } else if (target->oclass == 0x107C) {
                v1A0 = ((ShotEventReplayTarget *)vehicle_find_by_moby(target))->target_velocity;
            }
            if (0.0f < len) {
                vec_scale_us(&v1A0, &v1A0, vehicle_type0_shot_lead_us / len);
                vec_scale_us(&v40, &v40, (((struct ShotEventReplayRecord4 *)p->unk_2528)->unk_310 + 1.5000001f) / len);
            } else {
                vec_scale_us(&v1A0, &v1A0, vehicle_type0_shot_lead_us);
                vec_scale_us(&v40, &v40, ((struct ShotEventReplayRecord4 *)p->unk_2528)->unk_310 + 1.5000001f);
            }
            vec_add_ab(&v40, &v40, &v1A0);
        } else {
            v40 = *(vu0_v4 *)&moby->position;
        }
        moby_play_sound_mp(3, 0, ((struct ShotEventReplayRecord4 *)p->unk_2528)->moby);
        r = (struct Moby *)laser_bolt_spawn_us(&v30, &v40, ((struct ShotEventReplayRecord4 *)p->unk_2528)->moby, 1, &flags, id,
                              4.0f, D_L39_0024ACEC_0066BA58, (u32)moby->prev_keyframe);
        moby->next = r;
        if (r != 0) {
            s32 n = D_L39_0024ACF4_0066BA58;

            r->guber = p->ratchet;
            ((struct ShotEventReplayVars *)moby->next->pvar)->unk_24 = n;
            ((struct ShotEventReplayVars *)moby->next->pvar)->unk_28 = 1.0f / (f32)n;
        }
        ((struct ShotEventReplayRecord4 *)p->unk_2528)->unk_2FF ^= 1;
        break;
    }
    case 8:
        if ((u8 *)p->unk_2528 != 0) {
            hover_vehicle_fire_missile_us(((struct ShotEventReplayRecord4 *)p->unk_2528)->moby, &moby->position, (s32)moby->prev_keyframe);
        }
        break;
    case 9:
        if ((u8 *)p->unk_2528 != 0) {
            hover_vehicle_drop_bomb_us(((struct ShotEventReplayRecord4 *)p->unk_2528)->moby, &moby->position, (s32)moby->prev_keyframe);
        }
        break;
    case 10:
    case 11:
        if ((u8 *)p->unk_2528 != 0) {
            vehicle_type2_shot_replay(((struct ShotEventReplayRecord4 *)p->unk_2528)->moby, &moby->position, (s32)moby->prev_keyframe,
                              (s16)moby->mode_flags, p->style, p->ratchet);
        }
        break;
    }
}
/* localdecomp:end func_L39_0066BA58 */
