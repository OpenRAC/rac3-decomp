#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00302118 */

extern f32 nanotech_orbit_radius;
extern f32 nanotech_radius_pulse;
extern f32 nanotech_bob_height;
extern f32 nanotech_bob_speed;
extern f32 nanotech_target_height;
extern f32 nanotech_arc_size;
extern f32 nanotech_glow_size[1];
extern f32 nanotech_orb_size;
extern s32 nanotech_glow_frames;
extern s32 nanotech_collect_frames;
extern s32 nanotech_hold_frames;
extern s32 nanotech_flight_frames_min;
extern s32 nanotech_flight_frames_max;
extern s32 nanotech_alt_color;
extern s32 nanotech_color;
extern u8 nanotech_orb_spin;
extern f32 nanotech_pulse_speeds[2];
extern struct Moby *nanotech_holder_leader;
extern s32 carry_platform;
extern s32 frame_counter;
extern s32 level_current;
__asm__(".extern D_L01_001DC488, 4");
__asm__(".extern D_L01_001DC4D0, 4");
__asm__(".extern D_L01_001DC484, 4");
__asm__(".extern D_L01_001DC480, 4");
__asm__(".extern D_L01_001DC4C8, 4");
__asm__(".extern D_L01_001DC4C4, 4");
__asm__(".extern D_L01_001DC468, 4");
__asm__(".extern D_L01_001DC46C, 4");
__asm__(".extern D_L01_001DC4CC, 4");
__asm__(".extern D_L01_001DC4B0, 4");
__asm__(".extern D_L01_001DC4B4, 4");
__asm__(".extern D_L01_001DC4B8, 4");
__asm__(".extern D_L01_001DC4BC, 4");
__asm__(".extern D_L01_001DC474, 4");
__asm__(".extern D_L01_001DC470, 4");
__asm__(".extern D_L01_001DC464, 1");
__asm__(".extern D_L01_001DC4D8, 8");
__asm__(".extern D_L01_001DFC34, 16");
__asm__(".extern D_L01_001DAFEC, 16");
__asm__(".extern D_L01_001DFB40, 16");
__asm__(".extern D_001D545C, 4");
__asm__(".extern D_001D5469, 16");


