#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003F8218 */
#include "vu0.h"
extern s32 enemy_pair_update_common(struct Moby *);
extern void moby_remove_us(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern void enemy_pair_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void enemy_pair_killed(void *);
/* The four floats follow the first argument in the prototype: arguments are evaluated and
   moved in parameter order, and this puts retail's f12 move and constant registers where they are. */
extern s32 explosion_spawn_us(u8 *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void megabot_spawn_shot_us(void *, void *, void *, s32, f32, f32);
extern u8 *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);
extern void walker_step_facing_point(void *, void *);
extern s32 point_in_shape_group(void *, s32);
extern void enemy_pair_frame_end(void *);
/* the sdata attribute makes gcc emit the address as one `la` (lui and addiu adjacent) */
extern u8 final_boss_zero_vector[] __attribute__((section(".sdata")));
extern s32 frame_counter_final_boss_us;
__asm__(".extern D_L20_001DEC2C, 4");
__asm__(".extern D_L20_001DEC30, 4");
extern s32 final_boss_phase_two_started_us;
extern s32 final_boss_defeated_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} EnemyPairUpdate2Data;


/* Update for an enemy made of two mobys, itself and a partner at pvar 0x2EC. It runs the attack
   animations by sub-state, explodes when killed, and while the partner is in animation 0xB sweeps
   its aim toward the target and fires effects from its joints; after about 200 frames of that the
   partner switches to animation 0x11 and then resets its aim. */
