#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_0032AFB0 */
typedef struct {
    /* 0x00 */ vu0_v4 oldp;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ void *self;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 material;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
} ThrownTurretSweep;
extern s32 miniturret_next_platform_slot_us;
__asm__(".extern D_L01_001DCE8C, 4");
extern f32 miniturret_gravity_us;
__asm__(".extern D_L01_001DCE70, 4");
extern f32 miniturret_bounce_keep_us;
__asm__(".extern D_L01_001DCE78, 4");
extern s32 water_tiles_us;
__asm__(".extern D_L01_001E1110, 4");
extern s32 water_tile_count_us;
extern u8 *carry_platform_us;
extern s32 hero_state_us[];
extern vu0_v4 hero_position_us;
typedef struct {
    /* 0x000 */ u8 pad[0x100];
    /* 0x100 */ s32 unk_100[0x40];
} MiniturretActiveList;
extern MiniturretActiveList D_L01_00276EE0_0032AFB0;
extern u8 *miniturret_platform_mobys_us[];
extern Vec3f miniturret_platform_offsets_us[];
extern void gravity_up(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void front_mat3_from_quat_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, f32, void *);
extern s32 shot_bounce_resolve(void *, s32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 material_class(s32);
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void *fx_ring_spawn_level(void *, s32, f32, f32);
extern s32 moby_list_add(void *, void *);
extern void miniturret_list_pick_nearest(void);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void miniturret_target_find(u8 *);
extern void miniturret_target_aim(u8 *);
extern void miniturret_turret_fire_us(u8 *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void miniturret_turret_sink_us(u8 *);
extern void miniturret_sink_bubbles_us(u8 *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern s32 joint_layer_alloc(void *, s32);
extern void moby_list_remove(void *, s32);
extern void moby_remove_us(void *);
extern void miniturret_turn_step(void *);
extern s32 timer_tick_seconds(void *);
extern s32 timer_tick_us(void *);
extern void miniturret_shot_hit(void *);
extern void miniturret_joint_collision_check(u8 *);
extern void miniturret_ride_moby(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void miniturret_turret_expire(u8 *);
extern void miniturret_turret_draw();
extern void draw_callback_add(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* Copies x, y and z of a vector into a three-float slot. */
static __inline__ void set_v3_0032B408(Vec3f *dst, vu0_v4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Loads a three-float slot into a vector with w set to 0. */
static __inline__ void get_v3_0032B408(vu0_v4 *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

/* Update of the Miniturret turret. State 1 flies the thrown turret until it lands (7 sinks in
   liquid, 8 destroys it); 2 deploys, 3 looks for a target, 4 aims and fires, 5 folds up, 6 waits
   to be one of the active turrets, 8 blows it up and 9 removes it once no shots are left in
   flight. */
void miniturret_turret_update_us(struct Moby *m) {
    vu0_v4 old;
    SweepIgnoreClasses v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60[3];
    ThrownTurretSweep desc;
    vu0_v4 vF0;
    vu0_v4 v100[4];
    struct MiniturretVars *st;
    s32 r;
    s32 n;
    f32 f20;
    struct MiniturretTurretHit *hit;
    s32 id;
    f32 half;
    s32 one;
    s32 two;
    u8 *pos;
    s32 r2;

    st = m->pvar;
    switch (m->state) {
    case 0:
        m->state = 1;
        n = miniturret_next_platform_slot_us;
        st->unk_6C = n;
        miniturret_next_platform_slot_us = (n + 1) % 100;
        m->collision = 0;
    case 1:
        pos = &m->position;
        gravity_up(pos, &v20);
        half = 0.5f;
        vec_set_length_us(&v30, &m->matrix[2], 1.0f);
        one = 1;
        vec3_cross_us(&v50, &v30, &v20);
        two = 2;
        f20 = vec3_dot_us(&v30, &v20) * half;
        vec_scale_us(&v40, &v50, fast_sin_us(f20));
        v40.w = fast_cos_us(f20);
        front_mat3_from_quat_us(&v40, v60);
        matrix_multiply_us(&m->matrix[0], v60, &m->matrix[0]);
        old = m->position;
        vec_add_ab(&m->position, &m->position, st);
        projectile_curve_update(st->curve, st, 0);
        projectile_gravity(pos, miniturret_gravity_us * 0.00027777778f, st);
        v10.unk_00 = 0;
        v10.unk_04 = 0xC5A;
        desc.oldp = old;
        desc.pos = m->position;
        desc.vel = st->velocity;
        desc.self = m;
        desc.unk_34 = &v10;
        desc.unk_38 = two;
        desc.unk_3C = 0.1f;
        desc.unk_40 = miniturret_bounce_keep_us;
        desc.unk_44 = 0.5555556f;
        desc.unk_48 = 0;
        desc.unk_4C = 0;
        desc.unk_58 = one;
        desc.unk_50 = one;
        desc.unk_5C = 0.074f;
        r = shot_bounce_resolve(&desc, -1);
        m->position = desc.pos;
        st->velocity = desc.vel;
        if (hero_ground_carry_check()) {
            vec_copy_unless_flag(pos, pos);
        }
        if (r == two) {
            if (desc.self != 0) {
                id = ((struct Moby *)desc.self)->oclass;
                if (id == 0xCB || id == 0x1366 || id == 0x1367) {
                    goto bounce;
                }
            }
            qzero(st);
            hit = desc.self;
            st->hit = hit;
            if (hit != 0) {
                st->unk_74 = hit->unk_10;
                st->unk_78 = hit->unk_14;
                st->unk_7C = hit->unk_18;
            }
            r2 = material_class(desc.material);
            if (r2 == r) {
                st->velocity.z = -0.0250000022f;
                m->state = 7;
                if (desc.material == 0) {
                    u8 *q;
                    water_grid_disturb((void *)water_tiles_us, water_tile_count_us, 1, m->position.x, m->position.y, half, -0.35f);
                    q = fx_ring_spawn_level(pos, 3, 2.0f, 1.025f);
                    if (q != 0) {
                        q[0x23] = 0x70;
                    }
                }
            } else if (r2 == one) {
                m->state = 8;
            } else {
                st->unk_4E = moby_list_add(&D_L01_00276EE0_0032AFB0, m);
                miniturret_list_pick_nearest();
                if (D_L01_00276EE0_0032AFB0.unk_100[(s8)st->unk_4E] != 0) {
                    m->state = r;
                    moby_play_sound_us(1, 0, m);
                    moby_anim_blend_flags(m, 1, 0, 0, 0);
                } else {
                    m->state = 6;
                }
            }
            projectile_curve_release(st->curve);
            miniturret_platform_mobys_us[st->unk_6C] = carry_platform_us;
            if (carry_platform_us != 0) {
                vec_sub_ab(&vF0, &m->position, carry_platform_us + 0x10);
                matrix_transpose_rotation_us(v100, miniturret_platform_mobys_us[st->unk_6C] + 0xC0);
                vec4_transform_us(&vF0, &vF0, v100);
                set_v3_0032B408(&miniturret_platform_offsets_us[st->unk_6C], &vF0);
            }
            m->collision = m->pclass->collision;
        }
        break;
    bounce:
        vec_scale_us(st, st, 1.1f);
        break;
    case 2:
        if (6.0f <= moby_anim_frame_number(m)) {
            moby_anim_blend_flags(m, 2, 0, 0, 0);
            m->state = 3;
        }
        break;
    case 3:
        miniturret_target_find(m);
        goto tail34;
    case 4:
        miniturret_target_aim(m);
        miniturret_turret_fire_us(m);
    tail34:
        hit = (struct MiniturretTurretHit *)st->hit;
        if (hit != 0) {
            if (hit->unk_20 == 0xFE) {
                goto reset;
            }
            if (hit->unk_20 == 0xFD) {
            reset:
                m->collision = 0;
                st->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m->state = 1;
                st->hit = 0;
            }
        }
        break;
    case 5: {
        f32 speed = 1.0f;
        if (moby_anim_frame_number(m) <= speed) {
            moby_anim_blend_flags(m, 0, 0, 0, 0);
            m->state = 6;
            m->anim_speed = speed;
        }
        break;
    }
    case 6:
        if (D_L01_00276EE0_0032AFB0.unk_100[(s8)st->unk_4E] != 0) {
            m->state = 2;
            moby_play_sound_us(1, 0, m);
            moby_anim_blend_flags(m, 1, 0, 0, 0);
            st->unk_48 = joint_layer_alloc(m, 0);
        }
        break;
    case 7:
        miniturret_turret_sink_us(m);
        miniturret_sink_bubbles_us(m);
        break;
    case 8:
        moby_play_sound_us(3, 0, m);
        small_blast_spawn_us(m, &m->position, -1, 0.5f, 13.0f);
        m->state = 9;
        m->mode_flags |= 0x41;
        break;
    case 9:
        if ((s16)st->timer2 == 0) {
            if (st->unk_48 != -1) {
                joint_layer_free(st->unk_48);
            }
            if ((s8)st->unk_4E != -1) {
                moby_list_remove(&D_L01_00276EE0_0032AFB0, (s8)st->unk_4E);
            }
            moby_remove_us(m);
            return;
        }
        break;
    }
    if (m->state >= 2) {
        if (miniturret_platform_mobys_us[st->unk_6C] != 0) {
            get_v3_0032B408(&v20, &miniturret_platform_offsets_us[st->unk_6C]);
            vec_rotate_by_matrix_us(&v20, &v20, miniturret_platform_mobys_us[st->unk_6C] + 0xC0);
            vec_add_ab(&m->position, miniturret_platform_mobys_us[st->unk_6C] + 0x10, &v20);
        }
    }
    if ((u8)(m->state - 3) < 2) {
        miniturret_turn_step(m);
    }
    timer_tick_seconds(&st->timer);
    if (timer_tick_us(st->unk_40) != 0 || hero_state_us[0] == 0x74) {
        if (m->state != 9) {
            m->state = 8;
        }
    }
    miniturret_shot_hit(m);
    if ((u8)(m->state - 3) < 2) {
        miniturret_joint_collision_check(m);
        if (D_L01_00276EE0_0032AFB0.unk_100[(s8)st->unk_4E] == 0) {
            moby_anim_blend_flags(m, 1, 9, 0, 0);
            m->anim_speed = -1.0f;
            m->state = 5;
            joint_layer_free(st->unk_48);
            st->unk_48 = -1;
            st->unk_4C = 1;
            st->unk_50 = 0;
            st->unk_44 = 0;
            st->target_68 = 0;
            st->forward = st->forward2;
            st->unk_20 = st->forward2;
        }
    }
    if (m->state < 8) {
        if (st->hit != 0) {
            miniturret_ride_moby(m);
        }
    }
    if (900.0f < vec_distance_squared(&m->position, &hero_position_us)) {
        miniturret_turret_expire(m);
    }
    draw_callback_add(miniturret_turret_draw, m);
}
/* localdecomp:end func_L01_0032AFB0 */
