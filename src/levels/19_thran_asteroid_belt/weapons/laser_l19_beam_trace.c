#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "structs/hero.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L19_0035A178 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ vu0_v4 start;
    /* 0x10 */ vu0_v4 end;
    /* 0x20 */ vu0_v4 c;
} LaserL19BeamTraceLaserBeamSegment;
typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ void *last_hit;
    /* 0x0C */ s32 last_hit_frame;
} LaserL19BeamTraceLaserBeamHitState;
typedef struct {
    s32 unk_00;
    struct Moby *relay;
    struct Moby *receiver;
    u8 pad0C[0x10];
    s32 unk_1C;
    u8 pad20[4];
    s32 moby_index;
    s32 moby_index2;
    u8 pad2C[4];
    struct Moby *tgt;
    s32 unk_34;
    u8 pad38[0x50 - 0x38];
    LaserL19BeamTraceLaserBeamSegment beams[4];
    LaserL19BeamTraceLaserBeamHitState beam_info[4];
} LaserEmitterVars;

extern struct CollResult coll_hit_result;
extern struct Hero hero;
extern s32 level_current;
extern s32 frame_counter;
extern u8 *cuboids;
extern u8 *moby_array;
extern struct Moby *hero_moby[];
extern u8 progress_flags[];
extern u8 D_001BBB18[];
__asm__(".extern D_L19_001E1208, 4");
extern u8 *laser_ignore_list[] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DD880, 4");
extern s32 laser_ignore_count;
__asm__(".extern D_L19_001DD838, 4");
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


/* Copies a quadword (16 bytes) from src to d. */
static __inline__ void qcopy_0035A178(void *dest, void *src) { *(vu0_q *)dest = *(vu0_q *)src; }

/* Traces beam k of a laser emitter for this frame: clips it against the Refractor's sphere and
   follows it through collision hits, lighting laser receivers, shutting off relays, passing
   through some targets and hurting others. When the beam goes on past a hit, it traces the next
   segment by calling itself. */
