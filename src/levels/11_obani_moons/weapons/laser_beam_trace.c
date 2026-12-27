#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/obani_moons_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L11_0034C8A0 */
#include "vu0.h"


__asm__(".extern D_L11_001E0808, 0");
__asm__(".extern D_L11_001DD320, 4");
__asm__(".extern D_L11_001DD2D8, 0");
extern u8 *laser_ignore_list[] __attribute__((section(".sdata")));
extern s32 laser_ignore_count;
extern s32 laser_refractor_style_table[][4] __attribute__((section(".sdata")));
extern struct CollResult coll_hit_result;
extern u8 *moby_array;
extern u8 *cuboids;
extern s32 frame_counter;
extern s32 level_current;
extern struct Hero hero;
extern u8 *hero_moby __attribute__((section(".data")));
extern u8 progress_flags[][16];
extern u8 D_001BBB18[][8];

extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(u8 **, s32 *, void *);
extern void coll_ignore_list_restore(u8 **, s32 *);
extern s32 refractor_is_deployed(void);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern void laser_beam_switch_on(s32 *, s32 *);
extern s32 refractor_clip_segment(void *, void *, void *, void *);
extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
extern void laser_receiver_set_lit(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void laser_receiver_get_point(u8 *, void *);
extern s32 laser_path_reaches(void *, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void laser_relay_shut_off(u8 *);
extern f32 shield_charger_points_get(void);
extern s32 moby_is_class_500_to_540(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern s32 laser_redirect_ready(void *, u8 *, s32);
extern void refractor_power_beam(s32, f32);


/* Copies the 16-byte vector at src to dst. */
static __inline__ void vcopy_0034C8A0(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* Traces one of a laser emitter's four beam segments for this frame. It clips the segment
   against the gadget's sphere (recursing for the redirected segment), then walks the collision
   hits: walls stop the beam, receivers are lit, and other mobys are either passed through or
   damaged. A side beam (index 2 or 3) that ends on a wall can switch the relay off. */
void laser_beam_trace(struct Moby *emitter, LaserBeamTraceLaserEmitterVars *emitter_state, s32 beam_index, s32 skip_gadget) {
    vu0_v4 save;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 hp;
    vu0_v4 hn;
    vu0_v4 tp;
    LaserL06BeamTraceLaserDamageRecord damage;
    LaserBeamSegment *seg = &emitter_state->seg[beam_index];
    LaserBeamHitState *slot = &emitter_state->slot[beam_index];
    s32 hit_mask = 0x110001;
    s32 i;
    s32 hit;
    s32 r;
    s32 stop;
    struct Moby *m;

    save = seg->pos;
    vec_sub_ba(&dir, &seg->pos, &seg->unk_00);
    vec_set_length(&dir, &dir, 1.0f);
    if (beam_index == 2 || beam_index == 3) {
        hit_mask = (hit_mask & ~0x100000) | 0x200000;
    }
    qzero(&up);
    up.z = 1.0f;
    vec3_cross(&side, &dir, &up);
    vec_scale(&side, &side, rand_range_signed(0.5f, 1.0f));
    if (level_current == 16) {
        damage_info_fill(&damage, emitter, hit_mask, 50.0f, &side);
    } else {
        damage_info_fill(&damage, emitter, hit_mask, 1.0f, &side);
    }
    damage.first = 9;
    damage.cls = emitter->oclass;
    m = emitter_state->moby;
    if (m != 0) {
        if (beam_index == 2 || beam_index == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, m);
        } else {
            m->mode_flags &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby);
    }
    hit = 0;
    camera_moby_collision_disable(0);
    r = 0;
    slot->st = 0;
    laser_beam_switch_on((s32 *)seg, slot);
    if (skip_gadget == 0) {
        switch (beam_index) {
        case 1:
        case 3:
            r = refractor_clip_segment(seg, &seg->pos, &hp, &hn);
            if (r == 0) {
                break;
            }
            if (r == 2) {
                emitter_state->unk_00 = 1;
                refractor_set_incoming_beam(emitter, beam_index, laser_refractor_style_table[beam_index][r], seg, &hp, -1);
            } else {
                hit = 1;
            }
            break;
        case 0:
        case 2:
            r = refractor_clip_segment(seg, &seg->pos, &hp, &hn);
            if (r == 0) {
                break;
            }
            if (r == 2) {
                emitter_state->unk_00 = 1;
                refractor_set_incoming_beam(emitter, beam_index, laser_refractor_style_table[beam_index][r], seg, &hp, -1);
                if (beam_index == 0) {
                    beam_index = 1;
                } else {
                    beam_index = 3;
                }
                vcopy_0034C8A0(&emitter_state->seg[beam_index].unk_00, &seg->unk_00);
                seg->unk_00 = hn;
                seg->pos = hn;
                vcopy_0034C8A0(&emitter_state->seg[beam_index].pos, &save);
                laser_beam_trace(emitter, emitter_state, beam_index, 1);
                coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                if (emitter_state->moby != 0 && beam_index != 2 && beam_index != 3) {
                    ((struct Moby *)emitter_state->moby)->mode_flags |= 0x4000;
                }
                camera_moby_collision_restore(0);
                return;
            }
            hit = 1;
            vec_scale(&seg->pos, &dir, 0.01f);
            vec_add_ab(&seg->pos, &seg->pos, &hp);
            if (beam_index == 0) {
                slot->st = 5;
            } else {
                slot->st = 6;
            }
            if (r & 2) {
                skip_gadget = 1;
            }
            break;
        }
    }
    a = seg->unk_00;
    b = seg->pos;
    stop = 0;
    for (i = 0; i < 5 && coll_line(&a, &b, 0, 0, &damage); i++) {
        struct CollResult *p = &coll_hit_result;
        struct Moby *o = p->moby;

        if (o == 0 || o->oclass == 0x1B92) {
            seg->pos = p->pos;
            slot->st = 1;
            if (emitter_state->moby == 0) {
                break;
            }
            if (beam_index == 2 || beam_index == 3) {
                if (emitter_state->unk_1C != 0) {
                    if (emitter->mission != 0xFF && (progress_flags[level_current][emitter->mission] & 0x80)) {
                        break;
                    }
                    if (emitter_state->unk_34 != -1 && D_001BBB18[level_current][emitter_state->unk_34]) {
                        break;
                    }
                }
                laser_relay_shut_off(emitter_state->moby);
            }
            break;
        }
        if (o->oclass == 0x192F || o->oclass == 0x1930 || o->oclass == 0x1A77) {
            a = p->pos;
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, o)) {
                break;
            }
            continue;
        }
        if (o->oclass == 0x1BA8) {
            u8 *tgt = 0;
            s32 w;

            moby_set_triggered(o, 1);
            w = **(s32 **)&p->moby->pvar;
            if (w != -1) {
                *(u8 **)&p->moby = moby_array + (w << 8);
            }
            if ((emitter_state->moby_index != -1 && (u8 *)p->moby == moby_array + (emitter_state->moby_index << 8)) ||
                (emitter_state->moby_index2 != -1 && (u8 *)p->moby == moby_array + (emitter_state->moby_index2 << 8))) {
                tgt = (u8 *)coll_hit_result.moby;
            }
            if (tgt == 0) {
                *(vu0_q *)&a = *(vu0_q *)&coll_hit_result.pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &tp);
            if (laser_path_reaches(seg, &tp, &tp)) {
                seg->pos = tp;
                emitter_state->target = tgt;
                laser_receiver_set_lit(tgt, (s32)emitter, 1);
                slot->st = 3;
                break;
            }
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, tgt)) {
                break;
            }
            continue;
        }
        if (o->oclass == 0x1860 || o->oclass == 0x1751) {
            u8 *tgt = 0;

            if (o->oclass == 0x1860) {
                struct LaserRecord *t = (struct LaserRecord *)emitter->parent;
                s32 k;

                if (t != 0 && (k = ((LaserRecordSettings *)t->settings)->cuboid) != -1 &&
                    1.3f * 1.3f < vec_distance_squared(&t->position, cuboids + (k << 7) + 0x30)) {
                    a = p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
                if (emitter_state->tgt != 0) {
                    tgt = emitter_state->tgt;
                } else if ((emitter_state->moby_index != -1 && (u8 *)coll_hit_result.moby == moby_array + (emitter_state->moby_index << 8)) ||
                           (emitter_state->moby_index2 != -1 && (u8 *)coll_hit_result.moby == moby_array + (emitter_state->moby_index2 << 8))) {
                    tgt = (u8 *)coll_hit_result.moby;
                }
            } else {
                struct LaserBeamTraceL11Vars *v = o->pvar;
                s32 k = v->unk_13C;

                if (k != -1 && 1.3f * 1.3f < vec_distance_squared(&o->position, cuboids + (k << 7) + 0x30)) {
                    a = p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
                tgt = 0;
                if ((emitter_state->moby_index != -1 && v->tgt == moby_array + (emitter_state->moby_index << 8)) ||
                    (emitter_state->moby_index2 != -1 && v->tgt == moby_array + (emitter_state->moby_index2 << 8))) {
                    tgt = v->tgt;
                }
            }
            if (tgt == 0) {
                *(vu0_q *)&a = *(vu0_q *)&coll_hit_result.pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &tp);
            if (laser_path_reaches(seg, &tp, &tp)) {
                seg->pos = tp;
                emitter_state->target = tgt;
                laser_receiver_set_lit(tgt, (s32)emitter, 1);
                slot->st = 3;
                break;
            }
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, tgt)) {
                break;
            }
            continue;
        }
        if (o->oclass == 0x185F) {
            if (o != emitter_state->moby) {
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, o)) {
                    break;
                }
                if (beam_index == 0 || beam_index == 2) {
                    stop = 1;
                    seg->pos = p->pos;
                    break;
                }
            }
            if (emitter_state->moby != 0 && (beam_index == 0 || beam_index == 1)) {
                slot->st = 4;
                seg->pos = ((struct Moby *)emitter_state->moby)->position;
                break;
            }
            *(vu0_q *)&a = *(vu0_q *)&coll_hit_result.pos;
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby)) {
                break;
            }
            continue;
        }
        if (!(o->mode_flags & 0x4000)) {
            seg->pos = p->pos;
            slot->st = 1;
            if (emitter_state->moby == 0) {
                break;
            }
            if (beam_index == 2 || beam_index == 3) {
                if (emitter_state->unk_1C != 0) {
                    if (emitter->mission != 0xFF && (progress_flags[level_current][emitter->mission] & 0x80)) {
                        break;
                    }
                    if (emitter_state->unk_34 != -1 && D_001BBB18[level_current][emitter_state->unk_34]) {
                        break;
                    }
                }
                laser_relay_shut_off(emitter_state->moby);
            }
            break;
        }
        if (o == hero.body_moby) {
            if (refractor_is_deployed() == 0) {
                if (p->moby == hero.body_moby && shield_charger_points_get() != 0.0f) {
                    if (beam_index == 0 || beam_index == 2) {
                        stop = 1;
                        seg->pos = p->pos;
                        break;
                    }
                    a = p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
            } else {
                a = p->pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                    break;
                }
                continue;
            }
        }
        if (beam_index == 0 || beam_index == 2) {
            stop = 1;
            *(vu0_q *)&seg->pos = *(vu0_q *)&coll_hit_result.pos;
            break;
        }
        *(vu0_q *)&a = *(vu0_q *)&coll_hit_result.pos;
        if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby)) {
            break;
        }
        if (coll_hit_result.moby == hero.body_moby) {
            if (hero.invulnerable_frames >= 2) {
                continue;
            }
        } else if (moby_is_class_500_to_540(coll_hit_result.moby) ||
                   (coll_hit_result.moby->pclass != 0 && (*(u8 **)&coll_hit_result.moby->pclass)[0x46] == 0x16)) {
            if (coll_hit_result.moby == slot->moby && frame_counter - slot->time < 50) {
                continue;
            }
        } else {
            struct DamageRecord *y = moby_damage_record(coll_hit_result.moby);

            if (y == 0) {
                if ((u8 *)coll_hit_result.moby == slot->moby && frame_counter - slot->time < 50) {
                    continue;
                }
            } else if (y->attacker == emitter && y->attacker_frames < 49) {
                continue;
            }
        }
        slot->moby = (u8 *)coll_hit_result.moby;
        slot->time = frame_counter;
        class_sound_play(2, 0, coll_hit_result.moby, 0x1937);
        continue;
    }
    if (hit) {
        switch (beam_index) {
        case 1:
        case 3:
            if (vec3_dot(&dir, &seg->pos) < vec3_dot(&dir, &hp) + 0.01f) {
                hit = 0;
            }
            break;
        case 0:
        case 2:
            if (slot->st != 5 && slot->st != 6) {
                hit = 0;
            }
            break;
        }
        if (hit && beam_index == 0 && laser_redirect_ready(emitter, (u8 *)emitter_state, 1)) {
            if (level_current == 16) {
                refractor_power_beam((s32)emitter, 50.0f);
            } else {
                refractor_power_beam(emitter, 2.0f);
            }
        }
    }
    if (slot->st == 5 || slot->st == 6 || stop) {
        if ((r & 2) || stop) {
            s32 again = 1;

            if (beam_index == 0) {
                beam_index = 1;
            } else {
                beam_index = 3;
            }
            vec_scale(&emitter_state->seg[beam_index].unk_00, &dir, -0.01f);
            if (stop != 0 || coll_line(&seg->pos, &hn, 0, hero_moby, 0) != 0) {
                struct Moby *h = coll_hit_result.moby;

                if (h == 0 || (!(h->mode_flags & 0x4000) && h->oclass != 0x1BA8 &&
                               h->oclass != 0x1860 && h->oclass != 0x185F)) {
                    again = 0;
                } else {
                    vec_add_ba(&emitter_state->seg[beam_index].unk_00, &emitter_state->seg[beam_index].unk_00, &seg->pos);
                }
            } else {
                vec_add_ba(&emitter_state->seg[beam_index].unk_00, &emitter_state->seg[beam_index].unk_00, &hn);
            }
            if (again) {
                emitter_state->seg[beam_index].pos = save;
                laser_beam_trace(emitter, emitter_state, beam_index, skip_gadget);
            } else {
                vcopy_0034C8A0(&emitter_state->seg[beam_index].pos, &emitter_state->seg[beam_index].unk_00);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (emitter_state->moby != 0 && beam_index != 2 && beam_index != 3) {
        ((struct Moby *)emitter_state->moby)->mode_flags |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L11_0034C8A0 */
