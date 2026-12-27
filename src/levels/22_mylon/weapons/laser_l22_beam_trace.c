#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/mylon_records.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L22_00351D20 */
#include "vu0.h"


extern struct CollResult coll_hit_result;
extern struct Hero hero;
extern s32 level_current;
extern s32 level_frame_count;
extern u8 *level_cuboids_mylon;
extern u8 *moby_array;
extern struct Moby *hero_moby[];
extern u8 progress_flags[];
extern u8 D_001BBB18[];
__asm__(".extern D_L22_001E1810, 4");
extern u8 *laser_ignore_list[] __attribute__((section(".sdata")));
__asm__(".extern D_L22_001DD408, 4");
extern s32 laser_ignore_count;
__asm__(".extern D_L22_001DD3C0, 4");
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
extern f32 shield_charger_points_get_alt(void);
extern s32 moby_is_class_500_to_540(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 laser_redirect_ready(void *, void *, s32);
extern void refractor_power_beam(void *, f32);
extern void moby_set_triggered(void *, s32);


static __inline__ void qcopy_00351D20(void *d, void *src) { *(vu0_q *)d = *(vu0_q *)src; }

/* Traces laser beam k of an emitter from its start point, following hits: it passes through some
   mobys, lights receivers, is redirected by others and stops at walls. It records the end point
   and hit kind, and recurses for the reflected beam. */
void laser_l22_beam_trace(struct Moby *emitter, LaserL22BeamTraceLaserEmitterVars *beams, s32 beam, s32 reflected)
{
    vu0_v4 v00, v10, v20, v30, v40, v50, v60, v70, v80;
    LaserDamageRecord g90;
    LaserL16BeamTraceLaserBeamSegment *segment = &beams->ent[beam];
    LaserL22BeamTraceLaserBeamHitState *beam_info = &beams->inf[beam];
    struct CollResult *h;
    s32 cnt, redirect, clip_result, blocked, d4;
    s32 hit_flags;
    struct Moby *hp, *o2;
    struct DamageRecord *r2;
    struct LaserL22BeamTraceB68 *b68;
    u8 *u2;
    s32 i2, f2;

    qcopy_00351D20(&v00, &segment->b);
    vec_sub_ba(&v10, &segment->b, &segment->a);
    vec_set_length(&v10, &v10, 1.0f);
    hit_flags = 0x110001;
    if (beam == 2 || beam == 3) hit_flags += 0x100000;
    qzero(&v20);
    v20.z = 1.0f;
    vec3_cross(&v30, &v10, &v20);
    vec_scale(&v30, &v30, rand_range_signed(0.5f, 1.0f));
    if (level_current == 0x10) {
        damage_info_fill(&g90, emitter, hit_flags, 50.0f, &v30);
    } else {
        damage_info_fill(&g90, emitter, hit_flags, 1.0f, &v30);
    }
    g90.unk_18 = 9;
    g90.oclass = emitter->oclass;
    if (beams->relay != 0) {
        if (beam == 2 || beam == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, beams->relay);
        } else {
            beams->relay->mode_flags &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby[0]);
    }
    redirect = 0;
    camera_moby_collision_disable(0);
    clip_result = 0;
    beam_info->st = 0;
    laser_beam_switch_on(segment, beam_info);
    if (reflected == 0) {
        switch (beam) {
        case 1:
        case 3:
            clip_result = refractor_clip_segment(segment, &segment->b, &v60, &v70);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    beams->unk_00 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        refractor_set_incoming_beam(emitter, beam, *(void **)((u8 *)laser_refractor_style_table + off), segment, &v60, -1);
                    }
                } else {
                    redirect = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip_result = refractor_clip_segment(segment, &segment->b, &v60, &v70);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    beams->unk_00 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        refractor_set_incoming_beam(emitter, beam, *(void **)((u8 *)laser_refractor_style_table + off), segment, &v60, -1);
                    }
                    if (beam != 0) beam = 3; else beam = 1;
                    qcopy_00351D20(&beams->ent[beam].a, &segment->a);
                    qcopy_00351D20(&segment->a, &v70);
                    qcopy_00351D20(&segment->b, &v70);
                    qcopy_00351D20(&beams->ent[beam].b, &v00);
                    laser_l22_beam_trace(emitter, beams, beam, 1);
                    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                    if (beams->relay != 0 && beam != 2 && beam != 3) {
                        beams->relay->mode_flags |= 0x4000;
                    }
                    camera_moby_collision_restore(0);
                    return;
                }
                redirect = 1;
                vec_scale(&segment->b, &v10, 0.01f);
                vec_add_ab(&segment->b, &segment->b, &v60);
                if (beam == 0) beam_info->st = 5; else beam_info->st = 6;
                if (clip_result & 2) reflected = 1;
            }
            break;
        }
    }
    blocked = 0;
    d4 = 0;
    if (beam == 2 || beam == 3) d4 = 1;
    qcopy_00351D20(&v40, &segment->a);
    qcopy_00351D20(&v50, &segment->b);
    for (cnt = 0; cnt < 5 && coll_line(&v40, &v50, 0, 0, &g90); cnt++) {
        h = &coll_hit_result;
        hp = h->moby;
        if (hp == 0 || hp->oclass == 0x1B92) {
            qcopy_00351D20(&segment->b, &h->pos);
            beam_info->st = 1;
            if (beams->relay != 0 && d4) {
                if (beams->unk_1C != 0) {
                    if (emitter->mission != 0xFF) {
                        if (progress_flags[emitter->mission + (level_current << 4)] & 0x80) break;
                    }
                    if (beams->unk_34 != -1) {
                        if (D_001BBB18[beams->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(beams->relay);
            }
            break;
        }
        if (hp->oclass == 0x192F || hp->oclass == 0x1930 || hp->oclass == 0x1A77) {
            qcopy_00351D20(&v40, &h->pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hp) == 0) break;
            continue;
        }
        if (hp->oclass == 0x1BA8) {
            struct Moby *t1;
            t1 = 0;
            moby_set_triggered(hp, 1);
            i2 = *(s32 *)h->moby->pvar;
            if (i2 != -1) h->moby = (struct Moby *)(moby_array + (i2 << 8));
            if ((beams->moby_index != -1 && (u8 *)h->moby == moby_array + (beams->moby_index << 8)) ||
                (beams->moby_index2 != -1 && (u8 *)h->moby == moby_array + (beams->moby_index2 << 8))) {
                t1 = coll_hit_result.moby;
            }
            if (t1 == 0) {
                qcopy_00351D20(&v40, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(t1, &v80);
            if (laser_path_reaches(segment, &v80, &v80)) {
                qcopy_00351D20(&segment->b, &v80);
                beams->target = t1;
                laser_receiver_set_lit(t1, emitter, 1);
                beam_info->st = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t1) == 0) break;
            continue;
        }
        if (hp->oclass == 0x1860 || hp->oclass == 0x1751) {
            struct Moby *t2;
            s32 n2;
            t2 = 0;
            if (hp->oclass == 0x1860) {
                o2 = emitter->parent;
                if (o2 != 0 && (n2 = ((LaserL22BeamTraceVars *)o2->pvar)->unk_13C) != -1 &&
                    vec_distance_squared(&o2->position, level_cuboids_mylon + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_00351D20(&v40, &h->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, h->moby) == 0) break;
                    continue;
                }
                if (beams->tgt != 0) {
                    t2 = beams->tgt;
                } else if ((beams->moby_index != -1 && (u8 *)coll_hit_result.moby == moby_array + (beams->moby_index << 8)) ||
                           (beams->moby_index2 != -1 && coll_hit_result.moby == moby_array + (beams->moby_index2 << 8))) {
                    t2 = coll_hit_result.moby;
                }
            } else {
                b68 = hp->pvar;
                n2 = b68->unk_13C;
                if (n2 != -1 && vec_distance_squared(&hp->position, level_cuboids_mylon + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_00351D20(&v40, &h->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, h->moby) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((beams->moby_index != -1 && b68->unk_12C == moby_array + (beams->moby_index << 8)) ||
                    (beams->moby_index2 != -1 && b68->unk_12C == moby_array + (beams->moby_index2 << 8))) {
                    t2 = b68->unk_12C;
                }
            }
            if (t2 == 0) {
                qcopy_00351D20(&v40, &coll_hit_result.pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
                continue;
            }
            laser_receiver_get_point(t2, &v80);
            if (laser_path_reaches(segment, &v80, &v80)) {
                qcopy_00351D20(&segment->b, &v80);
                beams->target = t2;
                laser_receiver_set_lit(t2, emitter, 1);
                beam_info->st = 3;
                break;
            }
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, t2) == 0) break;
            continue;
        }
        if (hp->oclass == 0x185F) {
            if (hp != beams->relay) {
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hp) == 0) break;
                if (beam == 0 || beam == 2) {
                    blocked = 1;
                    qcopy_00351D20(&segment->b, &h->pos);
                    break;
                }
            }
            if (beams->relay != 0 && (beam == 0 || beam == 1)) {
                beam_info->st = 4;
                qcopy_00351D20(&segment->b, &beams->relay->position);
                break;
            }
            qcopy_00351D20(&v40, &coll_hit_result.pos);
            if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
            continue;
        }
        if (!(hp->mode_flags & 0x4000)) {
            qcopy_00351D20(&segment->b, &h->pos);
            beam_info->st = 1;
            if (beams->relay != 0 && d4) {
                if (beams->unk_1C != 0) {
                    if (emitter->mission != 0xFF) {
                        if (progress_flags[emitter->mission + (level_current << 4)] & 0x80) break;
                    }
                    if (beams->unk_34 != -1) {
                        if (D_001BBB18[beams->unk_34 + (level_current << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(beams->relay);
            }
            break;
        }
        if (hp == hero.body_moby) {
            if (refractor_is_deployed()) {
                qcopy_00351D20(&v40, &h->pos);
                if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, h->moby) == 0) break;
                continue;
            }
            if (h->moby == hero.body_moby) {
                if (shield_charger_points_get_alt() != 0.0f) {
                    if (beam == 0 || beam == 2) {
                        blocked = 1;
                        qcopy_00351D20(&segment->b, &h->pos);
                        break;
                    }
                    qcopy_00351D20(&v40, &h->pos);
                    if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, h->moby) == 0) break;
                    continue;
                }
            }
        }
        if (beam == 0 || beam == 2) {
            blocked = 1;
            qcopy_00351D20(&segment->b, &coll_hit_result.pos);
            break;
        }
        qcopy_00351D20(&v40, &coll_hit_result.pos);
        if (coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby) == 0) break;
        if (coll_hit_result.moby == hero.body_moby) {
            if (hero.invulnerable_frames >= 2) continue;
        } else if (moby_is_class_500_to_540(coll_hit_result.moby) != 0 || ((u2 = (u8 *)coll_hit_result.moby->pclass) != 0 && u2[0x46] == 0x16)) {
            if (coll_hit_result.moby == beam_info->moby && level_frame_count - beam_info->time < 50) continue;
        } else {
            r2 = moby_damage_record(coll_hit_result.moby);
            if (r2 == 0) {
                if (coll_hit_result.moby == beam_info->moby && level_frame_count - beam_info->time < 50) continue;
            } else {
                if (r2->attacker == emitter && r2->attacker_frames < 0x31) continue;
            }
        }
        beam_info->moby = coll_hit_result.moby;
        beam_info->time = level_frame_count;
        class_sound_play(2, 0, coll_hit_result.moby, 0x1937);
    }
    if (redirect) {
        switch (beam) {
        case 1:
        case 3: {
            f32 a = vec3_dot(&v10, &segment->b);
            if (a < vec3_dot(&v10, &v60) + 0.01f) redirect = 0;
            break;
        }
        case 0:
        case 2:
            if (beam_info->st != 5 && beam_info->st != 6) redirect = 0;
            break;
        }
        if (redirect != 0 && beam == 0) {
            if (laser_redirect_ready(emitter, beams, 1)) {
                if (level_current == 0x10) {
                    refractor_power_beam(emitter, 50.0f);
                } else {
                    refractor_power_beam(emitter, 2.0f);
                }
            }
        }
    }
    if (beam_info->st == 5 || beam_info->st == 6 || blocked) {
        if ((clip_result & 2) || blocked) {
            f2 = 1;
            if (beam == 0) beam = 1; else beam = 3;
            vec_scale(&beams->ent[beam], &v10, -0.01f);
            if (blocked != 0 || coll_line(&segment->b, &v70, 0, hero_moby[0], 0) != 0) {
                struct Moby *m = coll_hit_result.moby;
                if (m == 0 || !((m->mode_flags & 0x4000) || m->oclass == 0x1BA8 || m->oclass == 0x1860 || m->oclass == 0x185F)) {
                    f2 = 0;
                } else {
                    vec_add_ba(&beams->ent[beam].a, &beams->ent[beam].a, &segment->b);
                }
            } else {
                vec_add_ba(&beams->ent[beam].a, &beams->ent[beam].a, &v70);
            }
            if (f2) {
                qcopy_00351D20(&beams->ent[beam].b, &v00);
                laser_l22_beam_trace(emitter, beams, beam, reflected);
            } else {
                qcopy_00351D20(&beams->ent[beam].b, &beams->ent[beam].a);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (beams->relay != 0 && beam != 2 && beam != 3) {
        beams->relay->mode_flags |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L22_00351D20 */
