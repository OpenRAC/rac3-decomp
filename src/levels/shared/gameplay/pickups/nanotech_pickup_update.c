#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/pickups/nanotech_pickup_update.h"
#include "pvars/shared_effects.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/weapon.h"
#include "structs/enemy.h"
#include "structs/particle.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_0039E1B0 */
extern f32 nanotech_pickup_orbit_radius;
extern f32 nanotech_pickup_radius_pulse;
extern f32 nanotech_pickup_bob_height;
extern f32 nanotech_pickup_bob_speed;
extern f32 nanotech_pickup_target_height;
extern f32 nanotech_pickup_arc_size;
extern f32 nanotech_pickup_glow_size;
extern f32 nanotech_pickup_orb_size;
extern s32 nanotech_pickup_glow_frames;
extern s32 nanotech_pickup_collect_frames;
extern s32 nanotech_pickup_hold_frames;
extern s32 nanotech_pickup_flight_frames_min;
extern s32 nanotech_pickup_flight_frames_max;
extern s32 nanotech_pickup_alt_color;
extern s32 nanotech_pickup_color;
extern u8 nanotech_pickup_orb_spin;
extern f32 nanotech_pickup_pulse_speeds[2];
extern f32 nanotech_pickup_health_total;
extern struct Moby *nanotech_pickup_leader;
extern s32 carry_platform;
extern s32 frame_counter;
__asm__(".extern D_L01_001DE128, 4");
__asm__(".extern D_L01_001DE170, 4");
__asm__(".extern D_L01_001DE124, 4");
__asm__(".extern D_L01_001DE120, 4");
__asm__(".extern D_L01_001DE168, 4");
__asm__(".extern D_L01_001DE164, 4");
__asm__(".extern D_L01_001DE108, 4");
__asm__(".extern D_L01_001DE10C, 4");
__asm__(".extern D_L01_001DE16C, 4");
__asm__(".extern D_L01_001DE150, 4");
__asm__(".extern D_L01_001DE154, 4");
__asm__(".extern D_L01_001DE158, 4");
__asm__(".extern D_L01_001DE15C, 4");
__asm__(".extern D_L01_001DE114, 4");
__asm__(".extern D_L01_001DE110, 4");
__asm__(".extern D_L01_001DE104, 1");
__asm__(".extern D_L01_001DE178, 8");
__asm__(".extern D_L01_001E20E0, 16");
__asm__(".extern D_L01_001DAFEC, 16");
__asm__(".extern D_L01_001DFB40, 16");
__asm__(".extern D_001D5469, 16");


extern struct Hero hero;
extern u8 hero_gravity_down[];
extern u8 mirror_mode_enabled[8];
extern u8 player_bolts[];
extern u8 camera_transform[];
/* the strand basis, declared as small data like `glow_update`'s `glow_flare_directions` (address rebuilt per copy) */
extern vu0_v4 nanotech_pickup_orbit_basis[6] __attribute__((section(".sdata")));

/* Update of a nanotech health pickup, probably the orbs from a health crate: animates its
   particle strands, and once the source moby is gone and the hero can use them, flies them to
   the hero and adds health as each arrives. The strand count is in the pvars, and one pickup at
   a time (`nanotech_pickup_leader`) tracks how many are in flight. */
