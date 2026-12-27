#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/enemies/florana_enemy_projectile_update.h"
#include "pvars/florana.h"
#include "structs/florana_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L02_00352208 */
extern void vec_set_length(void *, void *, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, s32, s32, f32, s32);

/* Draw callback of a thrown projectile: sets the two edges of its trail 1.5 units to either
   side, horizontally, and draws the trail from the 16-entry history. */
void florana_enemy_projectile_trail_draw(struct FloranaEnemyProjectileTrailProjectile *projectile) {
    u8 *pvars = projectile->pvars;
    struct FloranaEnemyProjectileOwnerVars *owner_pvars = ((struct Moby *)projectile->unk_B8)->pvar;
    vu0_v4 side;

    vec_sub_ba(&side, pvars + 0x30, &projectile->unk_00[16]);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, 1.5f);
    owner_pvars->unk_700 = side;
    owner_pvars->unk_700.w = 1.0f;
    vec_sub_ba(&side, pvars + 0x30, &projectile->unk_00[16]);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, -1.5f);
    owner_pvars->vertices = side;
    owner_pvars->vertices.w = 1.0f;
    fx_trail(&owner_pvars->vertices, 0x10, owner_pvars->unk_2F0, owner_pvars->unk_4F0, owner_pvars->unk_2E8, owner_pvars->steps,
                      0x2096006B, 0x450030, owner_pvars->tex, 5);
}
/* localdecomp:end func_L02_00352208 */

/* localdecomp:start func_L02_00352320 */
typedef struct {
    /* 0x000 */ char pad0[0x2E4];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 counter;
    /* 0x2F0 */ vu0_v4 hist[16];
} FloranaProjectileTrailVars;
typedef struct { char pad0[0x10]; vu0_v4 unk_10; char pad20[0x98]; struct { char pad[0x68]; FloranaProjectileTrailVars *p68; } *unk_B8; } O_352320;
extern void matrix_from_angles_xyz(void *a, vu0_v4 *b);
/* Records the projectile's position in the next slot of the 16-entry trail history in its
   owner's pvars, with an identity rotation. */
void florana_enemy_projectile_trail_record(O_352320 *projectile) {
    FloranaProjectileTrailVars *owner_pvars;
    vu0_v4 angles;
    owner_pvars = projectile->unk_B8->p68;
    owner_pvars->unk_2E4 = 0;
    owner_pvars->unk_2E8 = (owner_pvars->unk_2E8 + 1) % 16;
    if (owner_pvars->counter < 16) owner_pvars->counter++;
    angles.x = 0; angles.y = 0; angles.z = 0; angles.w = 0;
    matrix_from_angles_xyz((char *)owner_pvars + 0x4F0 + owner_pvars->unk_2E8 * 16, &angles);
    ((vu0_v4 *)owner_pvars)[owner_pvars->unk_2E8 + 47] = projectile->unk_10;
}
/* localdecomp:end func_L02_00352320 */

/* localdecomp:start func_L02_003523D0 */
extern s32 zero_vector[2];

/* Empties the 16-entry trail history that the thrown projectile keeps in its owner's pvars:
   resets the head, count and timer and zeroes the positions at the old head and in slot 0. */
void florana_enemy_projectile_trail_reset(struct FloranaEnemyProjectileTrailProjectile *projectile) {
    struct FloranaEnemyProjectileOwnerVars2 *owner_pvars = ((struct Moby *)projectile->unk_B8)->pvar;
    vu0_q *zero;
    s32 i;
    zero = (vu0_q *)zero_vector;
    for (i = 0xF; i >= 0; i--) {
        ((vu0_q *)owner_pvars)[owner_pvars->unk_2E8 + 47] = *zero;
        owner_pvars->unk_2E8 = 0;
        owner_pvars->unk_2EC = 0;
        owner_pvars->unk_2E4 = 0;
    }
}
/* localdecomp:end func_L02_003523D0 */

