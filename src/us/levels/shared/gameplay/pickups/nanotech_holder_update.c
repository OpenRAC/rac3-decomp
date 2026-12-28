#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00301F58 */

extern f32 nanotech_orbit_radius_us;
extern f32 nanotech_radius_pulse_us;
extern f32 nanotech_bob_height_us;
extern f32 nanotech_bob_speed_us;
extern f32 nanotech_target_height_us;
extern f32 nanotech_arc_size_us;
extern f32 nanotech_glow_size_us[1];
extern f32 nanotech_orb_size_us;
extern s32 nanotech_glow_frames_us;
extern s32 nanotech_collect_frames_us;
extern s32 nanotech_hold_frames_us;
extern s32 nanotech_flight_frames_min_us;
extern s32 nanotech_flight_frames_max_us;
extern s32 nanotech_alt_color_us;
extern s32 nanotech_color_us;
extern u8 nanotech_orb_spin_us;
extern f32 nanotech_pulse_speeds_us[2];
extern struct Moby *nanotech_holder_leader_us;
extern s32 carry_platform_us;
extern s32 D_L01_001DFBC0_00301F58;
extern s32 level_current_us;
__asm__(".extern D_L01_001DC4C8, 4");
__asm__(".extern D_L01_001DC510, 4");
__asm__(".extern D_L01_001DC4C4, 4");
__asm__(".extern D_L01_001DC4C0, 4");
__asm__(".extern D_L01_001DC508, 4");
__asm__(".extern D_L01_001DC504, 4");
__asm__(".extern D_L01_001DC4A8, 4");
__asm__(".extern D_L01_001DC4AC, 4");
__asm__(".extern D_L01_001DC50C, 4");
__asm__(".extern D_L01_001DC4F0, 4");
__asm__(".extern D_L01_001DC4F4, 4");
__asm__(".extern D_L01_001DC4F8, 4");
__asm__(".extern D_L01_001DC4FC, 4");
__asm__(".extern D_L01_001DC4B4, 4");
__asm__(".extern D_L01_001DC4B0, 4");
__asm__(".extern D_L01_001DC4A4, 1");
__asm__(".extern D_L01_001DC518, 8");
__asm__(".extern D_L01_001DFCB4, 16");
__asm__(".extern D_L01_001DB02C, 16");
__asm__(".extern D_L01_001DFBC0_00301F58, 16");
__asm__(".extern D_001D545C, 4");
__asm__(".extern D_001D5469, 16");


typedef struct {
    f32 bob_height;
    f32 angle;
    s16 unk_08;
    u8 unk_0A;
    u8 holders_collecting;
    s32 platform;
    vu0_v4 position;
    f32 axis[3];
    f32 orbit_angle;
    NanotechOrbParticle *ptr[8];
    s32 unk_50;
    s16 frames_left;
    u8 collected;
    u8 variant;
    u16 glow_timers[4];
    f32 glow_spins[4];
    u8 unk_70[0x10];
    s32 amount_1;
    s32 amount_2;
    s32 amount_3;
    s32 custom_amounts;
} NanotechHolderVars;

extern struct Hero hero_us;
extern u8 hero_gravity_down_us[];
extern u8 mirror_mode_enabled_us[8];
extern f32 nanotech_level_health_scales_us[];
extern s32 nanotech_amount_pick(s32);
extern void draw_callback2_add(void *, void *);
extern void func_L01_00477C20(s32);
extern void nanotech_holder_draw(u8 *);
extern u8 player_bolts_us[];
extern u8 hero_has_nanopak_us[];
extern u8 story_flags_us[];
extern u8 camera_transform_us[];
extern vu0_v4 D_L01_0026ED10_00301F58[];
extern vu0_v4 D_L01_0026ED90_00301F58[];

