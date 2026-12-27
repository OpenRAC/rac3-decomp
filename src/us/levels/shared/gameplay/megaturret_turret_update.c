#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0032DE00 */
typedef struct {
    vu0_v4 from, position, velocity;
    u8 *hit;
    s32 *info;
    s32 kind;
    f32 radius, step, scale;
    s32 zero48, zero4c, enabled;
    u8 *surface;
    s32 enabled58;
    f32 skin;
} ShotBounceQuery;

extern s32 miniturret_next_platform_slot_us;
__asm__(".extern D_L01_001DCE8C, 16");
extern f32 megaturret_gravity_us;
__asm__(".extern D_L01_001DCEF0, 4");
extern f32 megaturret_bounce_keep_us;
__asm__(".extern D_L01_001DCEF8, 4");
extern void *water_tiles_us;
__asm__(".extern D_L01_001E1110, 4");
extern void *D_L01_001E1118_0032DE00;
__asm__(".extern D_L01_001E1118_0032DE00, 16");
extern u8 *miniturret_platform_mobys_us[];
extern f32 miniturret_platform_offsets_us[][3];
extern u8 *carry_platform_us;
extern s32 D_L01_001D673C_0032DE00, D_L01_001D6740_0032DE00;
__asm__(".extern D_L01_001D673C_0032DE00, 16");
__asm__(".extern D_L01_001D6740_0032DE00, 16");
extern u8 *ball_touched_mobys_us[];
extern vu0_v4 hero_position_us;
extern s32 hero_state_us[];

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
extern void projectile_gravity(void *, void *, f32);
extern s32 shot_bounce_resolve(ShotBounceQuery *, s32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 material_class(void *);
extern void water_grid_disturb(void *, void *, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern s32 moby_list_add(void *, void *);
extern void megaturret_list_pick_nearest(void);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void megaturret_target_find(void *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_short_us(void *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void megaturret_missile_fire_us(void *);
extern void megaturret_target_aim(void *);
extern s32 joint_layer_alloc(void *, s32);
extern void megaturret_turret_sink_us(void *);
extern void megaturret_sink_bubbles_us(void *);
extern void small_blast_spawn_us(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern void moby_list_remove(void *, s32);
extern void moby_remove_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_fade_move(void *, void *, void *, void *, void *, s32, s32, s32, u32, u32);
extern void rand_direction_us(void *, f32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 megaturret_ground_below(void *, void *, void *, f32);
extern void megaturret_turn_step(void *);
extern s32 timer_tick_us(u8 *);
extern void megaturret_joint_collision_check(void *);
extern void megaturret_ride_moby(void *);
extern void draw_callback_add(void (*)(void *), void *);
extern void megaturret_turret_draw(void *);

extern MegaturretList D_L01_00278A10_0032DE00;
extern struct Hero D_001A4BE0_0032DE00;
/* Copies three floats. */
static __inline__ void copy3_0032E2D0(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
/* Update of the upgraded, missile-firing Miniturret. States 1 to 9 follow the plain turret (fly,
   deploy, search, fire, fold, wait, sink, explode, remove); 10 and 11 move it to a new spot near
   the hero, which it does when enemies are near the hero but the turret is far away. */
void megaturret_turret_update_us(struct Moby *m) {
    struct MegaturretVars *p = m->pvar;
    vu0_v4 old_position;
    s32 info[2];
    vu0_v4 direction, forward, quaternion, axis, rotation[3];
    ShotBounceQuery query;
    vu0_v4 delta, inverse[4];
    s32 collision, c, idx, n, found;
    f32 angle;
    struct Moby *o;
    u8 **it;

    switch (m->state) {
    case 0:
        m->state = 1;
        {
            s32 id = miniturret_next_platform_slot_us;
            p->unk_6C = id;
            miniturret_next_platform_slot_us = (id + 1) % 100;
        }
        p->timer_90 = 180;
        m->collision = 0;
    case 1:
        gravity_up(&m->position, &direction);
        vec_set_length_us(&forward, &m->matrix[2], 1.0f);
        vec3_cross_us(&axis, &forward, &direction);
        angle = vec3_dot_us(&forward, &direction) * 0.5f;
        vec_scale_us(&quaternion, &axis, fast_sin_us(angle));
        quaternion.w = fast_cos_us(angle);
        front_mat3_from_quat_us(&quaternion, rotation);
        matrix_multiply_us(&m->matrix[0], rotation, &m->matrix[0]);
        old_position = m->position;
        vec_add_ba(&m->position, &m->position, p);
        projectile_curve_update(p->curve, p, 0);
        projectile_gravity(&m->position, p, megaturret_gravity_us * 0.000277777785f);
        info[0] = 0;
        info[1] = 0xC5A;
        query.from = old_position;
        query.position = m->position;
        query.velocity = p->velocity;
        query.info = info;
        query.radius = 0.13f;
        query.step = megaturret_bounce_keep_us;
        query.scale = 0.5555556f;
        query.skin = 0.0962f;
        query.hit = m;
        query.kind = 2;
        query.zero48 = 0;
        query.zero4c = 0;
        query.enabled = 1;
        query.enabled58 = 1;
        collision = shot_bounce_resolve(&query, -1);
        m->position = query.position;
        p->velocity = query.velocity;
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(&m->position, &m->position);
        }
        if (collision != 2) {
            break;
        }
        if (query.hit == 0 || (((struct Moby *)query.hit)->oclass != 0xCB && ((struct Moby *)query.hit)->oclass != 0x1366 &&
                               ((struct Moby *)query.hit)->oclass != 0x1367)) {
            struct MegaturretTurretHit *hit;
            qzero(p);
            hit = query.hit;
            p->hit = hit;
            if (hit != 0) {
                p->unk_74 = hit->unk_10;
                p->unk_78 = hit->unk_14;
                p->unk_7C = hit->unk_18;
            }
            c = material_class(query.surface);
            if (c == collision) {
                p->velocity.z = -0.0250000022f;
                m->state = 7;
                if (query.surface == 0) {
                    u8 *effect;
                    water_grid_disturb(water_tiles_us, D_L01_001E1118_0032DE00, 1, m->position.x, m->position.y, 0.5f, -0.35f);
                    effect = fx_ring_spawn_level(&m->position, 3, 2.0f, 1.025f);
                    if (effect != 0) {
                        effect[0x23] = 0x70;
                    }
                }
            } else if (c == 1) {
                m->state = 8;
            } else {
                p->slot_index = moby_list_add(&D_L01_00278A10_0032DE00, m);
                megaturret_list_pick_nearest();
                if (D_L01_00278A10_0032DE00.slot[p->slot_index] != 0) {
                    m->state = 2;
                    class_sound_play(1, 0, m, 0x1367);
                    moby_anim_blend_flags(m, 1, 0, 0, 0);
                } else {
                    m->state = 6;
                }
            }
            projectile_curve_release(p->curve);
            miniturret_platform_mobys_us[p->unk_6C] = carry_platform_us;
            if (carry_platform_us != 0) {
                vec_sub_ab(&delta, &m->position, carry_platform_us + 0x10);
                matrix_transpose_rotation_us(inverse, miniturret_platform_mobys_us[p->unk_6C] + 0xC0);
                vec4_transform_us(&delta, &delta, inverse);
                copy3_0032E2D0(miniturret_platform_offsets_us[p->unk_6C], (f32 *)&delta);
            }
            m->collision = m->pclass->collision;
        } else {
            vec_scale_us(p, p, 1.1f);
        }
        break;
    case 2:
        if (6.5f <= moby_anim_frame_number(m)) {
            moby_anim_blend_flags(m, 2, 0, 0, 0);
            m->state = 3;
        }
        break;
    case 3:
        megaturret_target_find(m);
        o = p->hit;
        if (o != 0) {
            if (o->state == 0xFE) {
                m->collision = 0;
                p->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m->state = 1;
                p->hit = 0;
            } else if (o->state == 0xFD) {
                m->collision = 0;
                p->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m->state = 1;
                p->hit = 0;
            }
        }
        if (D_001A4BE0_0032DE00.gravity_boots_on == 0 && D_L01_001D673C_0032DE00 == 0 && D_L01_001D6740_0032DE00 == 0) {
            if (400.0f < dist2_xy(&D_001A4BE0_0032DE00.pos, &m->position) && timer_tick_short_us(&p->timer_90) != 0) {
                s32 j;
                found = 0;
                n = ball_damage_us(&D_001A4BE0_0032DE00.pos, 1, D_001A4BE0_0032DE00.body_moby, 0, 20.0f);
                for (j = 0; j < n; j++) {
                    o = ball_touched_mobys_us[j];
                    if (o != 0 && o->pclass != 0 && (((u8 *)o->pclass))[0x46] == 5) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    p->timer_90 = rand_int_us(180, 240);
                    moby_set_state(m, 10, -1);
                }
            }
        }
        break;
    case 4:
        megaturret_target_aim(m);
        megaturret_missile_fire_us(m);
        o = p->hit;
        if (o != 0) {
            if (o->state == 0xFE) {
                m->collision = 0;
                p->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m->state = 1;
                p->hit = 0;
            } else if (o->state == 0xFD) {
                m->collision = 0;
                p->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
                m->state = 1;
                p->hit = 0;
            }
        }
        break;
    case 5:
        if (moby_anim_frame_number(m) <= 1.0f) {
            moby_anim_blend_flags(m, 0, 0, 0, 0);
            m->anim_speed = 1.0f;
            m->state = 6;
        }
        break;
    case 6:
        if (D_L01_00278A10_0032DE00.slot[p->slot_index] != 0) {
            m->state = 2;
            class_sound_play(1, 0, m, 0x1367);
            moby_anim_blend_flags(m, 1, 0, 0, 0);
            p->unk_48 = joint_layer_alloc(m, 0);
        }
        break;
    case 7:
        megaturret_turret_sink_us(m);
        megaturret_sink_bubbles_us(m);
        break;
    case 8:
        class_sound_play(3, 0, m, 0x1367);
        small_blast_spawn_us(m, &m->position, -1, 0.5f, 13.0f);
        m->state = 9;
        m->mode_flags = m->mode_flags | 0x41;
        break;
    case 9:
        if (p->unk_48 != -1) {
            joint_layer_free(p->unk_48);
        }
        if (p->slot_index != -1) {
            moby_list_remove(&D_L01_00278A10_0032DE00, p->slot_index);
        }
        moby_remove_us(m);
        return;
    case 11:
        if (p->phase == 2) {
            moby_set_state(m, 3, -1);
            break;
        }
        if ((*(unsigned long *)&p->unk_92[6] & 0xFFFFFFFF00000000UL) == 0x0001002800000000UL) {
            moby_play_sound_us(5, 0, m);
        }
        moby_fade_move(m, &p->timer_9C, &p->phase, p->position, &m->rotation, 2, 3, 45, 0xFF8040, 0x8F1010);
        break;
    case 10:
        rand_direction_us(&delta, 3.0f, 6.5f);
        vec_add_ab(&delta, &delta, &hero_position_us);
        if (delta.z < hero_position_us.z) {
            delta.z = hero_position_us.z;
        }
        delta.z = raycast_down_height_us(&delta, 0, 0, 0.5f) + 1.0f;
        if (megaturret_ground_below(p->position, &delta, m, 10.0f) != 0 &&
            400.0f < dist2_xy(&hero_position_us, &m->position) && hero_ground_carry_check() == 0) {
            moby_set_state(m, 11, -1);
            moby_play_sound_us(5, 0, m);
            p->phase = 0;
            p->timer_9C = 45;
            break;
        }
        moby_set_state(m, 3, -1);
        break;
    case 12:
        break;
    default:
        break;
    }
    if (m->state >= 2 && miniturret_platform_mobys_us[p->unk_6C] != 0) {
        copy3_0032E2D0((f32 *)&direction, miniturret_platform_offsets_us[p->unk_6C]);
        direction.w = 0.0f;
        vec_rotate_by_matrix_us(&direction, &direction, miniturret_platform_mobys_us[p->unk_6C] + 0xC0);
        vec_add_ab(&m->position, miniturret_platform_mobys_us[p->unk_6C] + 0x10, &direction);
    }
    if (m->state == 3 || m->state == 4) {
        megaturret_turn_step(m);
    }
    timer_tick_seconds(&p->timer_5C);
    if (timer_tick_us(p->unk_40) != 0 || hero_state_us[0] == 0x74) {
        if (m->state != 9) {
            m->state = 8;
        }
    }
    if (m->state == 3 || m->state == 4) {
        megaturret_joint_collision_check(m);
        if (D_L01_00278A10_0032DE00.slot[p->slot_index] == 0) {
            moby_anim_blend_flags(m, 1, 9, 0, 0);
            m->state = 5;
            m->anim_speed = -1.0f;
            joint_layer_free(p->unk_48);
            p->unk_48 = -1;
            p->unk_4C = 1;
            p->unk_50 = 0;
            p->unk_44 = 0;
            p->target = 0;
            p->unk_30 = p->unk_10;
            p->unk_20 = p->unk_10;
        }
    }
    if (m->state < 8 && p->hit != 0) {
        if ((s32)((struct Moby *)p->hit)->pclass != 0) {
            megaturret_ride_moby(m);
        } else {
            p->hit = 0;
        }
    }
    draw_callback_add(megaturret_turret_draw, m);
}
/* localdecomp:end func_L01_0032DE00 */