/* localdecomp:start func_L02_00352418 */
extern void florana_enemy_projectile_trail_draw(struct FloranaEnemyProjectileTrailProjectile *);
extern u8 sound_slots_base[];
extern u8 sound_slots_base_00352418[];
extern struct Hero hero;
extern u8 *D_L02_001DFA50;
__asm__(".extern D_L02_001DFA50, 16");
extern s32 level_frame_count;
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern u8 *moby_damage_record(void *);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_remove(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void moby_update_bounds(void *);
extern void ball_damage(void *, f32, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void moby_list_coll_off(void);
extern void moby_follow_parent(u8 *, struct Moby *);


/* Update of a thrown projectile that homes on its target and then flies back to its owner. It
   damages what it touches, keeps a flight sound and two after-image mobys going, records a
   trail, and removes the effects when it arrives back. */
void florana_enemy_projectile_update(struct Moby *moby) {
    struct FloranaEnemyProjectileVars *pvars;
    FloranaProjectileTraceScratch ray;
    vu0_v4 old_up, v50, v60, v70;
    s32 i;
    u8 **moby_list;
    f32 speed;
    s32 damage;
    u8 **p;
    u8 *target, *pos;

    moby->mode_flags |= 0x100;
    pvars = moby->pvar;
    if (moby->state == 1 && vec_distance_xy(&moby->position, &pvars->position) < 1.5f && moby->state_time >= 3) {
        moby_joint_matrix(moby->parent, 0, &ray);
        old_up = moby->matrix[2];
        v50 = ray.v2;
        math_lerp_vec4(&moby->matrix[2], &old_up, &v50, 0.25f);
        vec_set_length(&moby->matrix[2], &moby->matrix[2], 1.0f);
        vec_rotate_axis(moby->matrix, moby->matrix, &moby->matrix[2], -0.76794493f);
        vec_rotate_axis(&moby->matrix[1], &moby->matrix[1], &moby->matrix[2], -0.76794493f);
    } else {
        ray.unk_00 = *(vu0_v4 *)zero_vector;
        ray.unk_00.z = 1.0f;
        ray.push = moby->matrix[2];
        math_lerp_vec4(&moby->matrix[2], &ray.push, &ray.unk_00, 0.041f);
        vec_set_length(&moby->matrix[2], &moby->matrix[2], 1.0f);
        vec_rotate_axis(moby->matrix, moby->matrix, &moby->matrix[2], -0.76794493f);
        vec_rotate_axis(&moby->matrix[1], &moby->matrix[1], &moby->matrix[2], -0.76794493f);
    }
    {
        s32 id = pvars->sound;
        struct SoundSlot *e;
        if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base + (id << 7)), e->owner != moby) || e->state == 0) {
            pvars->sound = moby_play_sound(0, 4, moby);
        }
    }
    moby_point_position(moby, 0, &ray);
    vec_set_length(&ray.push, pvars, 0.5f);
    vec_scale(&ray.push, &ray.push, 2.0f);
    ray.push.w = 5627.9248f;
    damage = moby_damage_record(moby->parent)[0x15];
    damage_info_fill(&ray.v2, moby, 0x10001, (f32)damage, &ray.push);
    ray.unk_39 = 1;
    ray.oclass = moby->oclass;
    ray.unk_38 = 0;
    ball_damage(&ray, 0.35f, 0, moby->parent, &ray.v2);
    /* State 0 flies out to the target; state 1 flies back. */
    if (moby->state == 0) {
        moby->state_time += 1;
        approach_float(&pvars->unk_14, 0.1f, 0.0075f);
        speed = vec_length(pvars);
        pvars->from.z = ballistic_launch_vz(&moby->position, &pvars->position, 0, speed, 0.0f);
        moby_list = &D_L02_001DFA50;
        vec_set_length(pvars, pvars, vec_length(pvars));
        vec_add_ba(&moby->position, &moby->position, pvars);
        vec_sub_ba(&v50, &pvars->position, &moby->position);
        v50.z = 0.0f;
        vec_set_length(&v60, pvars, 1.0f);
        dir_turn_towards(pvars, pvars, &v50, 0, pvars->unk_14);
        p = moby_list;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                ((struct FloranaEnemyProjectileRecord2 *)*p)->unk_98 = ((FloranaEnemyProjectileRecord2Unk24 *)((struct FloranaEnemyProjectileRecord2 *)*p)->unk_24)->unk_10;
                moby_update_bounds(*p);
            }
            p++;
        }
        if (vec_distance_xy(&moby->position, &pvars->position) < 1.5f || coll_sphere_push(&ray, 2, moby, 0.25f) != 0) {
            moby->state_time = 0;
            moby->state = 1;
            pvars->position = moby->parent->position;
            pvars->unk_14 = 0.0025f;
        }
        p = moby_list;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                ((struct FloranaEnemyProjectileRecord2 *)*p)->unk_98 = ((FloranaEnemyProjectileRecord2Unk24 *)((struct FloranaEnemyProjectileRecord2 *)*p)->unk_24)->unk_10;
                moby_update_bounds(*p);
            }
            p++;
        }
        if (coll_sphere_push(&ray, 2, moby, 0.25f) != 0) {
            moby->state_time = 0;
            moby->state = 1;
            pvars->position = moby->parent->position;
            pvars->unk_14 = 1.0f;
        }
        moby_list_coll_off();
        if (vec_distance_xy(&moby->position, &pvars->position) > 4.0f) {
            if (pvars->moby == (s32)hero.body_moby) {
                pvars->position = hero.body_center;
            } else {
                struct DamageRecord *o = moby_damage_record((u8 *)pvars->moby);
                pvars->position = ((struct Moby *)pvars->moby)->position;
                if (o != 0) pvars->position.z += o->aim_height;
            }
        }
    } else if (moby->state == 1) {
        moby->state_time += 1;
        target = &pvars->position;
        pos = &moby->position;
        approach_float(&pvars->unk_14, 0.35f, 0.0075f);
        moby_point_position(moby->parent, 0, &v50);
        pvars->position = v50;
        vec_set_length(pvars, pvars, vec_length(pvars));
        vec_add_ba(&moby->position, &moby->position, pvars);
        vec_sub_ba(&v60, &pvars->position, &moby->position);
        v60.z = 0.0f;
        vec_set_length(&v70, pvars, 1.0f);
        dir_turn_towards(pvars, pvars, &v60, 0, pvars->unk_14);
        pvars->from.z = ballistic_launch_vz(pos, target, 0, vec_length(pvars), 0.0f);
        if (vec_distance_xy(pos, target) < 3.0f || moby->state_time >= 0x12D) {
            s32 id;
            struct SoundSlot *e;
            moby->state = 0;
            moby->state_time = 0;
            if (&pvars->child_18->bsphere != 0) {
                moby_remove(&pvars->child_18->bsphere);
                pvars->child_18 = 0;
            }
            if (&pvars->child_1C->bsphere != 0) {
                moby_remove(&pvars->child_1C->bsphere);
                pvars->child_1C = 0;
            }
            moby->parent->class_byte = 0;
            id = pvars->sound;
            if (id != -1) {
                e = (struct SoundSlot *)(sound_slots_base_00352418 + (id << 7));
                if (e->owner == moby && e->state != 0) {
                    sound_stop(id);
                }
            }
            pvars->sound = -1;
            moby->mode_flags |= 2;
            return;
        }
    }
    if (&pvars->child_18->bsphere == 0) {
        pvars->child_18 = moby_spawn(0x175C, 0x80);
        moby_follow_parent(&pvars->child_18->bsphere, moby);
        pvars->child_18->mode_flags |= 2;
        pvars->child_18->mode_flags |= 4;
        pvars->child_18->mode_flags |= 0x100;
        pvars->child_18->opacity = 0x20;
        pvars->child_1C = moby_spawn(0x175C, 0x80);
        moby_follow_parent(&pvars->child_1C->bsphere, moby);
        pvars->child_1C->mode_flags |= 2;
        pvars->child_1C->mode_flags |= 4;
        pvars->child_1C->mode_flags |= 0x100;
        pvars->child_1C->opacity = 0x10;
    } else {
        pvars->child_18->matrix[0] = moby->matrix[0];
        pvars->child_18->matrix[1] = moby->matrix[1];
        pvars->child_18->matrix[2] = moby->matrix[2];
        pvars->child_18->position = moby->position;
        vec_set_length(&v50, pvars, -0.5f);
        vec_add_ba(&pvars->child_18->position, &pvars->child_18->position, &v50);
        moby_update_bounds(&pvars->child_18->bsphere);
        pvars->child_1C->matrix[0] = moby->matrix[0];
        pvars->child_1C->matrix[1] = moby->matrix[1];
        pvars->child_1C->matrix[2] = moby->matrix[2];
        vec_add_ba(&pvars->child_1C->position, &pvars->child_18->position, &v50);
        moby_update_bounds(&pvars->child_1C->bsphere);
    }
    if ((level_frame_count & 1) == 0) florana_enemy_projectile_trail_record((void *)moby);
    draw_callback2_add((void (*)(void *))florana_enemy_projectile_trail_draw, moby);
}
/* localdecomp:end func_L02_00352418 */