extern void vec_set_length_us(void *, void *, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void offset_down_gravity_us(void *, void *, void *, f32);
extern s32 crate_is_deactivated(void *);
extern void nanotech_holder_fall_us(struct Moby *);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 nanotech_hero_line_clear(struct Moby *);
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void update_nanotech_ball_slot_offsets(void);
extern void nanotech_orb_position(struct Moby *, void *, s32);
extern struct Particle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void moby_carry_delta(struct Moby *, u8 *, u8 *, void *);
extern s32 timer_tick_short_us(void *);
extern void particle_free_us(void *);
extern s32 nanotech_collect_glows_us(struct Moby *);
extern void nanotech_sparkle_spawn_us(struct Moby *);
extern void class_sound_play(s32, s32, void *, s32);
extern void hud_health_show_us(s32);
extern void moby_remove_us(struct Moby *);
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);

/* Update of a nanotech holder: it rides its crate, falls once the crate is gone, and when the
   hero is near and can use health sends its eight orbs flying to the hero, then adds the health
   (or fills the Nano-pak). The first holder to appear also animates the orb offsets that all
   holders share. */
void nanotech_holder_update_us(struct Moby *self) {
    NanotechHolderVars *rec;
    struct { vu0_v4 a, b, c, d, e, f, g;  } L;
    struct HeroShadowHERO0063F0C8 *w;
    u8 *w3a;
    struct Hero *hero5;
    struct LaserRecord *o0;
    NanotechOrbFlight *sq;
    NanotechOrbFlight *sqn;
    NanotechOrbParticle **ppe;
    NanotechOrbParticle **ppc;
    NanotechOrbParticle **ppm;
    struct Particle *q;
    NanotechOrbParticle *p;
    s32 i0;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 i6;
    s32 i7;
    s32 i8;
    s32 i9;
    s32 kind;
    f32 *sp;
    s32 ca;
    s32 cb;
    struct Hero *hero3b;
    s16 *hp;
    s32 lim2;
    s32 lim3;
    s32 lim4;
    struct PlayerBolt *tbl2;
    struct PlayerBolt *tbl3;
    struct PlayerBolt *tbl4;
    struct PlayerBolt *tbl6;
    struct Hero *hero2;
    struct ClassL01_00301f58Hero *hero4;
    s32 v2;
    s32 v3;
    s32 v4;
    f32 a;
    f32 b;
    f32 f;

    rec = self->pvar;
    switch (self->state) {
    case 0:
        self->mode_flags |= 0x41;
        self->state = 1;
        self->collision = 0;
        self->class_byte = 0;
        o0 = (struct LaserRecord *)self->parent;
        self->position = o0->position;
        self->rotation = o0->rotation;
        vec_set_length_us(&rec->position, &self->matrix[2], 0.5f);
        vec_add_ab(&rec->position, &rec->position, &self->position);
        rec->bob_height = 0.0f;
        rec->unk_08 = 0;
        rec->angle = rand_range_us(rec->bob_height, 3.14159274f);
        rec->collected = 0;
        rec->platform = 0;
        for (i0 = 0; i0 < 4; i0++) {
            rec->glow_spins[i0] = rand_below_us(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            rec->glow_timers[i0] = nanotech_glow_frames_us;
        }
        for (i0 = 7; i0 >= 0; i0--) {
            rec->ptr[i0] = 0;
        }
        if (nanotech_holder_leader_us == 0) {
            vu0_v4 *basis;
            vu0_v4 *perpendicular;
            void *right = self->matrix;
            void *up = &self->matrix[1];
            void *forward = &self->matrix[2];

            mat3_from_euler_vu0_us(right, &self->rotation);
            nanotech_holder_leader_us = self;
            self->update_dist = 0xFF;
            rec->holders_collecting = 0;

            basis = D_L01_0026ED10_00301F58;
            vec_set_length_us(&basis[0], right, nanotech_orbit_radius_us);
            perpendicular = D_L01_0026ED90_00301F58;
            *(vu0_q *)&perpendicular[0] = *(vu0_q *)forward;
            vec_set_length_us(&basis[1], up, nanotech_orbit_radius_us);
            *(vu0_q *)&perpendicular[1] = *(vu0_q *)right;
            vec_set_length_us(&basis[2], forward, nanotech_orbit_radius_us);
            *(vu0_q *)&perpendicular[2] = *(vu0_q *)up;

            vec_add_ba(&basis[3], right, forward);
            vec_set_length_us(&basis[3], &basis[3], nanotech_orbit_radius_us);
            vec3_cross_us(&perpendicular[3], &basis[3], up);
            vec_add_ba(&basis[4], right, up);
            vec_set_length_us(&basis[4], &basis[4], nanotech_orbit_radius_us);
            vec3_cross_us(&perpendicular[4], &basis[4], forward);
            vec_sub_ab(&basis[5], up, forward);
            vec_set_length_us(&basis[5], &basis[5], nanotech_orbit_radius_us);
            vec3_cross_us(&perpendicular[5], &basis[5], right);
            {
                vec_sub_ab(&basis[6], right, forward);
                vec_set_length_us(&basis[6], &basis[6], nanotech_orbit_radius_us);
                vec3_cross_us(&perpendicular[6], &basis[6], up);
                vec_sub_ab(&basis[7], right, up);
                vec_set_length_us(&basis[7], &basis[7], nanotech_orbit_radius_us);
                vec3_cross_us(&perpendicular[7], &basis[7], forward);
            }
        }
        a = rand_range_us(0.0f, 6.28318548f);
        b = rand_range_us(-1.57079637f, 1.57079637f);
        dir_from_angles_us(rec->axis, 1.0f, a, b);
        rec->orbit_angle = rand_range_signed_us(0.785398006f, 1.57079637f);
        /* fall through */
    case 1:
        w = (struct HeroShadowHERO0063F0C8 *)self->parent;
        if ((s8)(w)->unk_20 < 0 || crate_is_deactivated(w) != 0 || w == self) {
            self->state = 2;
            rec->unk_50 = 0;
        } else {
            self->position = w->position;
            rec->position = w->position;
            offset_down_gravity_us(&self->position, &rec->position, &rec->position, -0.5f);
        }
        /* fall through */
    case 2:
        if (self->state == 2) {
            rec->position = self->position;
            offset_down_gravity_us(&self->position, &rec->position, &rec->position, -0.5f);
            nanotech_holder_fall_us(self);
            for (i3 = 0; i3 < 8; i3++) {
                sq = (NanotechOrbFlight *)rec->ptr[i3];
                if (sq != 0) {
                    sq = (NanotechOrbFlight *)((u8 *)sq + 0x20);
                    f = fast_sin_us(sq->angle);
                    sq->y8 = nanotech_radius_pulse_us * f + nanotech_orbit_radius_us;
                    sq->angle = angle_add_us(sq->angle, nanotech_pulse_speeds_us[i3]);
                }
            }
        }
        hero2 = &hero_us;
        tbl2 = player_bolts_us;
        lim2 = tbl2->unk_08;
        if (hero2->body_kind == 1) lim2 = 4;
        if (self->state != 1 && nanotech_holder_leader_us != 0 && nanotech_holder_leader_us->pvar != 0 &&
            hero2->health != 0 &&
            (hero2->health + (*(u8 **)&nanotech_holder_leader_us->pvar)[0xB] < lim2 ||
             (hero2->health == tbl2->unk_08 && hero_has_nanopak_us[0] != 0 &&
              story_flags_us[0xD3] < story_flags_us[0xD4]) ||
             (mirror_mode_enabled_us[1] != 0 && (hero5 = &hero_us, hero5->invulnerable_frames == 0))) &&
            (rec->ptr[0] != 0 || rec->ptr[1] != 0 || rec->ptr[2] != 0 ||
             rec->ptr[3] != 0 || rec->ptr[4] != 0 || rec->ptr[5] != 0 ||
             rec->ptr[6] != 0 || rec->ptr[7] != 0) &&
            vec_distance_us(&self->position, &hero_us.pos) < 10.0f && nanotech_hero_line_clear(self) != 0) {
            self->state = 3;
            (*(u8 **)&nanotech_holder_leader_us->pvar)[0xB] += 1;
            w = (struct HeroShadowHERO0063F0C8 *)&hero_us.pos;
            if (mirror_mode_enabled_us[1] != 0) w->unk_15C = 600;
            rec->frames_left = nanotech_collect_frames_us;
            w = (struct HeroShadowHERO0063F0C8 *)(w->unk_260);
            vec_scale_us(&L.d, w, -nanotech_target_height_us);
            vec_add_ba(&L.d, &hero_us.pos, &L.d);
            vec_scale_us(&L.a, w, -nanotech_arc_size_us);
            vec_sub_ab(&L.c, &L.d, &self->position);
            offset_down_gravity_us(&self->position, &L.c, &L.c, 0.5f);
            vec3_cross_us(&L.e, &L.c, &L.a);
            vec3_cross_us(&L.a, &L.e, &L.c);
            vec_rotate_axis_us(&L.a, &L.a, &L.c, -1.57079637f);
            vec_set_length_us(&L.a, &L.a, nanotech_arc_size_us);
            vec_scale_us(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < 8; i4++) {
                p = rec->ptr[i4];
                if (p != 0) {
                    f32 *d3, *d4, *s3;
                    sq = &p->s;
                    vec_rotate_axis_us(&L.b, &L.a, &L.c, (f32)i4 * DEG_TO_RAD(25.7f));
                    vec_add_ab(&L.g, &L.f, &L.b);
                    ca = nanotech_flight_frames_min_us;
                    cb = nanotech_flight_frames_max_us;
                    d3 = &sq->unk_04;
                    d4 = &sq->orb_position_x;
                    d3[0] = L.g.x;
                    d3[1] = L.g.y;
                    d3[2] = L.g.z;
                    s3 = &rec->ptr[i4]->unk_10;
                    d4[0] = s3[0];
                    d4[1] = s3[1];
                    d4[2] = s3[2];
                    v2 = rand_int_us(ca, cb);
                    sq->life = v2;
                    sq->life2 = v2;
                }
            }
        }
        rec->bob_height = nanotech_bob_height_us * fast_sin_us(rec->angle);
        rec->angle = angle_add_us(rec->angle, nanotech_bob_speed_us);
        if ((u8 *)nanotech_holder_leader_us == self) update_nanotech_ball_slot_offsets();
        L.a = self->position;
        offset_down_gravity_us(&self->position, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (sphere_frustum_classify_us(&L.a, 64.0f) >= 0) {
            draw_callback2_add(nanotech_holder_draw, self);
            kind = 40;
            if (10.0f < vec_distance_xy_us(&self->position, camera_transform_us)) kind = 5;
            for (i5 = 0; i5 < 8; i5++) {
                nanotech_orb_position(self, &L.b, i5);
                q = particle_spawn_follow_sparkle(&L.b, kind, 2, 0);
                if (q != 0) {
                    NanotechOrbParticle *pt = (NanotechOrbParticle *)q;
                    NanotechOrbFlight *pq = &pt->s;
                    L.c = self->position;
                    qzero(&L.d);
                    if (self->state == 1) {
                        moby_carry_delta(self, (u8 *)self->parent, &self->position, &L.d);
                    } else if (rec->platform != 0) {
                        moby_carry_delta(self, (u8 *)rec->platform, &self->position, &L.d);
                        vec_sub_ab(&L.c, &L.c, &L.d);
                    }
                    vec_add_ab(&L.b, &L.b, &L.d);
                    pq->orb_position_x = pt->unk_10 - L.c.x;
                    pq->y14 = pt->y14 - L.c.y;
                    pq->unk_18 = pt->unk_18 - L.c.z;
                    if (self->state == 2) {
                        *(u8 **)&pq->unk_04 = self;
                    } else {
                        *(u8 **)&pq->unk_04 = (u8 *)self->parent;
                    }
                    if (rec->variant) {
                        pt->unk_04 = nanotech_alt_color_us;
                    } else {
                        pt->unk_04 = nanotech_color_us;
                    }
                    pt->unk_0C = nanotech_glow_size_us[0];
                }
                if (rec->ptr[i5] == 0) {
                    rec->ptr[i5] = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.b, 0, 1, 0);
                    if (rec->ptr[i5] != 0) {
                        sqn = &rec->ptr[i5]->s;
                        sqn->angle = 0.0f;
                        sqn->y8 = nanotech_orbit_radius_us;
                        rec->ptr[i5]->unk_0C = nanotech_orb_size_us;
                        if (rec->variant) {
                            rec->ptr[i5]->unk_04 = nanotech_alt_color_us;
                        } else {
                            rec->ptr[i5]->unk_04 = nanotech_color_us;
                        }
                    }
                } else {
                    *(vu0_q *)&rec->ptr[i5]->unk_10 = *(vu0_q *)&L.b;
                    rec->ptr[i5]->unk_08 += nanotech_orb_spin_us;
                }
            }
        } else if (carry_platform_us != 0 || rec->platform != 0) {
            ppe = rec->ptr;
            for (i6 = 7; i6 >= 0; i6--, ppe++) {
                if (*ppe != 0) *(vu0_q *)&(*ppe)->unk_10 = *(vu0_q *)&self->position;
            }
        }
        break;
    case 3:
        if ((u8 *)nanotech_holder_leader_us == self) update_nanotech_ball_slot_offsets();
        if (rec->collected != 0) {
            w3a = &hero_us.down;
            vec_scale_us(&self->position, w3a, -nanotech_target_height_us);
            vec_add_ab(&self->position, w3a - 0x260, &self->position);
            self->rotation.w = DEG_TO_RAD(30.0f);
            if (nanotech_collect_glows_us(self) != 0) {
                if (rand_below_us(5) == 0) nanotech_sparkle_spawn_us(self);
            }
        }
        hero3b = &hero_us;
        tbl3 = player_bolts_us;
        lim3 = tbl3->unk_08;
        if (hero3b->body_kind == 1) lim3 = 4;
        if (hero3b->health == lim3 && hero3b->invulnerable_frames != 0 && mirror_mode_enabled_us[1] != 0) {
            v3 = nanotech_hold_frames_us;
            if (rec->frames_left < v3) {
                rec->frames_left = v3;
                for (i7 = 0; i7 < 4; i7++) rec->glow_timers[i7]++;
            }
        }
        if (timer_tick_short_us(&rec->frames_left) != 0) {
            ppc = rec->ptr;
            for (i8 = 7; i8 >= 0; i8--, ppc++) {
                if (*ppc != 0) {
                    particle_free_us(*ppc);
                    *ppc = 0;
                }
            }
            if ((u8 *)nanotech_holder_leader_us == self) {
                self->state = 4;
            } else {
                moby_remove_us(self);
            }
        } else {
            u8 *w3b = hero_gravity_down_us;
            vec_scale_us(&L.c, w3b, -nanotech_target_height_us);
            vec_add_ba(&L.c, w3b - 0x260, &L.c);
            hero4 = w3b - 0x2E0;
            ppm = rec->ptr;
            for (i9 = 7; i9 >= 0; i9--, ppm++) {
                p = *ppm;
                if (p != 0) {
                    sq = &p->s;
                    if (timer_tick_short_us(&sq->life2) != 0) {
                        if (rec->collected == 0) {
                            f32 sc;
                            f32 amt;
                            tbl4 = player_bolts_us;
                            lim4 = tbl4->unk_08;
                            if (hero4->body_kind == 1) lim4 = 4;
                            v4 = hero4->health;
                            if (v4 != 0) {
                                s32 n;
                                s32 r;
                                s32 k;
                                if (tbl4->unk_32 != 0) sc = nanotech_level_health_scales_us[level_current_us];
                                else sc = 2.0f;
                                k = nanotech_amount_pick(hero4->area & 0xF);
                                r = 0;
                                if (k == 3) r = rec->amount_3;
                                else if (k == 2) r = rec->amount_2;
                                else if (k == 1) r = rec->amount_1;
                                if (r <= 0) r = rec->variant ? 4 : 1;
                                if (player_bolts_us[0x32] == 0 || rec->custom_amounts == 0) sc = 1.0f;
                                amt = (f32)r;
                                if (hero_has_nanopak_us[0] != 0) {
                                    tbl6 = player_bolts_us;
                                    if (hero4->health == tbl6->unk_08) {
                                        struct VarsRecord *ir = story_flags_us;
                                        if (ir->unk_D3 < ir->unk_D4) {
                                            func_L01_00477C20(0);
                                            ir->unk_D3 += (s32)(amt * sc);
                                            if (ir->unk_D4 < ir->unk_D3) ir->unk_D3 = ir->unk_D4;
                                        }
                                    }
                                }
                                n = hero4->health + (s32)(amt * sc);
                                if (lim4 < n) n = lim4;
                                hero4->health = n;
                                if (v4 != n) hud_health_show_us(360);
                            }
                            {
                                struct VarsRecord *ir = nanotech_holder_leader_us->pvar;
                                s32 d5 = ir->in_flight - 1;
                                ir->in_flight = d5;
                                if ((s32)(d5 << 24) < 0) ir->in_flight = 0;
                            }
                            if (rec->variant) {
                                class_sound_play(1, 0x20, self, 0x200);
                            } else {
                                class_sound_play(1, 0x20, self, 0x1F5);
                            }
                            rec->collected = 1;
                        }
                        particle_free_us(p);
                        *ppm = 0;
                    } else {
                        struct Particle *n2;
                        *(vu0_q *)&L.e = *(vu0_q *)&p->unk_10;
                        f = 1.0f - (f32)sq->life2 / (f32)sq->life;
                        sp = &p->s.orb_position_x;
                        L.b.x = sp[0];
                        L.b.y = sp[1];
                        L.b.z = sp[2];
                        L.b.w = 0.0f;
                        L.a.x = L.b.x - sq->unk_04;
                        L.a.y = L.b.y - sq->y8;
                        L.a.z = L.b.z - sq->angle;
                        L.d.x = L.c.x - sq->unk_04;
                        L.d.y = L.c.y - sq->y8;
                        L.d.z = L.c.z - sq->angle;
                        p->unk_10 = scalar_cubic(L.a.x, L.b.x, L.c.x, L.d.x, f);
                        p->y14 = scalar_cubic(L.a.y, L.b.y, L.c.y, L.d.y, f);
                        p->unk_18 = scalar_cubic(L.a.z, L.b.z, L.c.z, L.d.z, f);
                        L.f.x = rand_range_signed_us(0.0f, 0.00999999978f) + p->unk_10;
                        L.f.y = rand_range_signed_us(0.0f, 0.00999999978f) + p->y14;
                        L.f.z = rand_range_signed_us(0.0f, 0.00999999978f) + p->unk_18;
                        n2 = particle_spawn_follow_sparkle(&L.f, 20, 0, 0);
                        if (n2 != 0) {
                            n2->color = rec->variant ? nanotech_alt_color_us : nanotech_color_us;
                            n2->size = nanotech_glow_size_us[0];
                        }
                        vec_add_ba(&L.e, &p->unk_10, &L.e);
                        vec_scale_us(&L.e, &L.e, 0.5f);
                        L.f.x = rand_range_signed_us(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = rand_range_signed_us(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = rand_range_signed_us(0.0f, 0.00999999978f) + L.e.z;
                        n2 = particle_spawn_follow_sparkle(&L.f, 20, 0, 0);
                        if (n2 != 0) {
                            n2->color = rec->variant ? nanotech_alt_color_us : nanotech_color_us;
                            n2->size = nanotech_glow_size_us[0];
                        }
                    }
                }
            }
        }
        break;
    case 4:
        if ((u8 *)nanotech_holder_leader_us == self) update_nanotech_ball_slot_offsets();
        break;
    case 5:
        if ((D_L01_001DFBC0_00301F58 & 1) != 0 && level_chunk_is_current_at(&self->position) != 0) moby_set_state(self, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_00301F58 */
