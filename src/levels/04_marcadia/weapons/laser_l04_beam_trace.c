#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"

/* localdecomp:start func_L04_0035A6E0 */
#include "vu0.h"

typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } LaserBeamSegment;
typedef struct { s32 st; s32 pad4; void *f8; s32 fC; } LaserBeamHitState;
typedef struct LaserHitMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *f20;
    u8 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 *f68;
    u8 pad6C[0xAA - 0x6C];
    s16 fAA;
    u8 padAC[4];
    u8 fB0;
    u8 padB1[7];
    struct LaserHitMoby *fB8;
} LaserHitMoby;
typedef struct { u8 pad0[0x18]; LaserHitMoby *f18; s16 f1C; } LaserMobyDamageRecord;
typedef struct {
    s32 f0;
    LaserHitMoby *f4;
    LaserHitMoby *f8;
    u8 pad0C[0x10];
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    LaserHitMoby *f30;
    s32 f34;
    u8 pad38[0x50 - 0x38];
    LaserBeamSegment ent[4];
    LaserBeamHitState inf[4];
} LaserEmitterVars;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 f18;
    u8 pad19;
    u16 f1A;
    u8 pad1C[0x30 - 0x1C];
} LaserDamageRecord;
typedef struct { u8 pad0[0x18]; LaserHitMoby *tgt; u8 pad1C[4]; vu0_v4 pos; } LaserCollHit;
typedef struct { u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x25C0 - 0x1DE]; LaserHitMoby *body_moby; } LaserHeroView;

extern LaserCollHit coll_hit_result;
extern LaserHeroView hero;
extern s32 level_current;
extern s32 frame_counter;
extern u8 *cuboid_table;
extern u8 *moby_array;
extern LaserHitMoby *hero_moby[];
extern u8 progress_flags[];
extern u8 D_001BBB18[];
__asm__(".extern D_L04_001E1848, 4");
extern u8 *laser_ignore_list[] __attribute__((section(".sdata")));
__asm__(".extern D_L04_001DD560, 4");
extern s32 laser_ignore_count;
__asm__(".extern D_L04_001DD518, 4");
extern void *laser_refractor_style_table[] __attribute__((section(".sdata")));

extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(u8 **, s32 *, void *);
extern void coll_ignore_list_restore(u8 **, s32 *);
extern void laser_beam_switch_on(void *, void *);
extern s32 laser_path_reaches(void *, void *, void *);
extern s32 refractor_is_deployed(void);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern s32 refractor_clip_segment(void *, void *, void *, void *);
extern void refractor_set_incoming_beam(void *, s32, void *, void *, void *, s32);
extern void laser_receiver_set_lit(void *, void *, s32);
extern void laser_receiver_get_point(void *, void *);
extern void laser_relay_shut_off(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 shield_charger_points_get(void);
extern s32 moby_is_class_500_to_540(void *);
extern LaserMobyDamageRecord *moby_damage_record(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 laser_redirect_ready(void *, void *, s32);
extern void refractor_power_beam(void *, f32);
extern void moby_set_triggered(void *, s32);

/* Copies a 16-byte vector as one quadword. */
static __inline__ void qcopy_0035A6E0(void *dest, void *src) { *(vu0_q *)dest = *(vu0_q *)src; }

/* Traces one segment of a laser beam (0 is the emitter's beam and 2 the relay's; 1 and 3 carry
   their continuations past the Refractor or a target). Clips it against the Refractor's sphere,
   then follows up to five collision hits: it passes through some mobys, lights receivers, ends
   on walls and relays, and hits what else it meets. skip_gadget leaves the sphere test out. */
void laser_l04_beam_trace(LaserHitMoby *moby, LaserEmitterVars *pvars, s32 beam_index, s32 skip_gadget)
{
    vu0_v4 original_end, direction, up, push, from, to, entry, exit, receiver_point;
    LaserDamageRecord damage;
    LaserBeamSegment *beam = &pvars->ent[beam_index];
    LaserBeamHitState *hit = &pvars->inf[beam_index];
    LaserCollHit *contact;
    s32 tries, ends_at_sphere, clip, continue_past, is_relay_beam;
    s32 damage_flags;
    LaserHitMoby *hit_moby, *carrier;
    LaserMobyDamageRecord *record;
    u8 *hit_pvars;
    u8 *hit_class;
    s32 redirect_index, trace_again;

    qcopy_0035A6E0(&original_end, &beam->b);
    vec_sub_ba(&direction, &beam->b, &beam->a);
    vec_set_length(&direction, &direction, 1.0f);
    damage_flags = 0x110001;
    if (beam_index == 2 || beam_index == 3) damage_flags += 0x100000;
    qzero(&up);
    up.z = 1.0f;
    vec3_cross(&push, &direction, &up);
    vec_scale(&push, &push, rand_range_signed(0.5f, 1.0f));
    if (level_current == 0x10) {
        damage_info_fill(&damage, moby, damage_flags, 50.0f, &push);
    } else {
        damage_info_fill(&damage, moby, damage_flags, 1.0f, &push);
    }
    damage.f18 = 9;
    damage.f1A = moby->fAA;
    if (pvars->f4 != 0) {
        if (beam_index == 2 || beam_index == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, pvars->f4);
        } else {
            pvars->f4->f34 &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby[0]);
    }
    ends_at_sphere = 0;
    camera_moby_collision_disable(0);
    clip = 0;
    hit->st = 0;
    laser_beam_switch_on(beam, hit);
    if (skip_gadget == 0) {
        switch (beam_index) {
        case 1:
        case 3:
            clip = refractor_clip_segment(beam, &beam->b, &entry, &exit);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = beam_index * 16 + 8;
                        refractor_set_incoming_beam(moby, beam_index, *(void **)((u8 *)laser_refractor_style_table + off), beam, &entry, -1);
                    }
                } else {
                    ends_at_sphere = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip = refractor_clip_segment(beam, &beam->b, &entry, &exit);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = beam_index * 16 + 8;
                        refractor_set_incoming_beam(moby, beam_index, *(void **)((u8 *)laser_refractor_style_table + off), beam, &entry, -1);
                    }
                    if (beam_index != 0) beam_index = 3; else beam_index = 1;
                    qcopy_0035A6E0(&pvars->ent[beam_index].a, &beam->a);
                    qcopy_0035A6E0(&beam->a, &exit);
                    qcopy_0035A6E0(&beam->b, &exit);
                    qcopy_0035A6E0(&pvars->ent[beam_index].b, &original_end);
                    laser_l04_beam_trace(moby, pvars, beam_index, 1);
                    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                    if (pvars->f4 != 0 && beam_index != 2 && beam_index != 3) {
                        pvars->f4->f34 |= 0x4000;
                    }
                    camera_moby_collision_restore(0);
                    return;
                }
                ends_at_sphere = 1;
                vec_scale(&beam->b, &direction, 0.01f);
                vec_add_ab(&beam->b, &beam->b, &entry);
                if (beam_index == 0) hit->st = 5; else hit->st = 6;
                if (clip & 2) skip_gadget = 1;
            }
            break;
        }
    }
    continue_past = 0;
    is_relay_beam = 0;
    if (beam_index == 2 || beam_index == 3) is_relay_beam = 1;
    qcopy_0035A6E0(&from, &beam->a);
    qcopy_0035A6E0(&to, &beam->b);
    for (tries = 0; tries < 5 && coll_line(&from, &to, 0, 0, &damage); tries++) {
        contact = &coll_hit_result;
        hit_moby = contact->tgt;
        if (hit_moby == 0 || hit_moby->fAA == 0x1B92) {
            qcopy_0035A6E0(&beam->b, &contact->pos);
            hit->st = 1;
            if (pvars->f4 != 0 && is_relay_beam) {
                if (pvars->f1C != 0) {
                    if (moby->fB0 != 0xFF) {
                        if (progress_flags[moby->fB0 + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->f34 != -1) {
                        if (D_001BBB18[pvars->f34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->f4);
            }
            break;
        }
        if (hit_moby->fAA == 0x192F || hit_moby->fAA == 0x1930 || hit_moby->fAA == 0x1A77) {
            qcopy_0035A6E0(&from, &contact->pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit_moby) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x1BA8) {
            LaserHitMoby *t1;
            t1 = 0;
            moby_set_triggered(hit_moby, 1);
            redirect_index = *(s32 *)contact->tgt->f68;
            if (redirect_index != -1) contact->tgt = (LaserHitMoby *)(moby_array + (redirect_index << 8));
            if ((pvars->f24 != -1 && (u8 *)contact->tgt == moby_array + (pvars->f24 << 8)) ||
                (pvars->f28 != -1 && (u8 *)contact->tgt == moby_array + (pvars->f28 << 8))) {
                t1 = coll_hit_result.tgt;
            }
            if (t1 == 0) {
                qcopy_0035A6E0(&from, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.tgt) == 0) break;
                continue;
            }
            laser_receiver_get_point(t1, &receiver_point);
            if (laser_path_reaches(beam, &receiver_point, &receiver_point)) {
                qcopy_0035A6E0(&beam->b, &receiver_point);
                pvars->f8 = t1;
                laser_receiver_set_lit(t1, moby, 1);
                hit->st = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t1) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x1860 || hit_moby->fAA == 0x1751) {
            LaserHitMoby *t2;
            s32 n2;
            t2 = 0;
            if (hit_moby->fAA == 0x1860) {
                carrier = moby->fB8;
                if (carrier != 0 && (n2 = *(s32 *)(carrier->f68 + 0x13C)) != -1 &&
                    vec_distance_squared(&carrier->pos, cuboid_table + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->tgt) == 0) break;
                    continue;
                }
                if (pvars->f30 != 0) {
                    t2 = pvars->f30;
                } else if ((pvars->f24 != -1 && (u8 *)coll_hit_result.tgt == moby_array + (pvars->f24 << 8)) ||
                           (pvars->f28 != -1 && (u8 *)coll_hit_result.tgt == moby_array + (pvars->f28 << 8))) {
                    t2 = coll_hit_result.tgt;
                }
            } else {
                hit_pvars = hit_moby->f68;
                n2 = *(s32 *)(hit_pvars + 0x13C);
                if (n2 != -1 && vec_distance_squared(&hit_moby->pos, cuboid_table + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->tgt) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((pvars->f24 != -1 && *(u8 **)(hit_pvars + 0x12C) == moby_array + (pvars->f24 << 8)) ||
                    (pvars->f28 != -1 && *(u8 **)(hit_pvars + 0x12C) == moby_array + (pvars->f28 << 8))) {
                    t2 = *(LaserHitMoby **)(hit_pvars + 0x12C);
                }
            }
            if (t2 == 0) {
                qcopy_0035A6E0(&from, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.tgt) == 0) break;
                continue;
            }
            laser_receiver_get_point(t2, &receiver_point);
            if (laser_path_reaches(beam, &receiver_point, &receiver_point)) {
                qcopy_0035A6E0(&beam->b, &receiver_point);
                pvars->f8 = t2;
                laser_receiver_set_lit(t2, moby, 1);
                hit->st = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t2) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x185F) {
            if (hit_moby != pvars->f4) {
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit_moby) == 0) break;
                if (beam_index == 0 || beam_index == 2) {
                    continue_past = 1;
                    qcopy_0035A6E0(&beam->b, &contact->pos);
                    break;
                }
            }
            if (pvars->f4 != 0 && (beam_index == 0 || beam_index == 1)) {
                hit->st = 4;
                qcopy_0035A6E0(&beam->b, &pvars->f4->pos);
                break;
            }
            qcopy_0035A6E0(&from, &coll_hit_result.pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.tgt) == 0) break;
            continue;
        }
        if (!(hit_moby->f34 & 0x4000)) {
            qcopy_0035A6E0(&beam->b, &contact->pos);
            hit->st = 1;
            if (pvars->f4 != 0 && is_relay_beam) {
                if (pvars->f1C != 0) {
                    if (moby->fB0 != 0xFF) {
                        if (progress_flags[moby->fB0 + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->f34 != -1) {
                        if (D_001BBB18[pvars->f34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->f4);
            }
            break;
        }
        if (hit_moby == hero.body_moby) {
            if (refractor_is_deployed()) {
                qcopy_0035A6E0(&from, &contact->pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->tgt) == 0) break;
                continue;
            }
            if (contact->tgt == hero.body_moby) {
                if (shield_charger_points_get() != 0.0f) {
                    if (beam_index == 0 || beam_index == 2) {
                        continue_past = 1;
                        qcopy_0035A6E0(&beam->b, &contact->pos);
                        break;
                    }
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->tgt) == 0) break;
                    continue;
                }
            }
        }
        if (beam_index == 0 || beam_index == 2) {
            continue_past = 1;
            qcopy_0035A6E0(&beam->b, &coll_hit_result.pos);
            break;
        }
        qcopy_0035A6E0(&from, &coll_hit_result.pos);
        if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.tgt) == 0) break;
        if (coll_hit_result.tgt == hero.body_moby) {
            if (hero.f1DC >= 2) continue;
        } else if (moby_is_class_500_to_540(coll_hit_result.tgt) != 0 || ((hit_class = coll_hit_result.tgt->f24) != 0 && hit_class[0x46] == 0x16)) {
            /* The same moby is only hit again after 50 frames. */
            if (coll_hit_result.tgt == hit->f8 && frame_counter - hit->fC < 50) continue;
        } else {
            record = moby_damage_record(coll_hit_result.tgt);
            if (record == 0) {
                if (coll_hit_result.tgt == hit->f8 && frame_counter - hit->fC < 50) continue;
            } else {
                if (record->f18 == moby && record->f1C < 0x31) continue;
            }
        }
        hit->f8 = coll_hit_result.tgt;
        hit->fC = frame_counter;
        class_sound_play(2, 0, coll_hit_result.tgt, 0x1937);
    }
    if (ends_at_sphere) {
        switch (beam_index) {
        case 1:
        case 3: {
            f32 a = vec3_dot(&direction, &beam->b);
            if (a < vec3_dot(&direction, &entry) + 0.01f) ends_at_sphere = 0;
            break;
        }
        case 0:
        case 2:
            if (hit->st != 5 && hit->st != 6) ends_at_sphere = 0;
            break;
        }
        if (ends_at_sphere != 0 && beam_index == 0) {
            if (laser_redirect_ready(moby, pvars, 1)) {
                if (level_current == 0x10) {
                    refractor_power_beam(moby, 50.0f);
                } else {
                    refractor_power_beam(moby, 2.0f);
                }
            }
        }
    }
    if (hit->st == 5 || hit->st == 6 || continue_past) {
        if ((clip & 2) || continue_past) {
            trace_again = 1;
            if (beam_index == 0) beam_index = 1; else beam_index = 3;
            vec_scale(&pvars->ent[beam_index], &direction, -0.01f);
            if (continue_past != 0 || coll_line(&beam->b, &exit, 0, hero_moby[0], 0) != 0) {
                LaserHitMoby *m = coll_hit_result.tgt;
                if (m == 0 || !((m->f34 & 0x4000) || m->fAA == 0x1BA8 || m->fAA == 0x1860 || m->fAA == 0x185F)) {
                    trace_again = 0;
                } else {
                    vec_add_ba(&pvars->ent[beam_index].a, &pvars->ent[beam_index].a, &beam->b);
                }
            } else {
                vec_add_ba(&pvars->ent[beam_index].a, &pvars->ent[beam_index].a, &exit);
            }
            if (trace_again) {
                qcopy_0035A6E0(&pvars->ent[beam_index].b, &original_end);
                laser_l04_beam_trace(moby, pvars, beam_index, skip_gadget);
            } else {
                qcopy_0035A6E0(&pvars->ent[beam_index].b, &pvars->ent[beam_index].a);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (pvars->f4 != 0 && beam_index != 2 && beam_index != 3) {
        pvars->f4->f34 |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L04_0035A6E0 */