void laser_l19_beam_trace(struct Moby *emitter, LaserEmitterVars *pvars, s32 beam, s32 skip_refractor)
{
    vu0_v4 old_end, direction, up, push, v40, v50, hit_point, exit_point, receiver_point;
    LaserDamageRecord damage;
    LaserL19BeamTraceLaserBeamSegment *segment = &pvars->beams[beam];
    LaserL19BeamTraceLaserBeamHitState *info = &pvars->beam_info[beam];
    struct CollResult *hit;
    s32 tries, clipped, clip, continue_past, far_beam;
    s32 flags;
    struct Moby *target, *owner;
    struct DamageRecord *record;
    struct LaserL19BeamTraceB68 *b68;
    u8 *u2;
    s32 linked, trace_on;

    qcopy_0035A178(&old_end, &segment->end);
    vec_sub_ba(&direction, &segment->end, &segment->start);
    vec_set_length(&direction, &direction, 1.0f);
    flags = 0x110001;
    if (beam == 2 || beam == 3) flags += 0x100000;
    qzero(&up);
    up.z = 1.0f;
    vec3_cross(&push, &direction, &up);
    vec_scale(&push, &push, rand_range_signed(0.5f, 1.0f));
    if (level_current == 0x10) {
        damage_info_fill(&damage, emitter, flags, 50.0f, &push);
    } else {
        damage_info_fill(&damage, emitter, flags, 1.0f, &push);
    }
    damage.unk_18 = 9;
    damage.oclass = emitter->oclass;
    if (pvars->relay != 0) {
        if (beam == 2 || beam == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, pvars->relay);
        } else {
            pvars->relay->mode_flags &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby[0]);
    }
    clipped = 0;
    camera_moby_collision_disable(0);
    clip = 0;
    info->state = 0;
    laser_beam_switch_on(segment, info);
    if (skip_refractor == 0) {
        switch (beam) {
        case 1:
        case 3:
            clip = refractor_clip_segment(segment, &segment->end, &hit_point, &exit_point);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->unk_00 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        refractor_set_incoming_beam(emitter, beam, *(void **)((u8 *)laser_refractor_style_table + off), segment, &hit_point, -1);
                    }
                } else {
                    clipped = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip = refractor_clip_segment(segment, &segment->end, &hit_point, &exit_point);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->unk_00 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        refractor_set_incoming_beam(emitter, beam, *(void **)((u8 *)laser_refractor_style_table + off), segment, &hit_point, -1);
                    }
                    if (beam != 0) beam = 3; else beam = 1;
                    qcopy_0035A178(&pvars->beams[beam].start, &segment->start);
                    qcopy_0035A178(&segment->start, &exit_point);
                    qcopy_0035A178(&segment->end, &exit_point);
                    qcopy_0035A178(&pvars->beams[beam].end, &old_end);
                    laser_l19_beam_trace(emitter, pvars, beam, 1);
                    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                    if (pvars->relay != 0 && beam != 2 && beam != 3) {
                        pvars->relay->mode_flags |= 0x4000;
                    }
                    camera_moby_collision_restore(0);
                    return;
                }
                clipped = 1;
                vec_scale(&segment->end, &direction, 0.01f);
                vec_add_ab(&segment->end, &segment->end, &hit_point);
                if (beam == 0) info->state = 5; else info->state = 6;
                if (clip & 2) skip_refractor = 1;
            }
            break;
        }
    }
    continue_past = 0;
    far_beam = 0;
    if (beam == 2 || beam == 3) far_beam = 1;
    qcopy_0035A178(&v40, &segment->start);
    qcopy_0035A178(&v50, &segment->end);
    for (tries = 0; tries < 5 && coll_line(&v40, &v50, 0, 0, &damage); tries++) {
        hit = &coll_hit_result;
        target = hit->moby;
        if (target == 0 || target->oclass == 0x1B92) {
            qcopy_0035A178(&segment->end, &hit->pos);
            info->state = 1;
            if (pvars->relay != 0 && far_beam) {
                if (pvars->unk_1C != 0) {
                    if (emitter->mission != 0xFF) {
                        if (progress_flags[emitter->mission + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->unk_34 != -1) {
                        if (D_001BBB18[pvars->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->relay);
            }
            break;
        }
        if (target->oclass == 0x192F || target->oclass == 0x1930 || target->oclass == 0x1A77) {
            qcopy_0035A178(&v40, &hit->pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, target) == 0) break;
            continue;
        }
        if (target->oclass == 0x1BA8) {
            struct Moby *t1;
            t1 = 0;
            moby_set_triggered(target, 1);
            linked = *(s32 *)hit->moby->pvar;
            if (linked != -1) hit->moby = (struct Moby *)(moby_array + (linked << 8));
            if ((pvars->moby_index != -1 && (u8 *)hit->moby == moby_array + (pvars->moby_index << 8)) ||
                (pvars->moby_index2 != -1 && (u8 *)hit->moby == moby_array + (pvars->moby_index2 << 8))) {
                t1 = coll_hit_result.moby;
            }
            if (t1 == 0) {
                qcopy_0035A178(&v40, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(t1, &receiver_point);
            if (laser_path_reaches(segment, &receiver_point, &receiver_point)) {
                qcopy_0035A178(&segment->end, &receiver_point);
                pvars->receiver = t1;
                laser_receiver_set_lit(t1, emitter, 1);
                info->state = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t1) == 0) break;
            continue;
        }
        if (target->oclass == 0x1860 || target->oclass == 0x1751) {
            struct Moby *t2;
            s32 cuboid;
            t2 = 0;
            if (target->oclass == 0x1860) {
                owner = emitter->parent;
                if (owner != 0 && (cuboid = ((LaserRecordSettings *)owner->pvar)->cuboid) != -1 &&
                    vec_distance_squared(&owner->position, cuboids + (cuboid << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A178(&v40, &hit->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                    continue;
                }
                if (pvars->tgt != 0) {
                    t2 = pvars->tgt;
                } else if ((pvars->moby_index != -1 && (u8 *)coll_hit_result.moby == moby_array + (pvars->moby_index << 8)) ||
                           (pvars->moby_index2 != -1 && coll_hit_result.moby == moby_array + (pvars->moby_index2 << 8))) {
                    t2 = coll_hit_result.moby;
                }
            } else {
                b68 = target->pvar;
                cuboid = b68->cuboid;
                if (cuboid != -1 && vec_distance_squared(&target->position, cuboids + (cuboid << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A178(&v40, &hit->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((pvars->moby_index != -1 && b68->tgt == moby_array + (pvars->moby_index << 8)) ||
                    (pvars->moby_index2 != -1 && b68->tgt == moby_array + (pvars->moby_index2 << 8))) {
                    t2 = b68->tgt;
                }
            }
            if (t2 == 0) {
                qcopy_0035A178(&v40, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(t2, &receiver_point);
            if (laser_path_reaches(segment, &receiver_point, &receiver_point)) {
                qcopy_0035A178(&segment->end, &receiver_point);
                pvars->receiver = t2;
                laser_receiver_set_lit(t2, emitter, 1);
                info->state = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t2) == 0) break;
            continue;
        }
        if (target->oclass == 0x185F) {
            if (target != pvars->relay) {
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, target) == 0) break;
                if (beam == 0 || beam == 2) {
                    continue_past = 1;
                    qcopy_0035A178(&segment->end, &hit->pos);
                    break;
                }
            }
            if (pvars->relay != 0 && (beam == 0 || beam == 1)) {
                info->state = 4;
                qcopy_0035A178(&segment->end, &pvars->relay->position);
                break;
            }
            qcopy_0035A178(&v40, &coll_hit_result.pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
            continue;
        }
        if (!(target->mode_flags & 0x4000)) {
            qcopy_0035A178(&segment->end, &hit->pos);
            info->state = 1;
            if (pvars->relay != 0 && far_beam) {
                if (pvars->unk_1C != 0) {
                    if (emitter->mission != 0xFF) {
                        if (progress_flags[emitter->mission + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->unk_34 != -1) {
                        if (D_001BBB18[pvars->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->relay);
            }
            break;
        }
        if (target == hero.body_moby) {
            if (refractor_is_deployed()) {
                qcopy_0035A178(&v40, &hit->pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                continue;
            }
            if (hit->moby == hero.body_moby) {
                if (shield_charger_points_get() != 0.0f) {
                    if (beam == 0 || beam == 2) {
                        continue_past = 1;
                        qcopy_0035A178(&segment->end, &hit->pos);
                        break;
                    }
                    qcopy_0035A178(&v40, &hit->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                    continue;
                }
            }
        }
        if (beam == 0 || beam == 2) {
            continue_past = 1;
            qcopy_0035A178(&segment->end, &coll_hit_result.pos);
            break;
        }
        qcopy_0035A178(&v40, &coll_hit_result.pos);
        if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
        if (coll_hit_result.moby == hero.body_moby) {
            if (hero.invulnerable_frames >= 2) continue;
        } else if (moby_is_class_500_to_540(coll_hit_result.moby) != 0 || ((u2 = (u8 *)coll_hit_result.moby->pclass) != 0 && u2[0x46] == 0x16)) {
            if (coll_hit_result.moby == info->last_hit && frame_counter - info->last_hit_frame < 50) continue;
        } else {
            record = moby_damage_record(coll_hit_result.moby);
            if (record == 0) {
                if (coll_hit_result.moby == info->last_hit && frame_counter - info->last_hit_frame < 50) continue;
            } else {
                if (record->attacker == emitter && record->attacker_frames < 0x31) continue;
            }
        }
        info->last_hit = coll_hit_result.moby;
        info->last_hit_frame = frame_counter;
        class_sound_play(2, 0, coll_hit_result.moby, 0x1937);
    }
    if (clipped) {
        switch (beam) {
        case 1:
        case 3: {
            f32 a = vec3_dot(&direction, &segment->end);
            if (a < vec3_dot(&direction, &hit_point) + 0.01f) clipped = 0;
            break;
        }
        case 0:
        case 2:
            if (info->state != 5 && info->state != 6) clipped = 0;
            break;
        }
        if (clipped != 0 && beam == 0) {
            if (laser_redirect_ready(emitter, pvars, 1)) {
                if (level_current == 0x10) {
                    refractor_power_beam(emitter, 50.0f);
                } else {
                    refractor_power_beam(emitter, 2.0f);
                }
            }
        }
    }
    if (info->state == 5 || info->state == 6 || continue_past) {
        if ((clip & 2) || continue_past) {
            trace_on = 1;
            if (beam == 0) beam = 1; else beam = 3;
            vec_scale(&pvars->beams[beam], &direction, -0.01f);
            if (continue_past != 0 || coll_line(&segment->end, &exit_point, 0, hero_moby[0], 0) != 0) {
                struct Moby *m = coll_hit_result.moby;
                if (m == 0 || !((m->mode_flags & 0x4000) || m->oclass == 0x1BA8 || m->oclass == 0x1860 || m->oclass == 0x185F)) {
                    trace_on = 0;
                } else {
                    vec_add_ba(&pvars->beams[beam].start, &pvars->beams[beam].start, &segment->end);
                }
            } else {
                vec_add_ba(&pvars->beams[beam].start, &pvars->beams[beam].start, &exit_point);
            }
            if (trace_on) {
                qcopy_0035A178(&pvars->beams[beam].end, &old_end);
                laser_l19_beam_trace(emitter, pvars, beam, skip_refractor);
            } else {
                qcopy_0035A178(&pvars->beams[beam].end, &pvars->beams[beam].start);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (pvars->relay != 0 && beam != 2 && beam != 3) {
        pvars->relay->mode_flags |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L19_0035A178 */
