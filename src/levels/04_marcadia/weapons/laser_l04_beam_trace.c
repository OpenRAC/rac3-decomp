#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/marcadia_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L04_0035A6E0 */
#include "vu0.h"


extern struct CollResult coll_hit_result;
extern struct Hero hero;
extern s32 level_current;
extern s32 frame_counter;
extern u8 *cuboid_table;
extern u8 *moby_array;
extern struct Moby *hero_moby[];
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
extern struct DamageRecord *moby_damage_record(void *);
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
void laser_l04_beam_trace(struct Moby *moby, LaserL22BeamTraceLaserEmitterVars *pvars, s32 beam_index, s32 skip_gadget)
{
    vu0_v4 original_end, direction, up, push, from, to, entry, exit, receiver_point;
    LaserDamageRecord damage;
    LaserL16BeamTraceLaserBeamSegment *beam = &pvars->ent[beam_index];
    LaserL22BeamTraceLaserBeamHitState *hit = &pvars->inf[beam_index];
    struct CollResult *contact;
    s32 tries, ends_at_sphere, clip, continue_past, is_relay_beam;
    s32 damage_flags;
    struct Moby *hit_moby, *carrier;
    struct DamageRecord *record;
    struct LaserL04BeamTraceHitPvars *hit_pvars;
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
    damage.unk_18 = 9;
    damage.oclass = moby->oclass;
    if (pvars->relay != 0) {
        if (beam_index == 2 || beam_index == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, pvars->relay);
        } else {
            pvars->relay->mode_flags &= 0xBFFF;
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
                    pvars->unk_00 = 1;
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
                    pvars->unk_00 = 1;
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
                    if (pvars->relay != 0 && beam_index != 2 && beam_index != 3) {
                        pvars->relay->mode_flags |= 0x4000;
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
        hit_moby = contact->moby;
        if (hit_moby == 0 || hit_moby->oclass == 0x1B92) {
            qcopy_0035A6E0(&beam->b, &contact->pos);
            hit->st = 1;
            if (pvars->relay != 0 && is_relay_beam) {
                if (pvars->unk_1C != 0) {
                    if (moby->mission != 0xFF) {
                        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->unk_34 != -1) {
                        if (D_001BBB18[pvars->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->relay);
            }
            break;
        }
        if (hit_moby->oclass == 0x192F || hit_moby->oclass == 0x1930 || hit_moby->oclass == 0x1A77) {
            qcopy_0035A6E0(&from, &contact->pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit_moby) == 0) break;
            continue;
        }
        if (hit_moby->oclass == 0x1BA8) {
            struct Moby *t1;
            t1 = 0;
            moby_set_triggered(hit_moby, 1);
            redirect_index = *(s32 *)contact->moby->pvar;
            if (redirect_index != -1) contact->moby = (struct Moby *)(moby_array + (redirect_index << 8));
            if ((pvars->moby_index != -1 && (u8 *)contact->moby == moby_array + (pvars->moby_index << 8)) ||
                (pvars->moby_index2 != -1 && (u8 *)contact->moby == moby_array + (pvars->moby_index2 << 8))) {
                t1 = coll_hit_result.moby;
            }
            if (t1 == 0) {
                qcopy_0035A6E0(&from, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(t1, &receiver_point);
            if (laser_path_reaches(beam, &receiver_point, &receiver_point)) {
                qcopy_0035A6E0(&beam->b, &receiver_point);
                pvars->target = t1;
                laser_receiver_set_lit(t1, moby, 1);
                hit->st = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t1) == 0) break;
            continue;
        }
        if (hit_moby->oclass == 0x1860 || hit_moby->oclass == 0x1751) {
            struct Moby *t2;
            s32 n2;
            t2 = 0;
            if (hit_moby->oclass == 0x1860) {
                carrier = moby->parent;
                if (carrier != 0 && (n2 = ((LaserRecordSettings *)carrier->pvar)->cuboid) != -1 &&
                    vec_distance_squared(&carrier->position, cuboid_table + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->moby) == 0) break;
                    continue;
                }
                if (pvars->tgt != 0) {
                    t2 = pvars->tgt;
                } else if ((pvars->moby_index != -1 && (u8 *)coll_hit_result.moby == moby_array + (pvars->moby_index << 8)) ||
                           (pvars->moby_index2 != -1 && coll_hit_result.moby == moby_array + (pvars->moby_index2 << 8))) {
                    t2 = coll_hit_result.moby;
                }
            } else {
                hit_pvars = hit_moby->pvar;
                n2 = hit_pvars->unk_13C;
                if (n2 != -1 && vec_distance_squared(&hit_moby->position, cuboid_table + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->moby) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((pvars->moby_index != -1 && hit_pvars->tgt == moby_array + (pvars->moby_index << 8)) ||
                    (pvars->moby_index2 != -1 && hit_pvars->tgt == moby_array + (pvars->moby_index2 << 8))) {
                    t2 = hit_pvars->tgt;
                }
            }
            if (t2 == 0) {
                qcopy_0035A6E0(&from, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(t2, &receiver_point);
            if (laser_path_reaches(beam, &receiver_point, &receiver_point)) {
                qcopy_0035A6E0(&beam->b, &receiver_point);
                pvars->target = t2;
                laser_receiver_set_lit(t2, moby, 1);
                hit->st = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t2) == 0) break;
            continue;
        }
        if (hit_moby->oclass == 0x185F) {
            if (hit_moby != pvars->relay) {
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit_moby) == 0) break;
                if (beam_index == 0 || beam_index == 2) {
                    continue_past = 1;
                    qcopy_0035A6E0(&beam->b, &contact->pos);
                    break;
                }
            }
            if (pvars->relay != 0 && (beam_index == 0 || beam_index == 1)) {
                hit->st = 4;
                qcopy_0035A6E0(&beam->b, &pvars->relay->position);
                break;
            }
            qcopy_0035A6E0(&from, &coll_hit_result.pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
            continue;
        }
        if (!(hit_moby->mode_flags & 0x4000)) {
            qcopy_0035A6E0(&beam->b, &contact->pos);
            hit->st = 1;
            if (pvars->relay != 0 && is_relay_beam) {
                if (pvars->unk_1C != 0) {
                    if (moby->mission != 0xFF) {
                        if (progress_flags[moby->mission + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->unk_34 != -1) {
                        if (D_001BBB18[pvars->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->relay);
            }
            break;
        }
        if (hit_moby == hero.body_moby) {
            if (refractor_is_deployed()) {
                qcopy_0035A6E0(&from, &contact->pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->moby) == 0) break;
                continue;
            }
            if (contact->moby == hero.body_moby) {
                if (shield_charger_points_get() != 0.0f) {
                    if (beam_index == 0 || beam_index == 2) {
                        continue_past = 1;
                        qcopy_0035A6E0(&beam->b, &contact->pos);
                        break;
                    }
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, contact->moby) == 0) break;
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
        if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
        if (coll_hit_result.moby == hero.body_moby) {
            if (hero.invulnerable_frames >= 2) continue;
        } else if (moby_is_class_500_to_540(coll_hit_result.moby) != 0 || ((hit_class = (u8 *)coll_hit_result.moby->pclass) != 0 && hit_class[0x46] == 0x16)) {
            /* The same moby is only hit again after 50 frames. */
            if (coll_hit_result.moby == hit->moby && frame_counter - hit->time < 50) continue;
        } else {
            record = moby_damage_record(coll_hit_result.moby);
            if (record == 0) {
                if (coll_hit_result.moby == hit->moby && frame_counter - hit->time < 50) continue;
            } else {
                if (record->attacker == moby && record->attacker_frames < 0x31) continue;
            }
        }
        hit->moby = coll_hit_result.moby;
        hit->time = frame_counter;
        class_sound_play(2, 0, coll_hit_result.moby, 0x1937);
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
                struct Moby *m = coll_hit_result.moby;
                if (m == 0 || !((m->mode_flags & 0x4000) || m->oclass == 0x1BA8 || m->oclass == 0x1860 || m->oclass == 0x185F)) {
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
    if (pvars->relay != 0 && beam_index != 2 && beam_index != 3) {
        pvars->relay->mode_flags |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L04_0035A6E0 */