typedef struct {
    f32 bob_height;
    f32 bob_angle;
    s16 unk_08;
    u8 unk_0A;
    u8 holders_collecting;
    s32 platform;
    vu0_v4 anchor;
    f32 axis[3];
    f32 orbit_angle;
    NanotechOrbParticle *orbs[8];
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

extern struct Hero hero;
extern u8 hero_gravity_down[];
extern u8 mirror_mode_enabled[8];
extern f32 nanotech_level_health_scales[];
extern s32 nanotech_amount_pick(s32);
extern void draw_callback2_add(void *, void *);
extern void func_L01_0047B470_00302118(s32);
extern void nanotech_holder_draw(u8 *);
extern u8 player_bolts[];
extern u8 hero_has_nanopak[];
extern u8 story_flags[];
extern u8 camera_transform[];
extern vu0_v4 nanotech_orbit_offsets[];
extern vu0_v4 nanotech_orbit_axes[];

extern void vec_set_length(void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void offset_down_gravity(void *, void *, void *, f32);
extern s32 crate_is_deactivated(void *);
extern void nanotech_holder_fall(struct Moby *);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 nanotech_hero_line_clear(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern void update_nanotech_ball_slot_offsets(void);
extern void nanotech_orb_position(struct Moby *, void *, s32);
extern struct Particle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void moby_carry_delta(struct Moby *, u8 *, u8 *, void *);
extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern s32 nanotech_collect_glows(struct Moby *);
extern void nanotech_sparkle_spawn(struct Moby *);
extern void class_sound_play(s32, s32, void *, s32);
extern void hud_health_show(s32);
extern void moby_remove(struct Moby *);
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);

/* Update of a nanotech holder: it rides its crate, falls once the crate is gone, and when the
   hero is near and can use health sends its eight orbs flying to the hero, then adds the health
   (or fills the Nano-pak). The first holder to appear also animates the orb offsets that all
   holders share. */
void nanotech_holder_update(struct Moby *self) {
    NanotechHolderVars *pvars;
    struct { vu0_v4 a, b, c, d, e, f, g;  } L;
    struct HeroShadowHERO0063F0C8 *crate;
    u8 *hero_up;
    struct Hero *hero5;
    struct LaserRecord *start_crate;
    NanotechOrbFlight *motion;
    NanotechOrbFlight *new_motion;
    NanotechOrbParticle **orb_slot;
    NanotechOrbParticle **free_slot;
    NanotechOrbParticle **flight_slot;
    struct Particle *sparkle;
    NanotechOrbParticle *orb;
    s32 i0;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 i6;
    s32 i7;
    s32 i8;
    s32 i9;
    s32 sparkle_kind;
    f32 *orb_position;
    s32 life_min;
    s32 life_max;
    struct Hero *ratchet;
    s16 *frames_left;
    s32 max_health;
    s32 full_health;
    s32 health_cap;
    struct PlayerBolt *tbl2;
    struct PlayerBolt *tbl3;
    struct PlayerBolt *tbl4;
    struct PlayerBolt *tbl6;
    struct Hero *hero2;
    struct ClassL01_00301f58Hero *hero4;
    s32 life;
    s32 min_frames;
    s32 health;
    f32 yaw;
    f32 pitch;
    f32 f;

    pvars = self->pvar;
    switch (self->state) {
    /* State 0: set up, including the shared orb offsets if this is the first holder. */
    case 0:
        self->mode_flags |= 0x41;
        self->state = 1;
        self->collision = 0;
        self->class_byte = 0;
        start_crate = (struct LaserRecord *)self->parent;
        self->position = start_crate->position;
        self->rotation = start_crate->rotation;
        vec_set_length(&pvars->anchor, &self->matrix[2], 0.5f);
        vec_add_ab(&pvars->anchor, &pvars->anchor, &self->position);
        pvars->bob_height = 0.0f;
        pvars->unk_08 = 0;
        pvars->bob_angle = rand_range(pvars->bob_height, 3.14159274f);
        pvars->collected = 0;
        pvars->platform = 0;
        for (i0 = 0; i0 < 4; i0++) {
            pvars->glow_spins[i0] = rand_below(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            pvars->glow_timers[i0] = (nanotech_glow_frames * 5 + 2) / 6;
        }
        for (i0 = 7; i0 >= 0; i0--) {
            pvars->orbs[i0] = 0;
        }
        if (nanotech_holder_leader == 0) {
            vu0_v4 *basis;
            vu0_v4 *perpendicular;
            void *right = self->matrix;
            void *up = &self->matrix[1];
            void *forward = &self->matrix[2];

            mat3_from_euler_vu0(right, &self->rotation);
            nanotech_holder_leader = self;
            self->update_dist = 0xFF;
            pvars->holders_collecting = 0;

            basis = nanotech_orbit_offsets;
            vec_set_length(&basis[0], right, nanotech_orbit_radius);
            perpendicular = nanotech_orbit_axes;
            *(vu0_q *)&perpendicular[0] = *(vu0_q *)forward;
            vec_set_length(&basis[1], up, nanotech_orbit_radius);
            *(vu0_q *)&perpendicular[1] = *(vu0_q *)right;
            vec_set_length(&basis[2], forward, nanotech_orbit_radius);
            *(vu0_q *)&perpendicular[2] = *(vu0_q *)up;

            vec_add_ba(&basis[3], right, forward);
            vec_set_length(&basis[3], &basis[3], nanotech_orbit_radius);
            vec3_cross(&perpendicular[3], &basis[3], up);
            vec_add_ba(&basis[4], right, up);
            vec_set_length(&basis[4], &basis[4], nanotech_orbit_radius);
            vec3_cross(&perpendicular[4], &basis[4], forward);
            vec_sub_ab(&basis[5], up, forward);
            vec_set_length(&basis[5], &basis[5], nanotech_orbit_radius);
            vec3_cross(&perpendicular[5], &basis[5], right);
            {
                vec_sub_ab(&basis[6], right, forward);
                vec_set_length(&basis[6], &basis[6], nanotech_orbit_radius);
                vec3_cross(&perpendicular[6], &basis[6], up);
                vec_sub_ab(&basis[7], right, up);
                vec_set_length(&basis[7], &basis[7], nanotech_orbit_radius);
                vec3_cross(&perpendicular[7], &basis[7], forward);
            }
        }
        yaw = rand_range(0.0f, 6.28318548f);
        pitch = rand_range(-1.57079637f, 1.57079637f);
        dir_from_angles(pvars->axis, 1.0f, yaw, pitch);
        pvars->orbit_angle = rand_range_signed(0.785398006f, 1.57079637f);
        /* fall through */
    /* State 1: follow the crate until it is destroyed. */
    case 1:
        crate = (struct HeroShadowHERO0063F0C8 *)self->parent;
        if ((s8)(crate)->unk_20 < 0 || crate_is_deactivated(crate) != 0 || crate == self) {
            self->state = 2;
            pvars->unk_50 = 0;
        } else {
            self->position = crate->position;
            pvars->anchor = crate->position;
            offset_down_gravity(&self->position, &pvars->anchor, &pvars->anchor, -0.5f);
        }
        /* fall through */
    /* States 0-2 share this: fall, start collection when the hero qualifies, and keep the orb
       sparkles going. */
    case 2:
        if (self->state == 2) {
            pvars->anchor = self->position;
            offset_down_gravity(&self->position, &pvars->anchor, &pvars->anchor, -0.5f);
            nanotech_holder_fall(self);
            for (i3 = 0; i3 < 8; i3++) {
                motion = (NanotechOrbFlight *)pvars->orbs[i3];
                if (motion != 0) {
                    motion = (NanotechOrbFlight *)((u8 *)motion + 0x20);
                    f = fast_sin(motion->angle);
                    motion->y8 = nanotech_radius_pulse * f + nanotech_orbit_radius;
                    motion->angle = angle_add(motion->angle, nanotech_pulse_speeds[i3]);
                }
            }
        }
        hero2 = &hero;
        tbl2 = player_bolts;
        max_health = tbl2->unk_08;
        if (hero2->body_kind == 1) max_health = 4;
        if (self->state != 1 && nanotech_holder_leader != 0 && nanotech_holder_leader->pvar != 0 &&
            hero2->health != 0 &&
            (hero2->health + (*(u8 **)&nanotech_holder_leader->pvar)[0xB] < max_health ||
             (hero2->health == tbl2->unk_08 && hero_has_nanopak[0] != 0 &&
              story_flags[0xD3] < story_flags[0xD4]) ||
             (mirror_mode_enabled[1] != 0 && (hero5 = &hero, hero5->invulnerable_frames == 0))) &&
            (pvars->orbs[0] != 0 || pvars->orbs[1] != 0 || pvars->orbs[2] != 0 ||
             pvars->orbs[3] != 0 || pvars->orbs[4] != 0 || pvars->orbs[5] != 0 ||
             pvars->orbs[6] != 0 || pvars->orbs[7] != 0) &&
            vec_distance(&self->position, &hero.pos) < 10.0f && nanotech_hero_line_clear(self) != 0) {
            self->state = 3;
            (*(u8 **)&nanotech_holder_leader->pvar)[0xB] += 1;
            crate = (struct HeroShadowHERO0063F0C8 *)&hero.pos;
            if (mirror_mode_enabled[1] != 0) crate->unk_15C = 500;
            pvars->frames_left = (nanotech_collect_frames * 5 + 2) / 6;
            crate = (struct HeroShadowHERO0063F0C8 *)(crate->unk_260);
            vec_scale(&L.d, crate, -nanotech_target_height);
            vec_add_ba(&L.d, &hero.pos, &L.d);
            vec_scale(&L.a, crate, -nanotech_arc_size);
            vec_sub_ab(&L.c, &L.d, &self->position);
            offset_down_gravity(&self->position, &L.c, &L.c, 0.5f);
            vec3_cross(&L.e, &L.c, &L.a);
            vec3_cross(&L.a, &L.e, &L.c);
            vec_rotate_axis(&L.a, &L.a, &L.c, -1.57079637f);
            vec_set_length(&L.a, &L.a, nanotech_arc_size);
            vec_scale(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < 8; i4++) {
                orb = pvars->orbs[i4];
                if (orb != 0) {
                    f32 *d3, *d4, *s3;
                    motion = &orb->s;
                    vec_rotate_axis(&L.b, &L.a, &L.c, (f32)i4 * 0.448549628f);
                    vec_add_ab(&L.g, &L.f, &L.b);
                    life_min = nanotech_flight_frames_min;
                    life_max = nanotech_flight_frames_max;
                    d3 = &motion->unk_04;
                    d4 = &motion->orb_position_x;
                    d3[0] = L.g.x;
                    d3[1] = L.g.y;
                    d3[2] = L.g.z;
                    s3 = &pvars->orbs[i4]->unk_10;
                    d4[0] = s3[0];
                    d4[1] = s3[1];
                    d4[2] = s3[2];
                    life = (rand_int(life_min, life_max) * 5 + 2) / 6;
                    motion->life = life;
                    motion->life2 = life;
                }
            }
        }
        pvars->bob_height = nanotech_bob_height * fast_sin(pvars->bob_angle);
        pvars->bob_angle = angle_add(pvars->bob_angle, nanotech_bob_speed);
        if (nanotech_holder_leader == self) update_nanotech_ball_slot_offsets();
        L.a = self->position;
        offset_down_gravity(&self->position, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (sphere_frustum_classify(&L.a, 64.0f) >= 0) {
            draw_callback2_add(nanotech_holder_draw, self);
            sparkle_kind = 0x21;
            if (10.0f < vec_distance_xy(&self->position, camera_transform)) sparkle_kind = 4;
            for (i5 = 0; i5 < 8; i5++) {
                nanotech_orb_position(self, &L.b, i5);
                sparkle = particle_spawn_follow_sparkle(&L.b, sparkle_kind, 2, 0);
                if (sparkle != 0) {
                    NanotechOrbParticle *pt = sparkle;
                    NanotechOrbFlight *pq = &pt->s;
                    L.c = self->position;
                    qzero(&L.d);
                    if (self->state == 1) {
                        moby_carry_delta(self, (u8 *)self->parent, &self->position, &L.d);
                    } else if (pvars->platform != 0) {
                        moby_carry_delta(self, (u8 *)pvars->platform, &self->position, &L.d);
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
                    if (pvars->variant) {
                        pt->unk_04 = nanotech_alt_color;
                    } else {
                        pt->unk_04 = nanotech_color;
                    }
                    pt->unk_0C = nanotech_glow_size[0];
                }
                if (pvars->orbs[i5] == 0) {
                    pvars->orbs[i5] = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.b, 0, 1, 0);
                    if (pvars->orbs[i5] != 0) {
                        new_motion = &pvars->orbs[i5]->s;
                        new_motion->angle = 0.0f;
                        new_motion->y8 = nanotech_orbit_radius;
                        pvars->orbs[i5]->unk_0C = nanotech_orb_size;
                        if (pvars->variant) {
                            pvars->orbs[i5]->unk_04 = nanotech_alt_color;
                        } else {
                            pvars->orbs[i5]->unk_04 = nanotech_color;
                        }
                    }
                } else {
                    *(vu0_q *)&pvars->orbs[i5]->unk_10 = *(vu0_q *)&L.b;
                    pvars->orbs[i5]->unk_08 += nanotech_orb_spin;
                }
            }
        } else if (carry_platform != 0 || pvars->platform != 0) {
            orb_slot = pvars->orbs;
            for (i6 = 7; i6 >= 0; i6--, orb_slot++) {
                if (*orb_slot != 0) *(vu0_q *)&(*orb_slot)->unk_10 = *(vu0_q *)&self->position;
            }
        }
        break;
    /* State 3: the orbs fly to the hero along curves; the first one to arrive gives the health. */
    case 3:
        if (nanotech_holder_leader == self) update_nanotech_ball_slot_offsets();
        if (pvars->collected != 0) {
            hero_up = &hero.down;
            vec_scale(&self->position, hero_up, -nanotech_target_height);
            vec_add_ab(&self->position, hero_up - 0x260, &self->position);
            self->rotation.w = 0.52359879f;
            if (nanotech_collect_glows(self) != 0) {
                if (rand_below(5) == 0) nanotech_sparkle_spawn(self);
            }
        }
        ratchet = &hero;
        tbl3 = player_bolts;
        frames_left = &pvars->frames_left;
        full_health = tbl3->unk_08;
        if (ratchet->body_kind == 1) full_health = 4;
        if (ratchet->health == full_health && ratchet->invulnerable_frames != 0 && mirror_mode_enabled[1] != 0) {
            min_frames = (nanotech_hold_frames * 5 + 2) / 6;
            if (pvars->frames_left < min_frames) {
                pvars->frames_left = min_frames;
                for (i7 = 0; i7 < 4; i7++) pvars->glow_timers[i7]++;
            }
        }
        if (timer_tick_short(frames_left) != 0) {
            free_slot = pvars->orbs;
            for (i8 = 7; i8 >= 0; i8--, free_slot++) {
                if (*free_slot != 0) {
                    particle_free(*free_slot);
                    *free_slot = 0;
                }
            }
            if (nanotech_holder_leader == self) {
                self->state = 4;
            } else {
                moby_remove(self);
            }
        } else {
            u8 *w3b = hero_gravity_down;
            vec_scale(&L.c, w3b, -nanotech_target_height);
            vec_add_ba(&L.c, w3b - 0x260, &L.c);
            hero4 = w3b - 0x2E0;
            flight_slot = pvars->orbs;
            for (i9 = 7; i9 >= 0; i9--, flight_slot++) {
                orb = *flight_slot;
                if (orb != 0) {
                    motion = &orb->s;
                    if (timer_tick_short(&motion->life2) != 0) {
                        if (pvars->collected == 0) {
                            f32 sc;
                            f32 amt;
                            tbl4 = player_bolts;
                            health_cap = tbl4->unk_08;
                            if (hero4->body_kind == 1) health_cap = 4;
                            health = hero4->health;
                            if (health != 0) {
                                s32 n;
                                s32 r;
                                s32 k;
                                if (tbl4->unk_32 != 0) sc = nanotech_level_health_scales[level_current];
                                else sc = 2.0f;
                                k = nanotech_amount_pick(hero4->area & 0xF);
                                r = 0;
                                if (k == 3) r = pvars->amount_3;
                                else if (k == 2) r = pvars->amount_2;
                                else if (k == 1) r = pvars->amount_1;
                                if (r <= 0) r = pvars->variant ? 4 : 1;
                                if (player_bolts[0x32] == 0 || pvars->custom_amounts == 0) sc = 1.0f;
                                amt = (f32)r;
                                if (hero_has_nanopak[0] != 0) {
                                    tbl6 = player_bolts;
                                    if (hero4->health == tbl6->unk_08) {
                                        struct VarsRecord *ir = story_flags;
                                        if (ir->unk_D3 < ir->unk_D4) {
                                            func_L01_0047B470_00302118(0);
                                            ir->unk_D3 += (s32)(amt * sc);
                                            if (ir->unk_D4 < ir->unk_D3) ir->unk_D3 = ir->unk_D4;
                                        }
                                    }
                                }
                                n = hero4->health + (s32)(amt * sc);
                                if (health_cap < n) n = health_cap;
                                hero4->health = n;
                                if (health != n) hud_health_show(300);
                            }
                            {
                                struct VarsRecord *ir = nanotech_holder_leader->pvar;
                                s32 d5 = ir->in_flight - 1;
                                ir->in_flight = d5;
                                if ((s32)(d5 << 24) < 0) ir->in_flight = 0;
                            }
                            if (pvars->variant) {
                                class_sound_play(1, 0x20, self, 0x200);
                            } else {
                                class_sound_play(1, 0x20, self, 0x1F5);
                            }
                            pvars->collected = 1;
                        }
                        particle_free(orb);
                        *flight_slot = 0;
                    } else {
                        struct Particle *n2;
                        *(vu0_q *)&L.e = *(vu0_q *)&orb->unk_10;
                        f = 1.0f - (f32)motion->life2 / (f32)motion->life;
                        orb_position = &orb->s.orb_position_x;
                        L.b.x = orb_position[0];
                        L.b.y = orb_position[1];
                        L.b.z = orb_position[2];
                        L.b.w = 0.0f;
                        L.a.x = L.b.x - motion->unk_04;
                        L.a.y = L.b.y - motion->y8;
                        L.a.z = L.b.z - motion->angle;
                        L.d.x = L.c.x - motion->unk_04;
                        L.d.y = L.c.y - motion->y8;
                        L.d.z = L.c.z - motion->angle;
                        orb->unk_10 = scalar_cubic(L.a.x, L.b.x, L.c.x, L.d.x, f);
                        orb->y14 = scalar_cubic(L.a.y, L.b.y, L.c.y, L.d.y, f);
                        orb->unk_18 = scalar_cubic(L.a.z, L.b.z, L.c.z, L.d.z, f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + orb->unk_10;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + orb->y14;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + orb->unk_18;
                        n2 = particle_spawn_follow_sparkle(&L.f, 0x11, 0, 0);
                        if (n2 != 0) {
                            n2->color = pvars->variant ? nanotech_alt_color : nanotech_color;
                            n2->size = nanotech_glow_size[0];
                        }
                        vec_add_ba(&L.e, &orb->unk_10, &L.e);
                        vec_scale(&L.e, &L.e, 0.5f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + L.e.z;
                        n2 = particle_spawn_follow_sparkle(&L.f, 0x11, 0, 0);
                        if (n2 != 0) {
                            n2->color = pvars->variant ? nanotech_alt_color : nanotech_color;
                            n2->size = nanotech_glow_size[0];
                        }
                    }
                }
            }
        }
        break;
    /* State 4: a finished first holder stays only to animate the shared offsets. */
    case 4:
        if (nanotech_holder_leader == self) update_nanotech_ball_slot_offsets();
        break;
    /* State 5: outside the current level chunk; checked every other frame. */
    case 5:
        if ((frame_counter & 1) != 0 && level_chunk_is_current_at(&self->position) != 0) moby_set_state(self, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_00302118 */
