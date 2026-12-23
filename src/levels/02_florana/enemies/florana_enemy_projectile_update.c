#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/enemies/florana_enemy_projectile_update.h"
#include "vu0.h"

/* localdecomp:start func_L02_00352208 */
extern void vec_set_length(void *, void *, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, s32, s32, f32, s32);

/* Draw callback of a thrown projectile: sets the two edges of its trail 1.5 units to either
   side, horizontally, and draws the trail from the 16-entry history. */
void florana_enemy_projectile_trail_draw(u8 *projectile) {
    u8 *pvars = *(u8 **)(projectile + 0x68);
    u8 *owner_pvars = *(u8 **)(*(u8 **)(projectile + 0xB8) + 0x68);
    vu0_v4 side;

    vec_sub_ba(&side, pvars + 0x30, projectile + 0x10);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, 1.5f);
    *(vu0_v4 *)(owner_pvars + 0x700) = side;
    *(f32 *)(owner_pvars + 0x70C) = 1.0f;
    vec_sub_ba(&side, pvars + 0x30, projectile + 0x10);
    side.z = 0.0f;
    vec_set_length(&side, &side, 1.0f);
    vec_set_length(&side, &side, -1.5f);
    *(vu0_v4 *)(owner_pvars + 0x6F0) = side;
    *(f32 *)(owner_pvars + 0x6FC) = 1.0f;
    fx_trail(owner_pvars + 0x6F0, 0x10, owner_pvars + 0x2F0, owner_pvars + 0x4F0, *(s32 *)(owner_pvars + 0x2E8), *(s32 *)(owner_pvars + 0x2EC),
                      0x2096006B, 0x450030, *(f32 *)(owner_pvars + 0x2E4), 5);
}
/* localdecomp:end func_L02_00352208 */

/* localdecomp:start func_L02_00352320 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_352320;
typedef struct { char pad0[0x2E4]; s32 f2E4; s32 f2E8; s32 f2EC; V4_352320 hist[16]; } FloranaProjectileTrailVars;
typedef struct { char pad0[0x10]; V4_352320 v10; char pad20[0x98]; struct { char pad[0x68]; FloranaProjectileTrailVars *p68; } *fB8; } O_352320;
extern void matrix_from_angles_xyz(void *a, V4_352320 *b);
/* Records the projectile's position in the next slot of the 16-entry trail history in its
   owner's pvars, with an identity rotation. */
void florana_enemy_projectile_trail_record(O_352320 *projectile) {
    FloranaProjectileTrailVars *owner_pvars;
    V4_352320 angles;
    owner_pvars = *(FloranaProjectileTrailVars **)((char *)projectile->fB8 + 0x68);
    owner_pvars->f2E4 = 0;
    owner_pvars->f2E8 = (owner_pvars->f2E8 + 1) % 16;
    if (owner_pvars->f2EC < 16) owner_pvars->f2EC++;
    angles.x = 0; angles.y = 0; angles.z = 0; angles.w = 0;
    matrix_from_angles_xyz((char *)owner_pvars + 0x4F0 + owner_pvars->f2E8 * 16, &angles);
    *(V4_352320 *)((char *)owner_pvars + 0x2F0 + owner_pvars->f2E8 * 16) = projectile->v10;
}
/* localdecomp:end func_L02_00352320 */

/* localdecomp:start func_L02_003523D0 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 zero_vector[2];

/* Empties the 16-entry trail history that the thrown projectile keeps in its owner's pvars:
   resets the head, count and timer and zeroes the positions at the old head and in slot 0. */
void florana_enemy_projectile_trail_reset(u8 *projectile) {
    u8 *owner_pvars = *(u8 **)(*(u8 **)(projectile + 0xB8) + 0x68);
    u128_t *zero;
    s32 i;
    zero = (u128_t *)zero_vector;
    for (i = 0xF; i >= 0; i--) {
        *(u128_t *)(owner_pvars + 0x2F0 + *(s32 *)(owner_pvars + 0x2E8) * 16) = *zero;
        *(s32 *)(owner_pvars + 0x2E8) = 0;
        *(s32 *)(owner_pvars + 0x2EC) = 0;
        *(s32 *)(owner_pvars + 0x2E4) = 0;
    }
}
/* localdecomp:end func_L02_003523D0 */

/* localdecomp:start func_L02_00352418 */
extern void florana_enemy_projectile_trail_draw(u8 *);
typedef struct { vu0_v4 v0, v1, v2; f32 pad[2]; u8 b38, b39; u16 h3a; } FloranaProjectileTraceScratch;
extern u8 sound_slots_base[];
extern u8 sound_slots_base_00352418[];
typedef struct { u8 pad0[0xD0]; vu0_v4 vD0; u8 pad1[0x25C0 - 0xE0]; s32 f25C0; } FloranaProjectileHeroView;
extern FloranaProjectileHeroView hero;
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
extern void moby_follow_parent(u8 *, u8 *);