void nanotech_pickup_update(struct Moby *moby) {
    extern void vec_set_length(void *, void *, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void offset_down_gravity(void *, void *, void *, f32);
    extern s32 crate_is_deactivated(void *);
    extern void nanotech_orbs_fall(struct Moby *);
    extern f32 fast_sin(f32);
    extern f32 angle_add(f32, f32);
    extern f32 vec_distance(void *, void *);
    extern f32 vec_distance_xy(void *, void *);
    extern s32 nanotech_orbs_hero_in_sight(struct Moby *);
    extern void vec_scale(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void nanotech_orbit_spin(struct Moby *);
    extern void nanotech_l01_orb_position(struct Moby *, f32 *, s32);
    extern u8 *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern void moby_carry_delta(struct Moby *, u8 *, u8 *, void *);
    extern s32 timer_tick_short(void *);
    extern s32 timer_tick(void *);
    extern void particle_free(void *);
    extern s32 nanotech_heal_glow_draw(struct Moby *);
    extern void nanotech_orbs_sparkle(struct Moby *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void hud_health_show(s32);
    extern void moby_remove(struct Moby *);
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    NanotechPickupVars *pvars;
    struct { vu0_v4 a, b, c, d, e, f, g; } L;
    struct HeroShadowHERO0063F0C8 *w;
    struct LaserRecord *source_init;
    NanotechPickupFlight *flight;
    NanotechOrbParticle *particle;
    struct Particle *spark;
    s32 i0, i2b, i3, i4, i5, i6, i7, i8, i9;
    struct LaserRecord *source_follow;
    struct Hero *ratchet;
    struct Hero *hero_full;
    struct Hero *hero_heal;
    struct PlayerBolt *tbl2;
    struct PlayerBolt *tbl3;
    struct PlayerBolt *tbl4;
    s32 max_health, full_health, health_cap;
    s32 flight_ticks, boost_ticks, health;
    s32 particle_type;
    f32 *sp;
    s32 ticks_min;
    s32 ticks_max;
    f32 yaw;
    f32 pitch;
    f32 f;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->mode_flags |= 0x41;
        moby->state = 1;
        moby->collision = 0;
        moby->class_byte = 0;
        source_init = (struct LaserRecord *)moby->parent;
        moby->position = source_init->position;
        moby->rotation = source_init->rotation;
        vec_set_length(&pvars->point, &moby->matrix[2], 0.5f);
        vec_add_ab(&pvars->point, &pvars->point, &moby->position);
        pvars->unk_00 = 0.0f;
        pvars->unk_08 = 0;
        pvars->angle = rand_range(pvars->unk_00, 3.14159274f);
        pvars->unk_46 = 0;
        pvars->platform = 0;
        for (i0 = 0; i0 < 4; i0++) {
            pvars->unk_50[i0] = rand_below(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            pvars->unk_48[i0] = (nanotech_pickup_glow_frames * 5 + 2) / 6;
        }
        for (i0 = 0; i0 < pvars->unk_0A; i0++) {
            pvars->ptr[i0] = 0;
        }
        if (nanotech_pickup_leader == 0) {
            void *right = moby->matrix;
            mat3_from_euler_vu0(right, &moby->rotation);
            nanotech_pickup_leader = moby;
            moby->update_dist = 0xFF;
            pvars->unk_0B = 0;
            vec_set_length(&nanotech_pickup_orbit_basis[0], right, nanotech_pickup_orbit_radius);
            nanotech_pickup_orbit_basis[3] = moby->matrix[2];
            vec_set_length(&nanotech_pickup_orbit_basis[1], &moby->matrix[1], nanotech_pickup_orbit_radius);
            nanotech_pickup_orbit_basis[4] = *(vu0_v4 *)right;
            vec_set_length(&nanotech_pickup_orbit_basis[2], &moby->matrix[2], nanotech_pickup_orbit_radius);
            nanotech_pickup_orbit_basis[5] = moby->matrix[1];
        }
        yaw = rand_range(0.0f, 6.28318548f);
        pitch = rand_range(-1.57079637f, 1.57079637f);
        dir_from_angles(pvars->unk_20, 1.0f, yaw, pitch);
        pvars->unk_2C = rand_range_signed(0.785398006f, 1.57079637f);
        /* fall through */
    case 1:
        source_follow = (struct LaserRecord *)moby->parent;
        moby->position = source_follow->position;
        pvars->point = source_follow->position;
        offset_down_gravity(&moby->position, &pvars->point, &pvars->point, -0.5f);
        w = (struct HeroShadowHERO0063F0C8 *)moby->parent;
        if ((s8)(w)->unk_20 < 0 || crate_is_deactivated(w) != 0 || w == moby) {
            moby->state = 2;
            pvars->unk_40 = 0;
        }
        /* fall through */
    case 2:
        if (moby->state == 2) {
            pvars->point = moby->position;
            offset_down_gravity(&moby->position, &pvars->point, &pvars->point, -0.5f);
            nanotech_orbs_fall(moby);
            for (i3 = 0; i3 < pvars->unk_0A; i3++) {
                flight = (NanotechPickupFlight *)pvars->ptr[i3];
                if (flight != 0) {
                    flight = (NanotechPickupFlight *)(&flight->unk_20);
                    f = fast_sin(flight->angle);
                    flight->y8 = nanotech_pickup_radius_pulse * f + nanotech_pickup_orbit_radius;
                    flight->angle = angle_add(flight->angle, nanotech_pickup_pulse_speeds[i3]);
                }
            }
        }
        tbl2 = player_bolts;
        ratchet = &hero;
        max_health = tbl2->unk_08;
        if (ratchet->body_kind == 1) max_health = 4;
        if (moby->state != 1 && nanotech_pickup_leader != 0 && nanotech_pickup_leader->pvar != 0 &&
            ratchet->health != 0 &&
            (ratchet->health + (*(u8 **)&nanotech_pickup_leader->pvar)[0xB] < max_health ||
             (mirror_mode_enabled[1] != 0 && ratchet->invulnerable_frames == 0)) &&
            (pvars->ptr[0] != 0 || pvars->ptr[1] != 0 || pvars->ptr[2] != 0) &&
            vec_distance(&moby->position, &hero.pos) < 10.0f && nanotech_orbs_hero_in_sight(moby) != 0) {
            moby->state = 3;
            (*(u8 **)&nanotech_pickup_leader->pvar)[0xB] += 1;
            w = (struct HeroShadowHERO0063F0C8 *)&hero.pos;
            if (mirror_mode_enabled[1] != 0) w->unk_15C = 500;
            pvars->boost_ticks = (nanotech_pickup_collect_frames * 5 + 2) / 6;
            w = (struct HeroShadowHERO0063F0C8 *)(w->unk_260);
            vec_scale(&L.d, w, -nanotech_pickup_target_height);
            vec_add_ba(&L.d, &hero.pos, &L.d);
            vec_scale(&L.a, w, -nanotech_pickup_arc_size);
            vec_sub_ab(&L.c, &L.d, &moby->position);
            offset_down_gravity(&moby->position, &L.c, &L.c, 0.5f);
            vec3_cross(&L.e, &L.c, &L.a);
            vec3_cross(&L.a, &L.e, &L.c);
            vec_rotate_axis(&L.a, &L.a, &L.c, -1.57079637f);
            vec_set_length(&L.a, &L.a, nanotech_pickup_arc_size);
            vec_scale(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < pvars->unk_0A; i4++) {
                particle = pvars->ptr[i4];
                if (particle != 0) {
                    f32 *d3, *d4, *s3;
                    flight = &particle->s;
                    vec_rotate_axis(&L.b, &L.a, &L.c, (f32)i4 * 0.448549628f);
                    vec_add_ab(&L.g, &L.f, &L.b);
                    ticks_min = nanotech_pickup_flight_frames_min;
                    ticks_max = nanotech_pickup_flight_frames_max;
                    d3 = &flight->unk_04;
                    d4 = &flight->unk_10;
                    d3[0] = L.g.x;
                    d3[1] = L.g.y;
                    d3[2] = L.g.z;
                    s3 = &pvars->ptr[i4]->unk_10;
                    d4[0] = s3[0];
                    d4[1] = s3[1];
                    d4[2] = s3[2];
                    flight_ticks = (rand_int(ticks_min, ticks_max) * 5 + 2) / 6;
                    flight->flight_ticks = flight_ticks;
                    flight->flight_ticks2 = flight_ticks;
                }
            }
        }
        pvars->unk_00 = nanotech_pickup_bob_height * fast_sin(pvars->angle);
        pvars->angle = angle_add(pvars->angle, nanotech_pickup_bob_speed);
        if (nanotech_pickup_leader == moby) nanotech_orbit_spin(moby);
        L.a = moby->position;
        offset_down_gravity(&moby->position, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (sphere_frustum_classify(&L.a, 64.0f) >= 0) {
            particle_type = 0x21;
            if (10.0f < vec_distance_xy(&moby->position, camera_transform)) particle_type = 4;
            for (i5 = 0; i5 < pvars->unk_0A; i5++) {
                nanotech_l01_orb_position(moby, &L.b, i5);
                spark = particle_spawn_follow_sparkle(&L.b, particle_type, 2, 0);
                if (spark != 0) {
                    NanotechOrbParticle *pt = (NanotechOrbParticle *)spark;
                    NanotechPickupFlight *pq = &pt->s;
                    L.c = moby->position;
                    qzero(&L.d);
                    if (moby->state == 1) {
                        moby_carry_delta(moby, (u8 *)moby->parent, &moby->position, &L.d);
                    } else if (pvars->platform != 0) {
                        moby_carry_delta(moby, (u8 *)pvars->platform, &moby->position, &L.d);
                        vec_sub_ab(&L.c, &L.c, &L.d);
                    }
                    vec_add_ab(&L.b, &L.b, &L.d);
                    pq->unk_10 = pt->unk_10 - L.c.x;
                    pq->y14 = pt->y14 - L.c.y;
                    pq->unk_18 = pt->unk_18 - L.c.z;
                    if (moby->state == 2) {
                        *(u8 **)&pq->unk_04 = moby;
                    } else {
                        *(u8 **)&pq->unk_04 = (u8 *)moby->parent;
                    }
                    if (pvars->unk_47) {
                        pt->unk_04 = nanotech_pickup_alt_color;
                    } else {
                        pt->unk_04 = nanotech_pickup_color;
                    }
                    pt->unk_0C = nanotech_pickup_glow_size;
                }
                if (pvars->ptr[i5] == 0) {
                    pvars->ptr[i5] = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.b, 0, 1, 0);
                    if (pvars->ptr[i5] != 0) {
                        NanotechPickupFlight *sqn = &pvars->ptr[i5]->s;
                        sqn->angle = 0.0f;
                        sqn->y8 = nanotech_pickup_orbit_radius;
                        pvars->ptr[i5]->unk_0C = nanotech_pickup_orb_size;
                        if (pvars->unk_47) {
                            pvars->ptr[i5]->unk_04 = nanotech_pickup_alt_color;
                        } else {
                            pvars->ptr[i5]->unk_04 = nanotech_pickup_color;
                        }
                    }
                } else {
                    *(vu0_q *)&pvars->ptr[i5]->unk_10 = *(vu0_q *)&L.b;
                    pvars->ptr[i5]->unk_08 += nanotech_pickup_orb_spin;
                }
            }
        } else if (carry_platform != 0 || pvars->platform != 0) {
            for (i6 = 0; i6 < pvars->unk_0A; i6++) {
                if (pvars->ptr[i6] != 0) *(vu0_q *)&pvars->ptr[i6]->unk_10 = *(vu0_q *)&moby->position;
            }
        }
        if (timer_tick(&pvars->unk_70) != 0) {
            for (i2b = 0; i2b < pvars->unk_0A; i2b++) {
                if (pvars->ptr[i2b] != 0) {
                    particle_free(pvars->ptr[i2b]);
                    pvars->ptr[i2b] = 0;
                }
            }
            if (nanotech_pickup_leader == moby) {
                moby->state = 4;
            } else {
                moby_remove(moby);
            }
        }
        break;
    case 3:
        if (nanotech_pickup_leader == moby) nanotech_orbit_spin(moby);
        if (pvars->unk_46 != 0) {
            u8 *w3a = hero_gravity_down;
            vec_scale(&moby->position, w3a, -nanotech_pickup_target_height);
            vec_add_ab(&moby->position, w3a - 0x260, &moby->position);
            moby->rotation.w = 0.52359879f;
            if (nanotech_heal_glow_draw(moby) != 0) {
                if (rand_below(5) == 0) nanotech_orbs_sparkle(moby);
            }
        }
        hero_full = &hero;
        tbl3 = player_bolts;
        full_health = tbl3->unk_08;
        if (hero_full->body_kind == 1) full_health = 4;
        if (hero_full->health == full_health && hero_full->invulnerable_frames != 0 && mirror_mode_enabled[1] != 0) {
            boost_ticks = (nanotech_pickup_hold_frames * 5 + 2) / 6;
            if (pvars->boost_ticks < boost_ticks) {
                pvars->boost_ticks = boost_ticks;
                for (i7 = 0; i7 < 4; i7++) pvars->unk_48[i7]++;
            }
        }
        if (timer_tick_short(&pvars->boost_ticks) != 0) {
            for (i8 = 0; i8 < pvars->unk_0A; i8++) {
                if (pvars->ptr[i8] != 0) {
                    particle_free(pvars->ptr[i8]);
                    pvars->ptr[i8] = 0;
                }
            }
            if (nanotech_pickup_leader == moby) {
                moby->state = 4;
            } else {
                moby_remove(moby);
            }
        } else {
            u8 *w3b = hero_gravity_down;
            vec_scale(&L.c, w3b, -nanotech_pickup_target_height);
            vec_add_ab(&L.c, w3b - 0x260, &L.c);
            for (i9 = 0; i9 < pvars->unk_0A; i9++) {
                particle = pvars->ptr[i9];
                if (particle != 0) {
                    flight = &particle->s;
                    if (timer_tick_short(&flight->flight_ticks2) != 0) {
                        if (pvars->unk_46 == 0) {
                            s32 new_health;
                            hero_heal = &hero;
                            tbl4 = player_bolts;
                            health_cap = tbl4->unk_08;
                            if (hero_heal->body_kind == 1) health_cap = 4;
                            health = hero_heal->health;
                            if (health != 0) {
                                new_health = health + (s32)pvars->unk_3C;
                                if (health_cap < new_health) new_health = health_cap;
                                hero_heal->health = new_health;
                                nanotech_pickup_health_total += pvars->unk_3C;
                                if (health != new_health) hud_health_show(300);
                            }
                            {
                                struct VarsRecord *leader_pvars = nanotech_pickup_leader->pvar;
                                s32 in_flight = leader_pvars->in_flight - 1;
                                leader_pvars->in_flight = in_flight;
                                if ((s32)(in_flight << 24) < 0) leader_pvars->in_flight = 0;
                            }
                            if (pvars->unk_47) {
                                class_sound_play(1, 0x20, moby, 0x200);
                            } else {
                                class_sound_play(1, 0x20, moby, 0x1F5);
                            }
                            pvars->unk_46 = 1;
                        }
                        particle_free(particle);
                        pvars->ptr[i9] = 0;
                    } else {
                        struct Particle *trail;
                        *(vu0_q *)&L.e = *(vu0_q *)&particle->unk_10;
                        f = 1.0f - (f32)flight->flight_ticks2 / (f32)flight->flight_ticks;
                        sp = &particle->s.orb_position_x;
                        L.b.x = sp[0];
                        L.b.y = sp[1];
                        L.b.z = sp[2];
                        L.b.w = 0.0f;
                        L.a.x = L.b.x - flight->unk_04;
                        L.a.y = L.b.y - flight->y8;
                        L.a.z = L.b.z - flight->angle;
                        L.d.x = L.c.x - flight->unk_04;
                        L.d.y = L.c.y - flight->y8;
                        L.d.z = L.c.z - flight->angle;
                        particle->unk_10 = scalar_cubic(L.a.x, L.b.x, L.c.x, L.d.x, f);
                        particle->y14 = scalar_cubic(L.a.y, L.b.y, L.c.y, L.d.y, f);
                        particle->unk_18 = scalar_cubic(L.a.z, L.b.z, L.c.z, L.d.z, f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + particle->unk_10;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + particle->y14;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + particle->unk_18;
                        trail = particle_spawn_follow_sparkle(&L.f, 0x11, 0, 0);
                        if (trail != 0) {
                            if (pvars->unk_47) trail->color = nanotech_pickup_alt_color;
                            else trail->color = nanotech_pickup_color;
                            trail->size = nanotech_pickup_glow_size;
                        }
                        vec_add_ba(&L.e, &particle->unk_10, &L.e);
                        vec_scale(&L.e, &L.e, 0.5f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + L.e.z;
                        trail = particle_spawn_follow_sparkle(&L.f, 0x11, 0, 0);
                        if (trail != 0) {
                            if (pvars->unk_47) trail->color = nanotech_pickup_alt_color;
                            else trail->color = nanotech_pickup_color;
                            trail->size = nanotech_pickup_glow_size;
                        }
                    }
                }
            }
        }
        break;
    case 4:
        if (nanotech_pickup_leader == moby) nanotech_orbit_spin(moby);
        break;
    case 5:
        if ((frame_counter & 1) != 0 && level_chunk_is_current_at(&moby->position) != 0) moby_set_state(moby, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_0039E1B0 */

LINKER_REMNANT("asm/levels", func_L01_0039F0F0);

/* localdecomp:start func_L01_0039F0F8 */
extern s32 carry_platform_0039F0F8;
extern u8 coll_result[];
extern s32 level_custom_gravity_0039F0F8_b;
extern s32 gravity_cylinder_mode_0039F0F8_b;
extern s32 level_custom_gravity_0039F0F8;
extern s32 gravity_cylinder_mode_0039F0F8;
__asm__(".extern D_L01_001D673C_0039F0F8, 4");
__asm__(".extern D_L01_001DAFEC_0039F0F8, 16");
__asm__(".extern D_L01_001D673C_0039F0F8_b, 16");
__asm__(".extern D_L01_001D6740_0039F0F8_b, 16");
__asm__(".extern D_L01_001D6740_0039F0F8, 4");

extern void mat4_from_mat3(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void moby_carry_pose(struct Moby *, s32, void *, void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern struct MobyHit *damage_queue_get(struct Moby *, s32, s32);
extern s32 timer_tick(void *);
extern void qwack_duck_v4_explode(struct Moby *);
extern void blob_shadow_add(struct Moby *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_yaw_turn_towards(struct Moby *, f32, f32, void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_play_sound(s32, s32, struct Moby *);
extern void qwack_duck_v4_egg_lay(struct Moby *);
extern s32 coll_sphere_sweep(struct Moby *, void *, void *, f32, f32, f32, f32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void raycast_to_gravity_center_front(void *, void *, f32, s32, s32);
extern s32 collision_hit_material(void);
extern void qwack_duck_end(struct Moby *);
extern void moby_gravity_up(struct Moby *, void *, s32);
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/*
 * Per-frame update of a Qwack-O-Ray V4 duck: it idles with random calls and animations, wanders,
 * searches for an enemy and runs at it laying eggs, and explodes when it is hit or its path is
 * blocked. The state byte selects the behavior.
 */
void qwack_duck_v4_update(struct Moby *moby) {
    struct { vu0_v4 a, b, c, d, e, g; } L;
    struct Hero *ratchet;
    struct Moby *target;
    f32 target_yaw;
    struct QwackDuckV4Vars *pvars = moby->pvar;
    f32 angle;
    f32 f;
    s32 material;
    struct MobyHit *hit;

    if (moby->state != 0 && carry_platform_0039F0F8 != 0) {
        mat4_from_mat3(&L.c, moby->matrix);
        matrix_to_angles(&L.c, &L.a);
        moby_carry_pose(moby, carry_platform_0039F0F8, &moby->position, &L.a, &moby->position, &L.b);
        mat3_from_euler_vu0(moby->matrix, &L.b);
        moby->rotation = L.b;
    }
    hit = damage_queue_get(moby, 0x8010000, 0);
    if ((timer_tick(&pvars->timer_A8) && level_custom_gravity_0039F0F8) || hit != 0) {
        qwack_duck_v4_explode(moby);
    }
    blob_shadow_add(moby, 0.400000006f);
    ratchet = &hero;
    pvars->counter += 1;
    angle = fast_atan2(moby->position.x - ratchet->pos.x,
                        moby->position.y - ratchet->pos.y);
    switch (moby->state) {
    case 1:
        if (moby->anim_flags & 2) {
            angle = rand_range(0.0f, 100.0f);
            if (0.0f <= angle && angle < 10.0f) moby_anim_blend(moby, 0, 0, 8);
            if (10.0f <= angle && angle < 20.0f) moby_anim_blend(moby, 1, 0, 8);
            if (20.0f <= angle && angle < 40.0f) moby_anim_blend(moby, 2, 0, 8);
            if (40.0f <= angle && angle < 100.0f && gravity_cylinder_mode_0039F0F8 == 0 && level_custom_gravity_0039F0F8_b == 0) {
                L.c = moby->position;
                target = target_search_level(&L.c, 0, 1.57079637f, 999.0f, -1.0f, -1.0f);
                pvars->target = target;
                if (target != 0) {
                    moby_set_state(moby, 8, -1);
                    moby_anim_blend(moby, 4, 0, 1);
                    moby->anim_speed = 1.0f;
                }
            }
        }
        if (vec_distance_xy(&moby->position, &hero.pos) < 2.0f && gravity_cylinder_mode_0039F0F8 == 0 && level_custom_gravity_0039F0F8 == 0) {
            moby_set_state(moby, 2, -1);
            moby_anim_blend(moby, 4, 0, 1);
            moby->anim_speed = 1.0f;
        }
        if (timer_tick(&pvars->timer_90)) {
            if (gravity_cylinder_mode_0039F0F8 != 0) return;
            if (level_custom_gravity_0039F0F8_b == 0) {
                if (rand_below(2)) {
                    moby_set_state(moby, 5, -1);
                    pvars->timer_90 = (rand_int(400, 600) * 5 + 2) / 6;
                    moby_anim_blend(moby, 3, 0, 8);
                } else {
                    moby_set_state(moby, 6, -1);
                    pvars->timer_90 = (rand_int(180, 360) * 5 + 2) / 6;
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 8:
        target = pvars->target;
        target_yaw = fast_atan2(target->position.x - moby->position.x, target->position.y - moby->position.y);
        moby_yaw_turn_towards(moby, target_yaw, 0.00031415929f, pvars->accel, 0.000628318579f, 0.0209439527f);
        vec_set_length(&L.b, moby->matrix, 0.0500000045f);
        vec_add_ba(&L.a, &moby->position, &L.b);
        if (timer_tick(&pvars->timer_A0)) {
            moby_play_sound(0, 0, moby);
            qwack_duck_v4_egg_lay(moby);
        }
        if (!coll_sphere_sweep(moby, &moby->position, &L.a, 0.5f, 0.6f, 0.25f, 0.52359879f, 0))
            qwack_duck_v4_explode(moby);
        break;
    case 6:
        if (moby->anim_flags & 2) moby_anim_blend(moby, 4, 0, 8);
        if (timer_tick(&pvars->timer_90)) {
            moby_set_state(moby, 1, -1);
            pvars->timer_90 = (rand_int(120, 600) * 5 + 2) / 6;
            moby_anim_blend(moby, rand_below(2), 0, 8);
        }
        break;
    case 5:
        if (moby->anim_flags & 2) moby_anim_blend(moby, 3, 0, 2);
        if (vec_distance_xy(&moby->position, &hero.pos) < 2.0f) {
            moby_set_state(moby, 2, -1);
            moby_anim_blend(moby, 4, 0, 1);
        }
        if (timer_tick(&pvars->timer_90)) {
            moby_set_state(moby, 1, -1);
            pvars->timer_90 = (rand_int(400, 600) * 5 + 2) / 6;
        }
        f = rand_range(-30.0f, 30.0f);
        moby_yaw_turn_towards(moby, angle_add(moby->rotation.z, f * 0.0174532924f), 0.000209439531f, pvars->accel, 0.000628318579f, 0.0157079641f);
        vec_set_length(&L.b, moby->matrix, 0.00500000035f);
        vec_add_ba(&L.a, &moby->position, &L.b);
        if (!coll_sphere_sweep(moby, &moby->position, &L.a, 0.1f, 0.5f, 0.25f, 0.52359879f, 0)) {
            f = rand_range(20.0f, 135.0f);
            moby_yaw_turn_towards(moby, angle_add(moby->rotation.z, f * 0.0174532924f), 6.98131698e-05f, pvars->accel, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 2:
        L.c = moby->position;
        target = target_search_level(&L.c, 0, 1.57079637f, 999.0f, -1.0f, -1.0f);
        pvars->target = target;
        if (target != 0) {
            target_yaw = fast_atan2(target->position.x - moby->position.x, target->position.y - moby->position.y);
            moby_yaw_turn_towards(moby, target_yaw, 0.00031415929f, pvars->accel, 0.000628318579f, 0.0209439527f);
            vec_set_length(&L.b, moby->matrix, 0.0500000045f);
            vec_add_ba(&L.a, &moby->position, &L.b);
        }
        if (!coll_sphere_sweep(moby, &moby->position, &L.a, 0.5f, 0.6f, 0.25f, 0.52359879f, 0)) {
            qwack_duck_v4_explode(moby);
        } else if (angle_between(angle, moby->rotation.z) > 0.52359879f) {
            moby_yaw_turn_towards(moby, angle, 0.000558505359f, pvars->accel, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 10:
        raycast_to_gravity_center_front(&moby->position, &moby->position, 0.5f, 0, 0);
        material = collision_hit_material();
        if (material > 0 && material != 10 && material != 7 && gravity_cylinder_mode_0039F0F8 == 0) {
            qwack_duck_end(moby);
            return;
        }
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 4:
        moby_gravity_up(moby, &L.c, 0);
        vec_set_length(&L.c, &L.c, 4.0f);
        vec_add_ba(&L.d, &moby->position, &L.c);
        vec_set_length(&L.c, &L.c, -1.0f);
        vec_add_ba(&L.e, &moby->position, &L.c);
        if (coll_line(&L.e, &L.d, 0, moby, 0)) {
            struct Hero *hero_data = &hero;
            struct CollResult *ground_hit = coll_result;
            if (ground_hit->moby != hero_data->body_moby) {
                moby->position = ground_hit->pos;
            }
        }
        material = collision_hit_material();
        if (material > 0 && material != 10 && material != 7 && gravity_cylinder_mode_0039F0F8 == 0) {
            qwack_duck_v4_explode(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
        break;
    }
    if (gravity_cylinder_mode_0039F0F8_b == 0 && level_custom_gravity_0039F0F8_b == 0) {
        L.c = moby->position;
        (&L.c)->z += 0.5f;
        moby->position.z = raycast_down_height_front(&L.c, 0, 0, 0.5f);
        material = collision_hit_material();
        if (material > 0 && material != 10 && material != 7 && gravity_cylinder_mode_0039F0F8 == 0) qwack_duck_v4_explode(moby);
    }
}
/* localdecomp:end func_L01_0039F0F8 */

/* localdecomp:start func_L01_0039FBD0 */


extern s32 gravity_cylinder_mode_0039FBD0;
__asm__(".extern D_L01_001D6740_0039FBD0, 16");
extern s32 level_custom_gravity_0039FBD0;
__asm__(".extern D_L01_001D673C_0039FBD0, 16");
extern s32 qwack_duck_skill_count_0039FBD0;
__asm__(".extern D_L01_001D67B0_0039FBD0, 16");
extern s32 D_L01_001D67B0_sda_0039FBD0 __attribute__((section(".sdata")));
extern u8 item_weapon_rows_0039FBD0[];
extern struct WeaponRow weapon_table_l01_0039FBD0[];
extern struct Hero hero_0039FBD0;
extern s32 level_current;
__asm__(".extern D_001D545C_0039FBD0, 16");

extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void duck_list_add(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern void skill_point_award(s32);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_update_bounds(void *);

/* Turns an enemy into a Qwack-O-Ray V4 duck: spawns the duck (class 0x189B) at the enemy's
   position, initializes it, removes the enemy and returns the duck, or 0 when no moby slot is
   free. */
u8 *qwack_duck_v4_spawn(struct Moby *enemy) {
    struct Moby *duck;
    struct QwackDuckV4Vars *pvars;
    struct DamageRecord *damage_record;
    f32 matrix[16] __attribute__((aligned(16)));
    f32 f;

    duck = moby_spawn(0x189B, 0xC0);
    if (duck != 0) {
        duck->update_dist = 0x7F;
        duck->draw_dist = 0x7F;
        duck->in_view = 1;
        pvars = duck->pvar;
        duck->anim_speed = rand_range(0.85f, 1.15f);
        duck->mode_flags |= 0x20;
        moby_set_colour(duck, 0x40, 0x10, 0x10);
        *(vu0_q *)&duck->position = *(vu0_q *)&enemy->position;
        if (gravity_cylinder_mode_0039FBD0 != 0 || level_custom_gravity_0039FBD0 != 0) {
            mat4_from_mat3(&matrix, &enemy->matrix[0]);
            matrix_to_angles(&matrix, &duck->rotation);
        } else {
            qzero(&duck->rotation);
            duck->rotation.z = fast_atan2(duck->position.x - hero_0039FBD0.pos.x, duck->position.y - hero_0039FBD0.pos.y);
        }
        duck->state = 1;
        pvars->unk_76 = 0;
        pvars->unk_74 = rand_int(100, 250);
        pvars->timer_90 = 0x1F4;
        pvars->unk_94 = 12;
        pvars->unk_7C = 0;
        pvars->counter = 0;
        if (((struct WeaponRow *)(item_weapon_rows_0039FBD0[0x8F] * 0xF0 + (u32)weapon_table_l01_0039FBD0))->level >= 4) {
            pvars->unk_A4 = 1;
        } else {
            pvars->unk_A4 = 0;
        }
        if (level_custom_gravity_0039FBD0 != 0) {
            duck->state = 0xA;
        } else {
            duck->state = 4;
        }
        pvars->unk_00 = &pvars->unk_04[44];
        pvars->unk_39 = 1;
        duck->collision = duck->pclass->collision;
        duck_list_add(duck);
        pvars->timer_A8 = (rand_int(100, 350) * 5 + 2) / 6;
        f = 1.0f;
        if (((struct WeaponRow *)(item_weapon_rows_0039FBD0[0x8F] * 0xF0 + (u32)weapon_table_l01_0039FBD0))->level != 0) {
            f = 4.0f;
        }
        pvars->unk_88 = f;
        pvars->unk_80 = -1;
        damage_record = moby_damage_record(enemy);
        if (damage_record != 0) {
            damage_record->weapon = 0x8F;
        }
        if (level_current == 5 && enemy->oclass == 0x19DB) {
            D_L01_001D67B0_sda_0039FBD0 = qwack_duck_skill_count_0039FBD0 + 1;
            if (D_L01_001D67B0_sda_0039FBD0 >= 0xF) {
                skill_point_award(7);
            }
        }
        if ((duck->mode_flags & 0x1000) != 0) {
            moby_killed(enemy, 0, 3);
        }
        if (damage_record != 0 && damage_record->life_state == 1) {
            damage_record->life_state = 2;
        } else {
            moby_remove(enemy);
        }
        moby_update_bounds(duck);
    }
    return duck;
}
/* localdecomp:end func_L01_0039FBD0 */

/* localdecomp:start func_L01_0039FEB0 */
extern s32 qwack_duck_v4_count;
__asm__(".extern D_L01_001DDB8C, 16");
__asm__(".extern D_L01_001DAFEC, 4");
extern struct GameCameraMp game_camera;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 *ball_touched_mobys[];
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, f32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_fluttering_scrap(void *, void *, s32);
extern void flutter_burst_spawn(void *, s32, s32, s32, s32, f32, f32);
extern void flutter_piece_spawn(void *, void *, void *);
extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void duck_list_remove(void *);


/* Blows up a Qwack-O-Ray V4 duck: throws particles and debris, spawns an explosion, damages the
   enemies within 3 units and removes the duck. */
void qwack_duck_v4_explode(struct Moby *duck) {
    vu0_v4 velocity, position;
    struct { vu0_v4 v; u8 pad10[8]; u8 b18, b19; u16 h1a; u8 pad1c[4]; s32 w20; } damage;
    s32 i, j, k, l, victim_count;
    struct Moby *explosion;
    f32 a, b, angle, speed, dir;
    if (duck) moby_play_sound(1, 0, duck);
    for (i = 0; i < 25 - qwack_duck_v4_count; i++) {
        a = rand_range(0.0f, 0.37f);
        dir_from_angles(&position, a, rand_angle(), rand_angle());
        position.z += rand_range(0.35f, 0.6f);
        vec_add_ba(&position, &position, &duck->position);
        a = rand_range(0.0030000003f, 0.024000002f);
        dir_from_angles(&velocity, a, rand_angle(), rand_angle());
        particle_spawn_growing_puff(&position, &velocity, 0x4F7F7F7F, 0x202020, 150000.0f, rand_int(25, 47));
    }
    for (j = 0; j < 30 - qwack_duck_v4_count; j++) {
        dir = fast_atan2(game_camera.x - duck->position.x, game_camera.y - duck->position.y);
        rand_range_signed(1.0f, 2.0f);
        velocity.x = duck->position.x + rand_range_signed(0.0f, 0.15f);
        velocity.y = duck->position.y + rand_range_signed(0.0f, 0.15f);
        velocity.z = duck->position.z + rand_range_signed(0.0f, 0.15f);
        speed = rand_range(3.0f, 7.0f);
        angle = angle_add(dir, rand_range_signed(0.0f, 2.61799383f));
        position.x = fast_cos(angle) * (speed * 0.020000001f);
        position.y = fast_sin(angle) * (speed * 0.020000001f);
        position.z = 0.0f;
        position.z = rand_range(5.0f, 10.0f) * 0.020000001f;
        particle_spawn_fluttering_scrap(&velocity, &position, 142);
    }
    flutter_burst_spawn(duck, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        a = rand_range(0.0f, 0.35f);
        dir_from_angles(&position, a, rand_angle(), rand_angle());
        position.z += 0.25f;
        vec_add_ba(&position, &position, &duck->position);
        b = rand_range(0.060000002f, 0.120000005f);
        dir_from_angles(&velocity, b, rand_angle(), 1.22173047f);
        velocity.z = rand_range(3.0f, 5.0f) * 0.020000001f;
        flutter_piece_spawn(duck, &position, &velocity);
    }
    explosion = explosion_spawn(&duck->position, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
                              0, 1, 1, 0, 0, 0, 0x10000, carry_platform, 0x388EF7, 0x63F7, 0x407FFF,
                              0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    if (explosion) explosion->parent = (s32)duck->parent;
    victim_count = ball_damage(&duck->position, 0, duck, 0, 3.0f);
    for (l = 0; l < victim_count; l++) {
        struct Moby *victim = ball_touched_mobys[l];
        if (victim->pclass->kind == 5 || (victim->mode_flags & 0x4000)) {
            vec_sub_ba(&velocity, &victim->position, &duck->position);
            vec_set_length(&velocity, &velocity, 1.0f);
            vec_set_length(&damage, &damage, 1.0f); /* as retail: scales the hit record before anything is written to it */
            damage_info_fill(&damage, duck, 0x1010000, (weapon_table_l01 + item_weapon_rows[0x8F])->damage * 0.2f, &velocity);
            damage.v = velocity;
            damage.v.w = 5627.9248f;
            damage.w20 = 1;
            damage.b18 = 5;
            damage.b19 = 3;
            damage.h1a = victim->oclass;
            damage_queue(victim, &damage);
        }
    }
    qwack_duck_v4_count--;
    duck_list_remove(duck);
    moby_remove(duck);
}
/* localdecomp:end func_L01_0039FEB0 */
