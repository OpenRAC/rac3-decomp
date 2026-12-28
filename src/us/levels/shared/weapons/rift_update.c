#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef struct OpenRiftMoby OpenRiftMoby;
extern struct Hero hero_us;
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_squared(f32 *, f32 *);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_00373990 */


extern u8 sound_slots_base_us[];
extern u8 item_weapon_rows_us[];
extern u8 item_xp_us[];
extern vu0_v4 hero_position_us[];
extern vu0_v4 D_L01_001E2A40_00373990[];
extern vu0_v4 camera_transform_us[];
extern vu0_v4 camera_matrix_us[];
extern struct CollResult coll_result_us;
extern struct LightSlots light_slots_us[];
extern u8 zero_vector_us_l01;
extern u8 *particle_type_textures_us[];
extern u8 *ball_touched_mobys_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u32 challenge_current_index_us;
__asm__(".extern D_L01_001D7BE0, 4");

extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern f32 vec_length_us(void *);
extern void projectile_curve_update(void *, void *, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void light_remove(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void rift_flight_draw(void *);
extern void rift_open_draw_us(void *);
extern void rift_close_draw_us(void *);
extern void rift_flight_trail_us(void *, void *, void *);
extern f32 rand_range_us(f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 rift_slots_full(void);
extern void rift_slot_evict(void);
extern void rift_slot_add(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 moby_is_class_500_to_540_us(void *);
extern void lightning_bolt_spawn_us(void *, s32, void *, void *, s32);
extern u8 **moby_linked_moby_ref(void *);
extern f32 func_L01_00445208_00373990(void *, void *, void *, f32, f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_update_bounds_us(void *);
extern f32 vec_distance_us(void *, void *);
extern s32 challenge_kill_bolts(void);
extern void crate_deactivate(void *);
extern void rift_slot_remove(void *);
extern void projectile_curve_release(void *);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} RiftUpdateTbl;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} RiftRecord2Unk24;

typedef struct {
    /* 0x000 */ u8 pad_00[0x12C];
    /* 0x12C */ s32 unk_12C;
} RiftRecord2Unk68;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} RiftUpdatePos;





/* A Veldin projectile's update (shared by 34 levels): state 0 flies and collides, 1 sets up the 24
 * vector pairs, 2 spawns particles and hunts a target, 3 and 4 wind down. The particle chains are
 * per-instruction VU0 asm with TImode operands, as in L03_003AF848.c. */
void rift_update_us(struct Moby *self) {
    UpdateState *state = self->pvar;
    u8 *target;
    struct SoundSlot *entry;
    vu0_v4 f[12];
    f32 scale;
    s32 ia, ib, ic, id2, ie, if_, ig;
    s32 n, k, k1, k2, id, life, rint;
    struct RiftRecord2 *p;
    struct Moby *m;
    struct RiftRecord *q;
    struct MobyClass *cls;
    struct ItemXpRecord *pd;
    f32 zf;

    if (hero_ground_carry_check()) {
        vec_copy_unless_flag((&self->position), (&self->position));
    }

    switch (self->state) {
    case 0:
        f[0] = self->position;
        scale = vec_length_us(&state->velocity);
        projectile_curve_update(state->effect, state, 0);
        vec_add_ba((&self->position), &state->velocity, (&self->position));
        state->rotation = angle_add_us(state->rotation, DEG_TO_RAD(2000.0f) * NTSC_FRAME_TIME);
        vec_set_length_us(&state->directionA, &state->directionA,
                      fast_sin_us(state->rotation) * 0.05f);
        vec_set_length_us(&state->directionB, &state->directionB,
                      fast_sin_us(state->rotation) * 0.05f);
        vec_add_ba(&state->velocity, &state->directionA, &state->velocity);
        vec_add_ba(&state->velocity, &state->directionB, &state->velocity);
        vec_set_length_us(&state->velocity, &state->velocity, scale);
        vec_set_length_us(&state->velocity, &state->velocity, scale * 0.920000017f);
        if (self->position.x < 2.0f || 1021.0f < self->position.x ||
            self->position.y < 2.0f || 1021.0f < self->position.y ||
            self->position.z < 2.0f || 1021.0f < self->position.z) {
            if (state->sound != -1) {
                light_remove(state->sound);
            }
            state->sound = -1;
            projectile_curve_release(state->effect);
            moby_remove_us(self);
            return;
        }
        state->timer++;
        if (coll_line_us(&f[0], (&self->position), 0, self, 0)) {
            self->position = *(&coll_result_us.pos);
            *(vu0_q *)&f[1] = ((RiftUpdatePos *)(&coll_result_us.pos))->unk_20;
            vec_set_length_us(&f[1], &f[1], 0.5f);
            vec_add_ba((&self->position), (&self->position), &f[1]);
            state->timer = 0;
            moby_set_state(self, 1, -1);
            f[2] = state->velocity;
            vec_scale_us(&f[2], &f[2], 3.0f);
            f[2].w = 5627.9248046875f;
            zf = 0.0f;
            damage_info_fill(&f[3], self, 0x10000, zf, &f[2]);
            ((HitInfo *)&f[3])->unk_18 = 0;
            ((HitInfo *)&f[3])->unk_19 = 1;
            ((HitInfo *)&f[3])->oclass = self->oclass;
            if (coll_result_us.moby != 0) {
                if ((u8 *)coll_result_us.moby != (u8 *)state->unk_38) {
                    ball_damage_us((&coll_result_us.pos), 0, 1.0f, self, &f[3]);
                }
            } else {
                ball_damage_us(((u8 *)&coll_result_us.pos), 0, 1.0f, self, &f[3]);
            }
        }
        if (state->sound == -1) {
            state->sound = light_add_floats((&self->position), 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            struct LightSlots *row = &light_slots_us[state->sound];
            *(vu0_v4 *)&row->pos = self->position;
            row->w = 5.0f;
            row->red = 0.45f;
            row->green = 0.2f;
            row->blue = 1.0f;
            row->x = 0;
        }
        f[1] = self->position;
        f[1].w = 0.5f;
        if (sphere_frustum_classify_us(&f[1], 96.0f) > 0) {
            draw_callback_add(rift_flight_draw, self);
            f[2] = self->position;
            rift_flight_trail_us(self, &f[2], &f[0]);
        }
        if (state->timer >= 36) {
            state->timer = 0;
            moby_set_state(self, 1, -1);
        }
        return;
    case 1: {
        for (ia = 0; ia < 24; ia++) {
            state->phase[ia] = rand_range_us(DEG_TO_RAD(50.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
            state->crossScale = state->scale * 0.1f;
            rand_direction_us(&state->base[ia], 1.0f, 1.0f);
            vec_sub_ab(&f[1], D_L01_001E2A40_00373990, (&self->position));
            vec_set_length_us(&f[1], &f[1], 1.0f);
            vec3_cross_us(&state->vectors[ia], &state->base[ia], &f[1]);
            vec_set_length_us(&state->vectors[ia], &state->vectors[ia], state->crossScale);
        }
        if (state->sound != -1) {
            light_remove(state->sound);
        }
        state->sound = -1;
        if (rift_slots_full() && state->target == 0) {
            rift_slot_evict();
        }
        rift_slot_add(self);
        moby_set_state(self, 2, -1);
        return;
    }
    case 2:
        state->timer++;
        if ((state->target == 0 && state->timer >= 601) ||
            (state->target != 0 && 2500.0f < vec_distance_squared((f32 *)(state->target + 0x10), &self->position.x))) {
            state->timer = 0;
            moby_set_state(self, 3, -1);
        }
        if ((state->target == 0 && 900.0f < vec_distance_squared(&self->position.x, (f32 *)(hero_position_us))) ||
            (state->target != 0 && 2500.0f < vec_distance_squared((f32 *)(state->target + 0x10), (f32 *)(hero_position_us)))) {
            state->timer = 0;
            moby_set_state(self, 3, -1);
        }
        state->intensity += 0.005f;
        if (state->intensity > 0.75f) {
            state->intensity = 0.75f;
        }
        if (!sound_slot_active_for_moby(self, state->entry)) {
            state->entry = moby_play_sound_us(0, 4, self);
        }
        f[1] = self->position;
        f[1].w = 0.5f;
        if (sphere_frustum_classify_us(&f[1], 96.0f) > 0) {
            f32 s20, s23, s22;
            draw_callback_add(rift_open_draw_us, self);
            for (ib = 0; ib < 4; ib++) {
                s32 rint;
                s32 life;
                struct Particle *p;
                rint = (s32)rand_range_signed_us(2.0f, 5.0f);
                rand_direction_us(&f[2], state->scale, state->scale * 2.200000047683716f);
                {
                    vu0_q x, y, c;
                    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&self->position));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[10]) : "j"(c));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[2]));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&self->position));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[2]) : "j"(x));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[2]));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[10]));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[3]) : "j"(c));
                }
                vec_set_length_us(&f[3], &f[3],
                              rand_range_us(state->scale + state->scale, state->scale * 2.700000047683716f) *
                                  NTSC_FRAME_TIME);
                life = rand_int_us(20, 25);
                p = particle_spawn_sprite_us(&f[2], &f[3], life, 0x804040, rint, 0, 0x7F,
                                      state->scale * 0.800000011920929f * 210000.0f,
                                      rand_range_us(state->scale * 0.30000001192092896f, state->scale * 0.5f) * 210000.0f,
                                      0.0f, 6);
                if (p != 0) {
                    p->texture = *particle_type_textures_us[23];
                }
            }
            s20 = state->scale * 0.800000011920929f;
            s23 = state->scale * 0.4000000059604645f;
            s22 = state->scale * 0.6000000238418579f;
            gravity_up((&self->position), &f[4]);
            vec_set_length_us(&f[4], &f[4], -5.0f);
            vec_add_ab(&f[5], (&self->position), &f[4]);
            if (coll_line_us((&self->position), &f[5], 0, self, 0)) {
                *(vu0_q *)&f[2] = *(vu0_q *)&((RiftUpdatePos *)(&coll_result_us.pos))->unk_20;
                *(vu0_q *)&f[3] = *(vu0_q *)((u8 *)&coll_result_us.pos);
                vec_set_length_us(&f[2], &f[2], 0.05f);
                vec_add_ba(&f[3], &f[3], &f[2]);
                vec_set_length_us(&f[2], &f[2], 1.0f);
                vec_sub_ab(&f[6], camera_transform_us, (&self->position));
                vec3_cross_us(&f[7], &f[6], &f[2]);
                vec_set_length_us(&f[7], &f[7],
                              rand_range_us(state->scale + state->scale, state->scale * 3.0f));
                for (ic = 0; ic < 5; ic++) {
                s32 rint;
                s32 life;
                struct Particle *p;
                    rint = (s32)rand_range_signed_us(2.0f, 5.0f);
                    vec_rotate_axis_us(&f[8], &f[7], &f[2], rand_angle_us());
                    {
                        vu0_q x, y, c;
                        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&self->position));
                        *(vu0_q *)&f[11] = c;
                        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[8]));
                        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[3]));
                        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                        *(vu0_q *)&f[8] = x;
                        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[8]));
                        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[11]));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                        __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[9]) : "j"(c));
                    }
                    vec_set_length_us(&f[9], &f[9], state->scale * 4.0f * NTSC_FRAME_TIME);
                    life = rand_int_us(20, 25);
                    p = particle_spawn_sprite_us(&f[8], &f[9], life, 0x404040, rint, 0, 0x7F,
                                          s20 * 210000.0f,
                                          rand_range_us(s23, s22) * 210000.0f, 0.0f, 6);
                    if (p != 0) {
                        p->texture = *particle_type_textures_us[23];
                        if (ic == 3) {
                            p->blend = 0x44;
                        }
                    }
                    if (ic == 3) {
                        if (rand_below_us(2)) {
                            f32 s;
                            s32 col;
                            struct Particle *p2;
                            s = rand_range_us(0.05999999865889549f, 0.12999999523162842f);
                            col = rand_below_us(3) ? 0x263438 : 0x273538;
                            vec_set_length_us(&f[9], &f[9], 0.108333342f);
                            n = rand_int_us(15, 20);
                            p2 = particle_spawn_sprite_us(&f[8], &f[9], n, col, -2, 0x7F, 0x7F,
                                                  s * 210000.0f, s * 210000.0f,
                                                  0.00433333358f, 0);
                            if (p2 != 0) {
                                p2->texture = (particle_type_textures_us[0x61])[rand_below_us(3) + 0xA];
                                p2->blend = 0x44;
                            }
                        }
                    }
                }
            }
            vec_set_length_us(&f[2], camera_matrix_us, -0.05000000074505806f);
            vec_add_ba(&f[3], camera_matrix_us, (&self->position));
            vec_add_ab(&f[3], &f[3], &f[2]);
            vec_set_length_us(&f[6], &camera_matrix_us[2],
                          rand_range_us(state->scale + state->scale, state->scale * 3.0f));
            for (id2 = 0; id2 < 5; id2++) {
                s32 rint;
                s32 life;
                struct Particle *p;
                rint = (s32)rand_range_signed_us(2.0f, 5.0f);
                vec_rotate_axis_us(&f[7], &f[6], &f[2], rand_angle_us());
                vec_add_ab(&f[7], &f[7], &f[3]);
                vec_sub_ab(&f[8], &self->position, &f[7]);
                vec_set_length_us(&f[8], &f[8], state->scale * 4.0f * NTSC_FRAME_TIME);
                life = rand_int_us(20, 25);
                p = particle_spawn_sprite_us(&f[7], &f[8], life, 0x404040, rint, 0, 0x7F,
                                      s20 * 210000.0f,
                                      rand_range_us(s23, s22) * 210000.0f, 0.0f, 6);
                if (p != 0) {
                    p->texture = *particle_type_textures_us[23];
                    if (id2 == 3) {
                        p->blend = 0x44;
                    }
                }
            }
        }
        if ((weapon_table_l01_us + item_weapon_rows_us[0x5F])->level >= 4) {
            n = ball_damage_us((&self->position), 1, state->scale + 4.5f, (void *)(s32)hero_us.body_moby, 0);
            if (n > 0) {
                u8 **tbl = ball_touched_mobys_us;
                for (k1 = n; k1 != 0; k1--, tbl++) {
                    struct Moby *m;
                    struct MobyClass *cls;
                    s32 id, cc;
                    struct DamageRecord *q;
                    m = *tbl;
                    if (m == 0) {
                        continue;
                    }
                    cls = (struct MobyClass *)m->pclass;
                    if (cls == 0 || cls->kind != 5) {
                        if (!moby_is_class_500_to_540_us(m)) {
                            continue;
                        }
                        m = *tbl;
                    }
                    id = m->oclass;
                    if (id == 0x1F8) {
                        continue;
                    }
                    if (id == 0x1699) {
                        continue;
                    }
                    cc = 0x165C;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x1612;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x16FA;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x16CB;
                    if (id == cc) {
                        continue;
                    }
                    if (m->mode_flags & 2) {
                        continue;
                    }
                    q = moby_damage_record_us(m);
                    if (q == 0 || q->riftable == 0) {
                        continue;
                    }
                    zf = 0.0f;
                    if (zf < q->health) {
                        if (rand_below_us(0x12) == 0) {
                            *(vu0_q *)&f[2] = ((RiftUpdateTbl *)(*tbl))->unk_10;
                            lightning_bolt_spawn_us(*tbl, 0x800530, &f[2], self, 0);
                        }
                    }
                }
            }
        }
        target = state->target;
        if (target == 0) {
            s32 count;
                        count = ball_damage_us((&self->position), 1, state->scale + 9.0f, (void *)(s32)hero_us.body_moby, 0);
            for (k2 = 0; k2 < count; k2++) {
                struct Moby *m;
                struct MobyClass *cls;
                s32 id, cc;
                struct DamageRecord *q;
                m = ball_touched_mobys_us[k2];
                if (m == 0) {
                    continue;
                }
                cls = (struct MobyClass *)m->pclass;
                if (cls == 0 || cls->kind != 5) {
                    if (!moby_is_class_500_to_540_us(m)) {
                        continue;
                    }
                    m = ball_touched_mobys_us[k2];
                    cc = 0x1F8;
                } else {
                    cc = 0x1F8;
                }
                id = m->oclass;
                if (id == cc) {
                    continue;
                }
                if (id == 0x1699 || id == 0x165C || id == 0x1612 || id == 0x16FA ||
                    id == 0x16CB) {
                    continue;
                }
                if (m->mode_flags & 2) {
                    continue;
                }
                q = moby_damage_record_us(m);
                if (((struct Moby *)ball_touched_mobys_us[k2])->oclass == 0x1BF5 && q != 0) {
                    f32 d = q->health;
                    if (0.0f < d &&
                        d <= ((weapon_table_l01_us + item_weapon_rows_us[0x5F])->damage * state->scale) * 2.0f) {
                        q->swallowed = 1;
                        return;
                    }
                }
                if (moby_is_class_500_to_540_us(ball_touched_mobys_us[k2])) {
                    state->target = ball_touched_mobys_us[k2];
                    f[2] = state->velocity;
                    vec_scale_us(&f[2], &f[2], 3.0f);
                    f[2].w = 5627.9248046875f;
                    damage_info_fill(&f[3], self, 0x10000, 1.0f, &f[2]);
                    ((HitInfo *)&f[3])->unk_19 = 1;
                    ((HitInfo *)&f[3])->oclass = (u16)self->oclass;
                    ((HitInfo *)&f[3])->unk_18 = 0;
                    ball_damage_us(ball_touched_mobys_us[k2] + 0x10, 0, 1.0f, self, &f[3]);
                    return;
                }
                if (q == 0 || q->riftable == 0) {
                    continue;
                }
                if (0.0f < q->health && q->swallowed == 0) {
                    if (q->health <= ((weapon_table_l01_us + item_weapon_rows_us[0x5F])->damage * state->scale) * 2.0f) {
                        {
                            u8 **list0 = moby_linked_moby_ref(ball_touched_mobys_us[k2]);
                            if (list0 != 0) {
                                u8 **list = list0;
                                for (ie = 0; ie < 4; ie++, list++) {
                                    if (*list != 0) {
                                        struct DamageRecord *r = moby_damage_record_us(*list);
                                        if (r != 0) {
                                            r->swallowed = 1;
                                        }
                                    }
                                }
                            }
                        }
                        rift_target_take((OpenRiftMoby *)self, (OpenRiftMoby *)ball_touched_mobys_us[k2]);
                        if (state->target != ball_touched_mobys_us[k2]) {
                            return;
                        }
                        f[2] = state->velocity;
                        vec_scale_us(&f[2], &f[2], 3.0f);
                        f[2].w = 5627.9248046875f;
                        damage_info_fill(&f[3], self, 0x10000, 0.0f, &f[2]);
                        ((HitInfo *)&f[3])->unk_19 = 1;
                        ((HitInfo *)&f[3])->oclass = (u16)self->oclass;
                        ((HitInfo *)&f[3])->unk_18 = 0;
                        ball_damage_us(ball_touched_mobys_us[k2] + 0x10, 0, 1.0f, self, &f[3]);
                        return;
                    }
                }
            }
            return;
        }
        {
        struct DamageRecord *qt = moby_damage_record_us(target);
        if (qt == 0) {
            state->target = 0;
            return;
        }
        if (qt->swallowed != 0) {
            state->target = 0;
            return;
        }
        }
        ((struct Moby *)state->target)->mode_flags |= 2;
        func_L01_00445208_00373990(state->target + 0x10, (&self->position), state->rate,
                          state->unk_90 * state->scale * 1.5f * 0.000277777785f,
                          state->unk_90 * state->scale * 1.5f * 0.000277777785f,
                          state->unk_90 * state->scale * 1.5f * NTSC_FRAME_TIME);
        {
        u8 **tbl0 = moby_linked_moby_ref(state->target);
        if (tbl0 != 0) {
            u8 **tbl = tbl0;
            for (if_ = 0; if_ < 4; if_++, tbl++) {
                if (*tbl != 0) {
                    func_L01_00445208_00373990(*tbl + 0x10, (&self->position), state->rate2,
                                      state->unk_90 * state->scale * 1.5f * 0.000277777785f,
                                      state->unk_90 * state->scale * 1.5f * 0.000277777785f,
                                      state->unk_90 * state->scale * 1.5f * NTSC_FRAME_TIME);
                    ((struct RiftTbl *)*tbl)->angle3 = angle_add_us(((struct RiftTbl *)*tbl)->angle3, 0.30000001192092896f);
                    ((struct RiftTbl *)*tbl)->angle = angle_add_us(((struct RiftTbl *)*tbl)->angle, 0.10000000149011612f);
                    ((struct RiftTbl *)*tbl)->angle2 = angle_add_us(((struct RiftTbl *)*tbl)->angle2, -0.20000000298023224f);
                    ((struct RiftTbl *)*tbl)->unk_2C = ((struct RiftTbl *)*tbl)->unk_2C * 0.959999979f;
                    mat3_from_euler_vu0_us(*tbl + 0xC0, *tbl + 0xF0);
                }
            }
        }
        }
        if (state->counter < 30) {
            ((struct Moby *)state->target)->scale = ((struct Moby *)state->target)->scale * 0.9900000095367432f;
            state->counter++;
        }
        ((struct Moby *)state->target)->rotation.z = angle_add_us(((struct Moby *)state->target)->rotation.z, 0.30000001192092896f);
        ((struct Moby *)state->target)->rotation.x = angle_add_us(((struct Moby *)state->target)->rotation.x, 0.10000000149011612f);
        ((struct Moby *)state->target)->rotation.y = angle_add_us(((struct Moby *)state->target)->rotation.y, -0.20000000298023224f);
        mat3_from_euler_vu0_us(state->target + 0xC0, state->target + 0xF0);
        moby_update_bounds_us(state->target);
        if (vec_distance_us(state->target + 0x10, (&self->position)) < 0.10000000149011612f) {
        } else {
            return;
        }
        ((struct Moby *)state->target)->mode_flags &= 0xFFFD;
        q = moby_damage_record_us(state->target);
        if (q != 0) {
            if (challenge_current_index_us < 0x29) {
                if (challenge_current_index_us != 9) {
                    n = challenge_kill_bolts();
                    pd = item_xp_us;
                    pd->unk_17C += n;
                }
            } else {
                if (challenge_current_index_us != 9) {
                    struct ItemXpRecord *pd2;
                    pd2 = item_xp_us;
                    pd2->unk_17C += ((struct Moby *)state->target)->xp;
                }
            }
            moby_play_sound_us(2, 0, self);
            q->unk_2E = 1;
        }
        if (moby_is_class_500_to_540_us(state->target)) {
            p = state->target;
            qzero(&p->rotation);
            p->hit = 0xFF;
            p->scale = ((RiftRecord2Unk24 *)p->pclass)->unk_24;
            ((RiftRecord2Unk68 *)p->pvar)->unk_12C = 0;
            crate_deactivate(p);
        }
        state->target = 0;
        for (ig = 0; ig < 3; ig++) {
            struct Particle *p;
            p = particle_spawn_sprite_us((&self->position), &zero_vector_us_l01, 20, 0x204080, 5, 0, 0x7F,
                                  state->scale * 3.5f * 210000.0f,
                                  state->scale * 0.20000000298023224f * 210000.0f, 0.0f, 6);
            if (p != 0) {
                p->texture = *particle_type_textures_us[0x59];
            }
        }
        return;
    case 3: {
        u8 *tg3 = state->target;
        if (tg3 != 0) {
            if (2500.0f < vec_distance_squared((f32 *)(tg3 + 0x10), &self->position.x)) {
                ((struct Moby *)state->target)->mode_flags &= 0xFFFD;
                {
                struct DamageRecord *t3 = moby_damage_record_us(state->target);
                if (t3 != 0) {
                    t3->swallowed = 1;
                }
                }
            } else {
                self->state = 2;
                state->timer = 0;
            }
        }
        if (++state->timer < 21) {
            draw_callback_add(rift_close_draw_us, self);
            return;
        }
        }
        break;
    case 4: {
        /* z is set only when a target is held; the sound call below is reached only when none is
         * (that branch resets the timer, so the < 21 test returns), so z is read unset there. Retail
         * schedules the call's second argument as a register that dies, which a literal 0 does not
         * give. Precedent for passing an unset local to a call: rac2's matched func_003116E8
         * (rac2 src/game/0030F7B0.c) passes the unset `member` on its group == 255 path. */
        s32 z;
        if (state->target != 0) {
            self->state = 2;
            state->timer = z = 0;
        }
        if (++state->timer < 21) {
            goto callback;
        }
        moby_play_sound_us(1, z, self);
        }
        break;
    default:
        return;
    }

    if (state->entry != -1) {
        entry = sound_slots_base_us + state->entry * 0x80;
        if (entry->owner == self && entry->state != 0) {
            sound_stop_us(state->entry);
        }
    }
    state->entry = -1;
    rift_slot_remove(self);
destroy:
    projectile_curve_release(state->effect);
    moby_remove_us(self);
    return;

callback:
    draw_callback_add(rift_close_draw_us, self);
}
/* localdecomp:end func_L01_00373990 */
