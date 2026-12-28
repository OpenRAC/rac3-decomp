#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/hero.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0036FA78 */
extern u8 hero_position_us[];
extern s32 D_L01_001DD9E0_0036FA78;
extern u8 *ball_touched_mobys_us[];
extern u8 disc_blade_weapon_row_index_us[];
extern s32 level_custom_gravity_us;
#include "vu0.h"
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} DiscWeaponRow;
extern struct Hero D_001A4BE0_0036FA78;
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    s32 unk_1C;
    vu0_q pos;
    u8 pad30[0x10];
    vu0_v4 normal;
} DiscCollisionResult;
extern DiscCollisionResult D_L01_001EAA80_0036FA78;
extern DiscWeaponRow D_L01_002C5640_0036FA78[];
__asm__(".extern D_L01_001DFBC0_0036FA78, 4");
__asm__(".extern D_L01_001DD9E0_0036FA78, 4");
extern s32 D_L01_001DFBC0_0036FA78;
extern s32 D_L01_001DFBC0_00370A48;
extern u8 sound_slots_base_us[];
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern f32 vec_length_us(void *);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *a, void *b);
extern void gravity_up(void *a, void *b);
extern f32 vec3_dot_us(void *a, void *b);
void disc_blade_glance_sparks_us(u8 *self, vu0_v4 *source);
void disc_blade_smoke_trail_us(u8 *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);

typedef struct {
    vu0_v4 velocity;
    vu0_v4 flat_velocity;
    u8 trail[0x170 - 0x20];
    s32 age;
    s32 claimer;
    f32 damage;
    s32 flags;
    u8 pad180[4];
    u8 *unk_184;
    s16 spin_reversed;
    s16 target;
    u8 pad18C[0x2C0 - 0x18C];
    s32 trail_count;
    s32 trail_newest;
    f32 trail_share;
    u8 pad2CC[4];
    s32 sound_slot;
    s32 level;
    s32 curve_slot;
    u8 *hit;
} DiscFlightVars;

/* Update for a flying Disc Blade disc: spins it, homes on its target, falls, reflects off walls,
   and hits or (at higher levels) passes through and splits. In its second state it bursts
   according to its level and removes itself. */