/* Update of a thrown projectile that homes on its target and then flies back to its owner. It
   damages what it touches, keeps a flight sound and two after-image mobys going, records a
   trail, and removes the effects when it arrives back. */
void florana_enemy_projectile_update(u8 *moby) {
    u8 *pvars;
    FloranaProjectileTraceScratch ray;
    vu0_v4 old_up, v50, v60, v70;
    s32 i;
    u8 **moby_list;
    f32 speed;
    s32 damage;
    u8 **p;
    u8 *target, *pos;

    *(u16 *)(moby + 0x34) |= 0x100;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1 && vec_distance_xy(moby + 0x10, pvars + 0x30) < 1.5f && *(u16 *)(moby + 0x96) >= 3) {
        moby_joint_matrix(*(u8 **)(moby + 0xB8), 0, &ray);
        old_up = *(vu0_v4 *)(moby + 0xE0);
        v50 = ray.v2;
        math_lerp_vec4(moby + 0xE0, &old_up, &v50, 0.25f);
        vec_set_length(moby + 0xE0, moby + 0xE0, 1.0f);
        vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xE0, -0.76794493f);
        vec_rotate_axis(moby + 0xD0, moby + 0xD0, moby + 0xE0, -0.76794493f);
    } else {
        ray.v0 = *(vu0_v4 *)zero_vector;
        ray.v0.z = 1.0f;
        ray.v1 = *(vu0_v4 *)(moby + 0xE0);
        math_lerp_vec4(moby + 0xE0, &ray.v1, &ray.v0, 0.041f);
        vec_set_length(moby + 0xE0, moby + 0xE0, 1.0f);
        vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xE0, -0.76794493f);
        vec_rotate_axis(moby + 0xD0, moby + 0xD0, moby + 0xE0, -0.76794493f);
    }
    {
        s32 id = *(s32 *)(pvars + 0x24);
        u8 *e;
        if (id == -1 || (e = sound_slots_base + (id << 7), *(u8 **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            *(s32 *)(pvars + 0x24) = moby_play_sound(0, 4, moby);
        }
    }
    moby_point_position(moby, 0, &ray);
    vec_set_length(&ray.v1, pvars, 0.5f);
    vec_scale(&ray.v1, &ray.v1, 2.0f);
    ray.v1.w = 5627.9248f;
    damage = moby_damage_record(*(u8 **)(moby + 0xB8))[0x15];
    damage_info_fill(&ray.v2, moby, 0x10001, (f32)damage, &ray.v1);
    ray.b39 = 1;
    ray.h3a = *(u16 *)(moby + 0xAA);
    ray.b38 = 0;
    ball_damage(&ray, 0.35f, 0, *(u8 **)(moby + 0xB8), &ray.v2);
    /* State 0 flies out to the target; state 1 flies back. */
    if (moby[0x20] == 0) {
        *(u16 *)(moby + 0x96) += 1;
        approach_float((f32 *)(pvars + 0x14), 0.1f, 0.0075f);
        speed = vec_length(pvars);
        *(f32 *)(pvars + 8) = ballistic_launch_vz(moby + 0x10, pvars + 0x30, 0, speed, 0.0f);
        moby_list = &D_L02_001DFA50;
        vec_set_length(pvars, pvars, vec_length(pvars));
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        vec_sub_ba(&v50, pvars + 0x30, moby + 0x10);
        v50.z = 0.0f;
        vec_set_length(&v60, pvars, 1.0f);
        dir_turn_towards(pvars, pvars, &v50, 0, *(f32 *)(pvars + 0x14));
        p = moby_list;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                *(s32 *)(*p + 0x98) = *(s32 *)(*(u8 **)(*p + 0x24) + 0x10);
                moby_update_bounds(*p);
            }
            p++;
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x30) < 1.5f || coll_sphere_push(&ray, 2, moby, 0.25f) != 0) {
            *(u16 *)(moby + 0x96) = 0;
            moby[0x20] = 1;
            *(vu0_v4 *)(pvars + 0x30) = *(vu0_v4 *)(*(u8 **)(moby + 0xB8) + 0x10);
            *(f32 *)(pvars + 0x14) = 0.0025f;
        }
        p = moby_list;
        for (i = 3; i >= 0; i--) {
            if (*p != 0) {
                *(s32 *)(*p + 0x98) = *(s32 *)(*(u8 **)(*p + 0x24) + 0x10);
                moby_update_bounds(*p);
            }
            p++;
        }
        if (coll_sphere_push(&ray, 2, moby, 0.25f) != 0) {
            *(u16 *)(moby + 0x96) = 0;
            moby[0x20] = 1;
            *(vu0_v4 *)(pvars + 0x30) = *(vu0_v4 *)(*(u8 **)(moby + 0xB8) + 0x10);
            *(f32 *)(pvars + 0x14) = 1.0f;
        }
        moby_list_coll_off();
        if (vec_distance_xy(moby + 0x10, pvars + 0x30) > 4.0f) {
            if (*(s32 *)(pvars + 0x20) == hero.f25C0) {
                *(vu0_v4 *)(pvars + 0x30) = hero.vD0;
            } else {
                u8 *o = moby_damage_record(*(u8 **)(pvars + 0x20));
                *(vu0_v4 *)(pvars + 0x30) = *(vu0_v4 *)(*(u8 **)(pvars + 0x20) + 0x10);
                if (o != 0) *(f32 *)(pvars + 0x38) += *(f32 *)(o + 0x10);
            }
        }
    } else if (moby[0x20] == 1) {
        *(u16 *)(moby + 0x96) += 1;
        target = pvars + 0x30;
        pos = moby + 0x10;
        approach_float((f32 *)(pvars + 0x14), 0.35f, 0.0075f);
        moby_point_position(*(u8 **)(moby + 0xB8), 0, &v50);
        *(vu0_v4 *)(pvars + 0x30) = v50;
        vec_set_length(pvars, pvars, vec_length(pvars));
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        vec_sub_ba(&v60, pvars + 0x30, moby + 0x10);
        v60.z = 0.0f;
        vec_set_length(&v70, pvars, 1.0f);
        dir_turn_towards(pvars, pvars, &v60, 0, *(f32 *)(pvars + 0x14));
        *(f32 *)(pvars + 8) = ballistic_launch_vz(pos, target, 0, vec_length(pvars), 0.0f);
        if (vec_distance_xy(pos, target) < 3.0f || *(u16 *)(moby + 0x96) >= 0x12D) {
            s32 id;
            u8 *e;
            moby[0x20] = 0;
            *(u16 *)(moby + 0x96) = 0;
            if (*(u8 **)(pvars + 0x18) != 0) {
                moby_remove(*(u8 **)(pvars + 0x18));
                *(s32 *)(pvars + 0x18) = 0;
            }
            if (*(u8 **)(pvars + 0x1C) != 0) {
                moby_remove(*(u8 **)(pvars + 0x1C));
                *(s32 *)(pvars + 0x1C) = 0;
            }
            (*(u8 **)(moby + 0xB8))[0xBC] = 0;
            id = *(s32 *)(pvars + 0x24);
            if (id != -1) {
                e = sound_slots_base_00352418 + (id << 7);
                if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    sound_stop(id);
                }
            }
            *(s32 *)(pvars + 0x24) = -1;
            *(u16 *)(moby + 0x34) |= 2;
            return;
        }
    }
    if (*(u8 **)(pvars + 0x18) == 0) {
        *(u8 **)(pvars + 0x18) = moby_spawn(0x175C, 0x80);
        moby_follow_parent(*(u8 **)(pvars + 0x18), moby);
        *(u16 *)(*(u8 **)(pvars + 0x18) + 0x34) |= 2;
        *(u16 *)(*(u8 **)(pvars + 0x18) + 0x34) |= 4;
        *(u16 *)(*(u8 **)(pvars + 0x18) + 0x34) |= 0x100;
        (*(u8 **)(pvars + 0x18))[0x23] = 0x20;
        *(u8 **)(pvars + 0x1C) = moby_spawn(0x175C, 0x80);
        moby_follow_parent(*(u8 **)(pvars + 0x1C), moby);
        *(u16 *)(*(u8 **)(pvars + 0x1C) + 0x34) |= 2;
        *(u16 *)(*(u8 **)(pvars + 0x1C) + 0x34) |= 4;
        *(u16 *)(*(u8 **)(pvars + 0x1C) + 0x34) |= 0x100;
        (*(u8 **)(pvars + 0x1C))[0x23] = 0x10;
    } else {
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0xC0) = *(vu0_v4 *)(moby + 0xC0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0xD0) = *(vu0_v4 *)(moby + 0xD0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0xE0) = *(vu0_v4 *)(moby + 0xE0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x18) + 0x10) = *(vu0_v4 *)(moby + 0x10);
        vec_set_length(&v50, pvars, -0.5f);
        vec_add_ba(*(u8 **)(pvars + 0x18) + 0x10, *(u8 **)(pvars + 0x18) + 0x10, &v50);
        moby_update_bounds(*(u8 **)(pvars + 0x18));
        *(vu0_v4 *)(*(u8 **)(pvars + 0x1C) + 0xC0) = *(vu0_v4 *)(moby + 0xC0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x1C) + 0xD0) = *(vu0_v4 *)(moby + 0xD0);
        *(vu0_v4 *)(*(u8 **)(pvars + 0x1C) + 0xE0) = *(vu0_v4 *)(moby + 0xE0);
        vec_add_ba(*(u8 **)(pvars + 0x1C) + 0x10, *(u8 **)(pvars + 0x18) + 0x10, &v50);
        moby_update_bounds(*(u8 **)(pvars + 0x1C));
    }
    if ((level_frame_count & 1) == 0) florana_enemy_projectile_trail_record((void *)moby);
    draw_callback2_add((void (*)(void *))florana_enemy_projectile_trail_draw, moby);
}
/* localdecomp:end func_L02_00352418 */