void enemy_pair_update_us(struct Moby *obj) {
    struct EnemyPairVars *s;
    vu0_v4 d;
    vu0_v4 w;
    u8 v[0x30];
    vu0_v4 e;
    s32 hit;
    s32 r;
    f32 f;
    f32 one;
    u8 *vp;
    vu0_v4 *ep;

    s = obj->pvar;
    r = enemy_pair_update_common(obj);
    if (r != 0) {
        goto L225;
    }
    if (final_boss_phase_two_started_us == 0) {
        return;
    }
    if (final_boss_defeated_us != 0) {
        moby_remove_us(&s->part->bsphere);
        s->unk_240 = 0;
        goto L225;
    }
    hit = 1;
    switch (obj->behavior) {
    case 0:
        if (moby_substate_entered(obj) != 0) {
            s->timer_2E6 = rand_int_us(0, 0x1E);
        }
        if (s->target_info.valid == 1) {
            if (timer_tick_short_us(&s->timer_2E6) != 0) {
                enemy_pair_anim_blend(obj, 1, 0, 10);
                moby_set_state(obj, 3, 2);
                if (s->unk_2F8 == 0) {
                    goto Lpost;
                }
                teleport_fade_start(obj, &obj->position, &obj->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(&s->part->bsphere, &s->part->position, &s->part->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                goto Lpost;
            }
        }
        if (s->unk_2E8 == 0) {
            goto Lpost;
        }
        if (timer_tick_short_us(&s->timer_2E6) == 0) {
            goto Lpost;
        }
        moby_set_state(obj, 2, 1);
        s->unk_2E8 = 0;
        if (!(s->timer_2E0 < 0x12C)) {
            goto Lpost;
        }
        s->timer_2E0 = rand_int_us(0x1E0, 0x258);
        goto Lpost;
    case 1:
        if (s->target_info.valid == 1) {
            goto L244;
        }
        if (s->timer_2E0 != 0) {
            goto Lpost;
        }
        moby_set_state(obj, 1, 0);
        goto Lpost;
    case 2:
        if (s->target_info.valid == 1) {
            goto Lpost;
        }
        if (moby_substate_entered(obj) != 0) {
            goto Lpost;
        }
        goto L249;
    case 3:
        r = enemy_knockback_update(obj, &s->reaction);
        if ((r & 1) == 0) {
            if (((s->damage.health <= 0.0f) == 0)) {
                goto L229;
            }
        }
        one = 1.0f;
        enemy_pair_killed(obj);
        explosion_spawn_us(&obj->position, one, 0.0f, 0.0f, 2.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_debris_throw((s32)obj, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, one);
        if ((u16)(obj->uid - 0x3F) >= 2) {
            moby_follow_parent(moby_spawn_us(0x1E09, 0x80), obj);
        }
L225:
        moby_remove_us(obj);
        return;
L229:
        if ((r & 2) == 0) {
            goto Lpost;
        }
        if (s->target_info.valid != 1) {
            goto L249;
        }
        enemy_pair_anim_blend(obj, 0x14, 0, 10);
        moby_anim_blend_us(&s->part->bsphere, 0xB, 0, 10);
L244:
        moby_set_state(obj, 4, 2);
        goto Lpost;
L249:
        moby_set_state(obj, 2, 1);
        s->timer_2E0 = rand_int_us(0x244, 0x258);
        goto Lpost;
    default:
        break;
    }
Lpost:
    if (s->part->prev_seq == 0xB) {
        if ((frame_counter_final_boss_us & 3) == (((s32)obj >> 8) & 3)) {
            d = s->point2;
            w = s->target_info.position;
            math_lerp_vec4_us(&s->point2, &d, &w, 0.075f);
            vp = v;
            moby_joint_matrix_us(&s->part->bsphere, s->joint, vp);
            vec_sub_ab(&d, &s->point2, &e);
            vec_set_length_us(&d, &d, 0.58333337f);
            ep = &e;
            f = vec_length_xy_us(vp);
            megabot_spawn_shot_us(obj, ep, &d, 3, -fast_atan2_us(f, ((EnemyPairUpdate2Data *)v)->unk_08), 10.0f);
            particle_spawn_sparkle((f32 *)ep, 4.0f, 10, 5.0f, 0.0f, 0x5F005F00, 0, 2, (f32 *)final_boss_zero_vector, 0);
            s->joint = s->joint + 1;
            if (s->joint >= 6) {
                s->joint = 0;
            }
        }
        s->unk_2F0 = s->unk_2F0 + 1;
        if (s->unk_2F0 >= 0xF1) {
            moby_anim_blend_us(&s->part->bsphere, 0x11, 0, 10);
        }
    }
    if (s->part->prev_seq == 0x11) {
        s->unk_2F0 = 0;
        if (s->part->anim_flags & 2) {
            s->point2 = s->target_info.position;
            vec_sub_ab(&d, &s->point2, &obj->position);
            d.z = 0.0f;
            vec_set_length_us(&d, &d, -8.0f);
            vec_add_ab(&s->point2, &s->point2, &d);
            moby_anim_blend_us(&s->part->bsphere, 0xB, 0, 0xF);
        }
    }
    switch (obj->state) {
    case 1:
    case 2:
        break;
    case 3:
        if ((obj->anim_flags & 2) == 0) {
            goto Lend;
        }
        enemy_pair_anim_blend(obj, 0x14, 0, 10);
        moby_anim_blend_us(&s->part->bsphere, 0xB, 0, 10);
        moby_set_state(obj, 4, -1);
        break;
    case 4:
        if (moby_state_entered(obj) != 0) {
            s->point2 = s->target_info.position;
            vec_sub_ab(&d, &s->point2, &obj->position);
            d.z = 0.0f;
            vec_set_length_us(&d, &d, -8.0f);
            vec_add_ab(&s->point2, &s->point2, &d);
        }
        if (obj->prev_seq == 5) {
            walker_step_facing_point(obj, &s->target_info.position);
        }
        hit = 1;
        if (s->zone_314 != -1) {
            if (point_in_shape_group(&s->target_info.position, s->zone_314) != 0) {
                hit = 0;
            }
        }
        if (hit == 0) {
            goto L474;
        }
        if ((u16)(obj->uid - 0x3F) < 2) {
            goto L474;
        }
        if (((vec_distance_xy_us(&obj->position, &s->target_info.position) < 15.0f) == 0)) {
            goto L482;
        }
        if (((angle_between_us(obj->rotation.z, fast_atan2_us(s->target_info.position.x - obj->position.x, s->target_info.position.y - obj->position.y)) < DEG_TO_RAD(5.0f)) == 0)) {
            goto L482;
        }
L474:
        if (obj->cur_seq == 2) {
            goto L482;
        }
        moby_anim_blend_us(obj, 2, 0, 10);
L482:
        if (hit == 0) {
            goto L500;
        }
        if ((u16)(obj->uid - 0x3F) < 2) {
            goto L500;
        }
        if (20.0f < vec_distance_xy_us(&obj->position, &s->target_info.position)) {
            goto L517;
        }
L500:
        if (((DEG_TO_RAD(45.0f) < angle_between_us(obj->rotation.z, fast_atan2_us(s->target_info.position.x - obj->position.x, s->target_info.position.y - obj->position.y))) == 0)) {
            goto Lend;
        }
L517:
        if (obj->cur_seq == 5) {
            goto Lend;
        }
        moby_anim_blend_us(obj, 5, 0, 10);
        break;
    case 5:
        break;
    }
Lend:
    enemy_pair_frame_end(obj);
}
/* localdecomp:end func_L20_003F8218 */