void blade_disc_update_us(struct Moby *m) {
    extern void *blade_disc_spawn(void *, void *, void *, s32, void *, s32, s32, f32);
    extern void mat4_from_mat3_us(void *, void *);
    extern void matrix_to_angles_us(void *, void *);
    extern void update_moby_transform_history(void *, s32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern s32 sound_slot_active_for_moby(u8 *, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void target_mark_draw(void *, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_set_state(void *, s32, s32);
    extern void ReleaseDeadOrExpiredSlots(s32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern void vec_reflect(void *, void *, void *);
    extern s32 ball_damage_us(void *, s32, f32, void *, void *);
    extern s32 target_claimed_free(s32, void *);
    extern void target_claim(s32, void *, s32);
    extern s32 rand_below_us(s32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void disc_blade_sprites_draw(void);
    extern void disc_blade_ribbon_draw(void);
    extern void clear_moby_transform_history(void *);
    extern void explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32, s32, s32, s32);
    extern void target_claims_release(s32);
    extern void sound_stop_us(s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(u8 *);
    vu0_v4 q90;
    vu0_v4 rot;
    struct {
        vu0_v4 b, c, d, e;
    } L;
    vu0_v4 w;
    vu0_v4 d100;
    DiscFlightVars *v = *(DiscFlightVars **)&m->pvar;
    struct DamageRecord *r;
    struct SoundSlot *e;
    s32 n;
    s32 count;
    s32 i;
    s32 j;
    s32 bit;
    f32 s;
    f32 len;
    f32 mag;
    f32 dist;
    f32 f;

    if (v->unk_184 == v->hit) {
        v->unk_184 = 0;
    }
    vec_rotate_axis_us(&m->matrix[0], &m->matrix[0], &m->matrix[2], DEG_TO_RAD(60.0f));
    vec_rotate_axis_us(&m->matrix[1], &m->matrix[1], &m->matrix[2], DEG_TO_RAD(60.0f));
    if (v->level > 0) {
        if (m->scale <= 0.035f) {
            m->scale = m->scale + 0.001f;
        }
    } else {
        if (m->scale <= 0.0225f) {
            m->scale = m->scale + 0.001f;
        }
    }
    s = 2.0f;
    if (v->spin_reversed != 0) {
        s = -2.0f;
    }
    quaternion_from_axis_angle_us(&rot, &v->flat_velocity, s * DEG_TO_RAD(1.0f));
    quat_rotate_vec_us(&m->matrix[0], &m->matrix[0], &rot);
    quat_rotate_vec_us(&m->matrix[1], &m->matrix[1], &rot);
    quat_rotate_vec_us(&m->matrix[2], &m->matrix[2], &rot);
    switch (m->state) {
    case 0: {
        mat4_from_mat3_us(&L.b, &m->matrix[0]);
        matrix_to_angles_us(&L.b, &m->rotation);
        update_moby_transform_history(v->trail, 0);
        if (v->unk_184 != 0) {
            struct DamageRecord *info = moby_damage_record_us(v->unk_184);
            struct BladeDiscTgt *tgt = v->unk_184;
            if (tgt == 0 || tgt->unk_20 == 0xFE || tgt->unk_20 == 0xFD) {
                v->unk_184 = 0;
            } else if (tgt->unk_24 == 0 || ((struct MobyClass *)tgt->unk_24)->kind != 5 ||
                (tgt->unk_30 & ((unsigned long)0x8010 << 29)) != ((unsigned long)0x8000 << 29)) {
                v->unk_184 = 0;
            } else if (info == 0 || *(f32 *)info <= 0.0f) {
                v->unk_184 = 0;
            }
        }
        if (sound_slot_active_for_moby(m, v->sound_slot) == 0) {
            v->sound_slot = moby_play_sound_us(0, 4, m);
        }
        q90 = m->position;
        projectile_curve_update(v->curve_slot, v, 0);
        vec_add_ab(&m->position, v, &m->position);
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(&m->position, &m->position);
        }
        if (v->unk_184 != 0) {
            target_mark_draw(&w, v->unk_184, 0);
            vec_sub_ab(&d100, &w, &m->position);
            vec_set_length_us(&d100, &d100, 0.1f);
            vec_add_ab(v, &d100, v);
            vec_set_length_us(v, v, 0.35f);
        }
        if (v->unk_184 == 0 && v->level < 4 && D_001A4BE0_0036FA78.state != 0x1D &&
            D_001A4BE0_0036FA78.look_cam_mode == 0 && v->age < 38) {
            projectile_gravity(&m->position, v, 0.00444444455f);
        }
        if (m->position.x < 2.0f || 1021.0f < m->position.x || m->position.y < 2.0f ||
            1021.0f < m->position.y || m->position.z < 2.0f || 1021.0f < m->position.z ||
            6561.0f < vec_distance_squared(hero_position_us, &m->position)) {
            moby_set_state(m, 1, -1);
        }
        if (v->target >= 4 && v->level < 5) {
            if ((D_L01_001DFBC0_0036FA78 & 0xF) != (((s32)m >> 8) & 0xF)) {
                goto count;
            }
        } else {
            if (D_L01_001DD9E0_0036FA78 < 15) {
                goto count;
            }
            if ((D_L01_001DFBC0_00370A48 & 0xF) != (((s32)m >> 8) & 0xF)) {
                goto count;
            }
        }
        if (2500.0f < vec_distance_squared(hero_position_us, &m->position)) {
            moby_set_state(m, 1, -1);
        }
    count:
        v->age = v->age + 1;
        ReleaseDeadOrExpiredSlots(v->claimer);
        if (coll_line_us(&q90, &m->position, 0, v->hit, 0) != 0) {
            w = *(vu0_v4 *)&D_L01_001EAA80_0036FA78.pos;
            if (v->level < 2 && D_L01_001EAA80_0036FA78.hit != 0 && D_L01_001EAA80_0036FA78.hit != ((u8 *)v->claimer) &&
                D_L01_001EAA80_0036FA78.hit != (u8 *)D_001A4BE0_0036FA78.body_moby &&
                ((D_L01_001EAA80_0036FA78.hit != 0 && ((struct Moby *)D_L01_001EAA80_0036FA78.hit)->pclass != 0 && (*(u8 **)&((struct Moby *)D_L01_001EAA80_0036FA78.hit)->pclass)[0x46] == 5) ||
                 moby_is_class_500_to_540_us(D_L01_001EAA80_0036FA78.hit) != 0)) {
                m->position = *(vu0_v4 *)&D_L01_001EAA80_0036FA78.pos;
                m->state = 1;
            } else {
                if (v->level == 0) {
                    moby_play_sound_us(1, 0, m);
                    vec_reflect(v, v, &D_L01_001EAA80_0036FA78.normal);
                } else if (v->level == 1) {
                    moby_play_sound_us(1, 0, m);
                    vec_reflect(v, v, &D_L01_001EAA80_0036FA78.normal);
                    len = vec_length_us(v);
                    n = ball_damage_us(&m->position, 1, 10.0f, D_001A4BE0_0036FA78.body_moby, 0);
                    for (i = 0; i < n; i++) {
                        struct Moby *t = ball_touched_mobys_us[i];
                        struct DamageRecord *r = moby_damage_record_us(t);
                        if (t != D_001A4BE0_0036FA78.body_moby && t != 0 && t->state != 0xFE && t->state != 0xFD &&
                            (u8 *)t->pclass != 0 && t->pclass->kind == 5 &&
                            (t->mode_flags & 0x1000) && r != 0 && 0.0f < *(f32 *)r &&
                            !(t->mode_flags & 2)) {
                            vu0_v4 d110;
                            target_mark_draw(&d100, t, 0);
                            vec_sub_ab(&d110, &d100, &m->position);
                            vec_set_length_us(v, &d110, len);
                            break;
                        }
                    }
                } else if (v->level >= 2) {
                    DiscCollisionResult *h = &D_L01_001EAA80_0036FA78;
                    if (h->hit == 0 || ((struct Moby *)h->hit)->pclass == 0 || (*(u8 **)&((struct Moby *)h->hit)->pclass)[0x46] != 5) {
                        moby_play_sound_us(1, 0, m);
                        vec_reflect(v, v, &h->normal);
                    } else {
                        r = moby_damage_record_us(h->hit);
                        if (r != 0) {
                            if (r->hit_sound == 0) {
                                moby_play_sound_us(3, 0, m);
                            } else if (r->hit_sound == 1) {
                                moby_play_sound_us(2, 0, m);
                            }
                        } else {
                            moby_play_sound_us(1, 0, m);
                        }
                    }
                    v->hit = D_L01_001EAA80_0036FA78.hit;
                    if (v->level >= 4 && D_L01_001DD9E0_0036FA78 < 15) {
                        d100 = v->velocity;
                        mag = vec_length_us(v);
                        d100.x = d100.x + rand_range_us(0.1f, 0.2f);
                        d100.y = d100.y + rand_range_us(0.1f, 0.2f);
                        d100.z = d100.z + rand_range_us(0.1f, 0.2f);
                        vec_set_length_us(&d100, &d100, mag);
                        v->target = v->target + 1;
                        bit = 1 << ((v->target - 1) >> 1);
                        if (rand_below_us(bit) == 0) {
                            blade_disc_spawn((void *)v->claimer, &m->position, &d100, 0x10000, 0, v->target,
                                              (s32)D_L01_001EAA80_0036FA78.hit, (D_L01_002C5640_0036FA78 + disc_blade_weapon_row_index_us[0])->damage);
                        }
                        if (rand_below_us(bit) != 0) {
                            moby_set_state(m, 1, -1);
                        }
                    }
                    dist = vec_length_us(v);
                    count = ball_damage_us(&m->position, 1, 10.0f, (u8 *)D_001A4BE0_0036FA78.body_moby, 0);
                    for (j = 0; j < count; j++) {
                        struct Moby *t = ball_touched_mobys_us[j];
                        struct DamageRecord *r = moby_damage_record_us(t);
                        if (t != (u8 *)D_001A4BE0_0036FA78.body_moby && t != 0 && t->state != 0xFE && t->state != 0xFD &&
                            (u8 *)t->pclass != 0 && t->pclass->kind == 5 &&
                            (t->mode_flags & 0x1000) &&
                            target_claimed_free(v->claimer, t) != 0 && r != 0 && 0.0f < *(f32 *)r &&
                            !(t->mode_flags & 2)) {
                            vu0_v4 d110;
                            target_claim(v->claimer, t, 500);
                            target_mark_draw(&d100, t, 0);
                            vec_sub_ab(&d110, &d100, &m->position);
                            vec_set_length_us(v, &d110, dist);
                            v->unk_184 = 0;
                            break;
                        }
                    }
                }
                d100 = *(vu0_v4 *)&D_L01_001EAA80_0036FA78.pos;
                disc_blade_glance_sparks_us(m, &d100);
                m->matrix[0] = v->velocity;
                vec_set_length_us(&m->matrix[0], &m->matrix[0], 1.0f);
                vec3_cross_us(&m->matrix[2], &D_001A4BE0_0036FA78.body_moby->matrix[1], &m->matrix[0]);
                vec3_cross_us(&m->matrix[1], &m->matrix[0], &m->matrix[2]);
                *(vu0_q *)&v->flat_velocity = *(vu0_q *)&v->velocity;
                if (level_custom_gravity_us != 0 || D_001A4BE0_0036FA78.gravity_boots_on != 0) {
                    vu0_v4 d110;
                    vu0_v4 d120;
                    gravity_up(((u8 *)&D_001A4BE0_0036FA78.pos), &d110);
                    f = vec3_dot_us(v, &d110);
                    vec_scale_us(&d120, &d110, f);
                    vec_sub_ab(&v->flat_velocity, v, &d120);
                } else {
                    v->flat_velocity.z = 0.0f;
                    vec_set_length_us(&v->flat_velocity, &v->flat_velocity, 1.0f);
                }
            }
            if (v->level >= 2) {
                {
                DiscDamageRecord probe;
                d100 = v->velocity;
                vec_scale_us(&d100, &d100, 3.0f);
                d100.w = 5627.9248f;
                damage_info_fill(&probe, m, v->flags, v->damage, &d100);
                probe.unk_18 = 0;
                probe.unk_19 = 1;
                probe.unk_1A = *(u16 *)&m->oclass;
                ball_damage_us(&m->position, 0, 1.0f, m, &probe);
                }
            } else {
                DiscDamageRecord probe;
                d100 = v->velocity;
                vec_scale_us(&d100, &d100, 3.0f);
                d100.w = 5627.9248f;
                damage_info_fill(&probe, m, v->flags, v->damage, &d100);
                probe.unk_18 = 0;
                probe.unk_19 = 1;
                probe.unk_1A = *(u16 *)&m->oclass;
                if (coll_line_us(&q90, &m->position, 2, v->hit, 0) != 0) {
                    vec_reflect(v, v, &D_L01_001EAA80_0036FA78.normal);
                } else if (ball_damage_us(&m->position, 0, 1.0f, m, &probe) != 0) {
                    m->state = 1;
                }
            }
        }
        if (v->level >= 3) {
            if (v->age >= 401) {
                m->state = 1;
            }
        } else {
            if (v->age >= 201) {
                m->state = 1;
            }
        }
        break;
    }
    case 1: {
        clear_moby_transform_history(v->trail);
        if (v->level >= 4) {
            D_L01_001DD9E0_0036FA78 = D_L01_001DD9E0_0036FA78 - 1;
            explosion_spawn_us(&m->position, 0, 1, 1, 1, 10, 0, 0, 0.5f, 0.0f,
                              (D_L01_002C5640_0036FA78 + disc_blade_weapon_row_index_us[0])->damage * 0.5f, 4.0f, 0, 0, 0, 0, 0, 0,
                              0x10000, 0, 0x384EFF, 0x33FF, 0x404FFF, 0x20FF, 0x8FFF, 0x30FF, 0x7F60A0FF,
                              0x280000FF, 0x30FF, 0);
        } else if (v->level == 3) {
            explosion_spawn_us(&m->position, 1, 25, 20, 20, 20, 45, 0, 0.5f, 0.0f,
                              (D_L01_002C5640_0036FA78 + disc_blade_weapon_row_index_us[0])->damage * 0.5f, 4.0f, 1, 1, 0, 0, 1, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else if (v->level == 2) {
            explosion_spawn_us(&m->position, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                              0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        } else {
            explosion_spawn_us(&m->position, 0, 1, 1, 1, 20, 0, 1, 0.3f, 0.0f, 1.0f, 0.75f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
        }
        moby_play_sound_us(4, 0, m);
        target_claims_release(v->claimer);
        if (v->sound_slot != -1) {
            e = sound_slots_base_us + v->sound_slot * 0x80;
            if (e->owner == m && e->state != 0) {
                sound_stop_us(v->sound_slot);
            }
        }
        v->sound_slot = -1;
        projectile_curve_release(v->curve_slot);
        moby_remove_us(m);
        return;
    }
    }
    L.b = m->position;
    L.b.w = 0.5f;
    if (sphere_frustum_classify_us(&L.b, 96.0f) > 0) {
        draw_callback_add(disc_blade_sprites_draw, m);
        L.c = m->position;
        disc_blade_smoke_trail_us((u8 *)m, &L.c, &q90);
    }
    if (v->level > 0 && m != 0 && m->state != 0xFE && m->state != 0xFD && !(m->mode_flags & 2)) {
        if (v->level < 4) {
            f = (f32)(D_L01_001DFBC0_0036FA78 % 6) * 0.16666667f;
            v->trail_share = f;
            if (f == 0.0f) {
                v->trail_newest = (v->trail_newest + 1) % 6;
                if (v->trail_count < 6) {
                    v->trail_count = v->trail_count + 1;
                }
            }
        } else {
            f = (f32)(D_L01_001DFBC0_00370A48 % 4) * 0.25f;
            v->trail_share = f;
            if (f == 0.0f) {
                v->trail_newest = (v->trail_newest + 1) % 4;
                if (v->trail_count < 4) {
                    v->trail_count = v->trail_count + 1;
                }
            }
        }
        draw_callback_add(disc_blade_ribbon_draw, m);
    }
    m->matrix[0].w = 0;
    m->matrix[1].w = 0;
    m->matrix[2].w = 0;
    m->rotation.w = 0;
}
/* localdecomp:end func_L01_0036FA78 */
