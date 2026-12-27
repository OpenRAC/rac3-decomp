#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/kerwan_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L16_00361998 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ s32 end_type;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ void *moby;
    /* 0x0C */ s32 unk_0C;
} LaserL16BeamTraceLaserBeamHitState;
typedef struct {
    s32 unk_00;
    LaserL16BeamTraceLaserHitMoby *relay;
    LaserL16BeamTraceLaserHitMoby *receiver2;
    u8 pad0C[0x10];
    s32 unk_1C;
    u8 pad20[4];
    s32 unk_24;
    s32 unk_28;
    u8 pad2C[4];
    LaserL16BeamTraceLaserHitMoby *receiver;
    s32 unk_34;
    u8 pad38[0x50 - 0x38];
    LaserL16BeamTraceLaserBeamSegment ent[4];
    LaserL16BeamTraceLaserBeamHitState inf[4];
} LaserEmitterVars;
extern struct CollResult coll_hit_result;
extern struct Hero hero;
extern s32 level_current;
extern s32 frame_counter;
extern u8 *cuboids;
extern u8 *moby_array;
extern void *hero_moby[];
extern u8 progress_flags[];
extern u8 D_001BBB18[];
extern u8 *laser_ignore_list[15] __attribute__((section(".sdata")));
__asm__(".extern D_L16_001E1B48, 4");
extern s32 laser_ignore_count;
__asm__(".extern D_L16_001DD748, 4");
extern LaserRefractorStyleRow laser_refractor_style_table[] __attribute__((section(".sdata")));
__asm__(".extern D_L16_001DD700, 4");

extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(void *, void *, void *);
extern void coll_ignore_list_restore(void *, void *);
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
extern s32 coll_line(void *, void *, void *, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 shield_charger_points_get_alt(void);
extern s32 moby_is_class_500_to_540(void *);
extern u8 *moby_damage_record(void *);
extern void class_sound_play(s32, s32, void *, s32);
extern s32 laser_redirect_ready(void *, void *, s32);
extern void refractor_power_beam(void *, f32);
extern void moby_set_triggered(void *, s32);
extern void laser_l16_beam_trace(LaserL16BeamTraceLaserHitMoby *, LaserEmitterVars *, s32, s32);


static __inline__ void vcopy_00361998(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Traces one of a laser emitter's four beam segments for this frame. The beam can be bent by the
   Refractor, passes through or around some mobys, lights receivers and damages others; bent or
   continued parts are traced by recursing into the next segment. */
void laser_l16_beam_trace(LaserL16BeamTraceLaserHitMoby *emitter, LaserEmitterVars *pvars, s32 segment, s32 refracted)
{
    vu0_v4 old_end, dir, v20, push, from, to, hit_point, exit_point, receiver_point;
    LaserDamageRecord damage;
    LaserL16BeamTraceLaserBeamSegment *beam = &pvars->ent[segment];
    LaserL16BeamTraceLaserBeamHitState *end = &pvars->inf[segment];
    s32 hits, blocked, clip_result, pass_on, d4;
    s32 col;
    struct CollResult *hit;
    LaserL16BeamTraceLaserHitMoby *hit_moby, *receiver, *o2;
    LaserL16BeamTraceLaserMobyDamageRecord *r2;
    struct LaserL16BeamTraceB68 *b68;
    s32 i2, f2;

    vcopy_00361998(&old_end, &beam->b);
    vec_sub_ba(&dir, &beam->b, &beam->a);
    vec_set_length(&dir, &dir, 1.0f);
    col = 0x110001;
    if (segment == 2 || segment == 3) col += 0x100000;
    qzero(&v20);
    v20.z = 1.0f;
    vec3_cross(&push, &dir, &v20);
    vec_scale(&push, &push, rand_range_signed(0.5f, 1.0f));
    if (level_current == 0x10) {
        damage_info_fill(&damage, emitter, col, 50.0f, &push);
    } else {
        damage_info_fill(&damage, emitter, col, 1.0f, &push);
    }
    damage.unk_18 = 9;
    damage.oclass = emitter->oclass;
    if (pvars->relay != 0) {
        if (segment == 2 || segment == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, pvars->relay);
        } else {
            pvars->relay->unk_34 &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby[0]);
    }
    blocked = 0;
    camera_moby_collision_disable(0);
    clip_result = 0;
    end->end_type = 0;
    laser_beam_switch_on(beam, end);
    if (refracted == 0) {
        switch (segment) {
        case 1:
        case 3:
            clip_result = refractor_clip_segment(beam, &beam->b, &hit_point, &exit_point);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    pvars->unk_00 = 1;
                    {
                        s32 off = segment * 16 + 8;
                        refractor_set_incoming_beam(emitter, segment, *(void **)((u8 *)laser_refractor_style_table + off), beam, &hit_point, -1);
                    }
                } else {
                    blocked = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip_result = refractor_clip_segment(beam, &beam->b, &hit_point, &exit_point);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    pvars->unk_00 = 1;
                    {
                        s32 off = segment * 16 + 8;
                        refractor_set_incoming_beam(emitter, segment, *(void **)((u8 *)laser_refractor_style_table + off), beam, &hit_point, -1);
                    }
                    if (segment != 0) segment = 3; else segment = 1;
                    vcopy_00361998(&pvars->ent[segment].a, &beam->a);
                    vcopy_00361998(&beam->a, &exit_point);
                    vcopy_00361998(&beam->b, &exit_point);
                    vcopy_00361998(&pvars->ent[segment].b, &old_end);
                    laser_l16_beam_trace(emitter, pvars, segment, 1);
                    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                    if (pvars->relay != 0 && segment != 2 && segment != 3) {
                        pvars->relay->unk_34 |= 0x4000;
                    }
                    camera_moby_collision_restore(0);
                    return;
                }
                blocked = 1;
                vec_scale(&beam->b, &dir, 0.01f);
                vec_add_ab(&beam->b, &beam->b, &hit_point);
                if (segment == 0) end->end_type = 5; else end->end_type = 6;
                if (clip_result & 2) refracted = 1;
            }
            break;
        }
    }
    d4 = 0;
    if (segment == 2 || segment == 3) d4 = 1;
    pass_on = 0;
    vcopy_00361998(&from, &beam->a);
    vcopy_00361998(&to, &beam->b);
    for (hits = 0; hits < 5 && coll_line(&from, &to, 0, 0, &damage); hits++) {
        hit = &coll_hit_result;
        hit_moby = (LaserL16BeamTraceLaserHitMoby *)hit->moby;
        if (hit_moby == 0 || hit_moby->oclass == 0x1B92) {
            vcopy_00361998(&beam->b, &hit->pos);
            end->end_type = 1;
            if (pvars->relay != 0 && d4) {
                if (pvars->unk_1C != 0) {
                    if (emitter->unk_B0 != 0xFF) {
                        if (progress_flags[emitter->unk_B0 + (level_current << 4)] & 0x80) break;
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
            vcopy_00361998(&from, &hit->pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit_moby) == 0) break;
            continue;
        }
        if (hit_moby->oclass == 0x1BA8) {
            receiver = 0;
            moby_set_triggered(hit_moby, 1);
            i2 = *(s32 *)((LaserL16BeamTraceLaserHitMoby *)hit->moby)->unk_68;
            if (i2 != -1) *(LaserL16BeamTraceLaserHitMoby **)&hit->moby = (LaserL16BeamTraceLaserHitMoby *)(moby_array + (i2 << 8));
            if ((pvars->unk_24 != -1 && (u8 *)hit->moby == moby_array + (pvars->unk_24 << 8)) ||
                (pvars->unk_28 != -1 && (u8 *)hit->moby == moby_array + (pvars->unk_28 << 8))) {
                receiver = (LaserL16BeamTraceLaserHitMoby *)coll_hit_result.moby;
            }
            if (receiver == 0) {
                vcopy_00361998(&from, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(receiver, &receiver_point);
            if (laser_path_reaches(beam, &receiver_point, &receiver_point)) {
                vcopy_00361998(&beam->b, &receiver_point);
                pvars->receiver2 = receiver;
                laser_receiver_set_lit(receiver, emitter, 1);
                end->end_type = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, receiver) == 0) break;
            continue;
        }
        if (hit_moby->oclass == 0x1860 || hit_moby->oclass == 0x1751) {
            receiver = 0;
            if (hit_moby->oclass == 0x1860) {
                LaserL16BeamTraceLaserHitMoby *o = emitter->unk_B8;
                if (o != 0) {
                    s32 j = ((LaserL16BeamTraceLaserHitMobyUnk68 *)o->unk_68)->unk_13C;
                    if (j != -1) {
                        if (vec_distance_squared(&o->pos, cuboids + (j << 7) + 0x30) > 1.6899998f) {
                            vcopy_00361998(&from, &hit->pos);
                            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                            continue;
                        }
                    }
                }
                if (pvars->receiver != 0) {
                    receiver = pvars->receiver;
                } else if ((pvars->unk_24 != -1 && (u8 *)coll_hit_result.moby == moby_array + (pvars->unk_24 << 8)) ||
                           (pvars->unk_28 != -1 && (u8 *)coll_hit_result.moby == moby_array + (pvars->unk_28 << 8))) {
                    receiver = (LaserL16BeamTraceLaserHitMoby *)coll_hit_result.moby;
                }
            } else {
                s32 j;
                b68 = hit_moby->unk_68;
                j = b68->unk_13C;
                if (j != -1) {
                    if (vec_distance_squared(&hit_moby->pos, cuboids + (j << 7) + 0x30) > 1.6899998f) {
                            vcopy_00361998(&from, &hit->pos);
                            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                            continue;
                        }
                }
                receiver = 0;
                if ((pvars->unk_24 != -1 && b68->unk_12C == moby_array + (pvars->unk_24 << 8)) ||
                    (pvars->unk_28 != -1 && b68->unk_12C == moby_array + (pvars->unk_28 << 8))) {
                    receiver = b68->unk_12C;
                }
            }
            if (receiver == 0) {
                vcopy_00361998(&from, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(receiver, &receiver_point);
            if (laser_path_reaches(beam, &receiver_point, &receiver_point)) {
                vcopy_00361998(&beam->b, &receiver_point);
                pvars->receiver2 = receiver;
                laser_receiver_set_lit(receiver, emitter, 1);
                end->end_type = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, receiver) == 0) break;
            continue;
        }
        if (hit_moby->oclass == 0x185F) {
            if (hit_moby != pvars->relay) {
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit_moby) == 0) break;
                if (segment == 0 || segment == 2) {
                    pass_on = 1;
                    vcopy_00361998(&beam->b, &hit->pos);
                    break;
                }
            }
            if (pvars->relay != 0 && (segment == 0 || segment == 1)) {
                end->end_type = 4;
                vcopy_00361998(&beam->b, &pvars->relay->pos);
                break;
            }
            vcopy_00361998(&from, &coll_hit_result.pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
            continue;
        }
        if (!(hit_moby->unk_34 & 0x4000)) {
            vcopy_00361998(&beam->b, &hit->pos);
            end->end_type = 1;
            if (pvars->relay != 0 && d4) {
                if (pvars->unk_1C != 0) {
                    if (emitter->unk_B0 != 0xFF) {
                        if (progress_flags[emitter->unk_B0 + (level_current << 4)] & 0x80) break;
                    }
                    if (pvars->unk_34 != -1) {
                        if (D_001BBB18[pvars->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(pvars->relay);
            }
            break;
        }
        if (hit_moby == (LaserL16BeamTraceLaserHitMoby *)hero.body_moby) {
            if (refractor_is_deployed()) {
                vcopy_00361998(&from, &hit->pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                continue;
            }
            if ((LaserL16BeamTraceLaserHitMoby *)hit->moby == (LaserL16BeamTraceLaserHitMoby *)hero.body_moby && shield_charger_points_get_alt() != 0.0f) {
                if (segment == 0 || segment == 2) {
                    pass_on = 1;
                    vcopy_00361998(&beam->b, &hit->pos);
                    break;
                }
                vcopy_00361998(&from, &hit->pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hit->moby) == 0) break;
                continue;
            }
        }
        if (segment == 0 || segment == 2) {
            pass_on = 1;
            vcopy_00361998(&beam->b, &coll_hit_result.pos);
            break;
        }
        vcopy_00361998(&from, &coll_hit_result.pos);
        if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
        if ((LaserL16BeamTraceLaserHitMoby *)coll_hit_result.moby == (LaserL16BeamTraceLaserHitMoby *)hero.body_moby) {
            if (hero.invulnerable_frames >= 2) continue;
        } else if (moby_is_class_500_to_540(coll_hit_result.moby) != 0 ||
                   ((o2 = ((LaserL16BeamTraceLaserHitMoby *)coll_hit_result.moby)->unk_24) != 0 && o2->unk_46 == 0x16)) {
            if (coll_hit_result.moby == end->moby && frame_counter - end->unk_0C < 50) continue;
        } else {
            r2 = (LaserL16BeamTraceLaserMobyDamageRecord *)moby_damage_record(coll_hit_result.moby);
            if (r2 == 0) {
                if (coll_hit_result.moby == end->moby && frame_counter - end->unk_0C < 50) continue;
            } else {
                if (r2->unk_18 == emitter && r2->unk_1C < 0x31) continue;
            }
        }
        end->moby = coll_hit_result.moby;
        end->unk_0C = frame_counter;
        class_sound_play(2, 0, coll_hit_result.moby, 0x1937);
    }
    if (blocked) {
        switch (segment) {
        case 1:
        case 3: {
            f32 a = vec3_dot(&dir, &beam->b);
            if (a < vec3_dot(&dir, &hit_point) + 0.01f) blocked = 0;
            break;
        }
        case 0:
        case 2:
            if (end->end_type != 5 && end->end_type != 6) blocked = 0;
            break;
        }
        if (blocked != 0 && segment == 0) {
            if (laser_redirect_ready(emitter, pvars, 1)) {
                if (level_current == 0x10) {
                    refractor_power_beam(emitter, 50.0f);
                } else {
                    refractor_power_beam(emitter, 2.0f);
                }
            }
        }
    }
    if (end->end_type == 5 || end->end_type == 6 || pass_on) {
        if ((clip_result & 2) || pass_on) {
            f2 = 1;
            if (segment == 0) segment = 1; else segment = 3;
            vec_scale(&pvars->ent[segment], &dir, -0.01f);
            if (pass_on != 0 || coll_line(&beam->b, &exit_point, 0, hero_moby[0], 0) != 0) {
                LaserL16BeamTraceLaserHitMoby *t = (LaserL16BeamTraceLaserHitMoby *)coll_hit_result.moby;
                if (t == 0 || !((t->unk_34 & 0x4000) || t->oclass == 0x1BA8 || t->oclass == 0x1860 || t->oclass == 0x185F)) {
                    f2 = 0;
                } else {
                    vec_add_ba(&pvars->ent[segment].a, &pvars->ent[segment].a, &beam->b);
                }
            } else {
                vec_add_ba(&pvars->ent[segment].a, &pvars->ent[segment].a, &exit_point);
            }
            if (f2) {
                vcopy_00361998(&pvars->ent[segment].b, &old_end);
                laser_l16_beam_trace(emitter, pvars, segment, refracted);
            } else {
                vcopy_00361998(&pvars->ent[segment].b, &pvars->ent[segment].a);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (pvars->relay != 0 && segment != 2 && segment != 3) {
        pvars->relay->unk_34 |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L16_00361998 */
