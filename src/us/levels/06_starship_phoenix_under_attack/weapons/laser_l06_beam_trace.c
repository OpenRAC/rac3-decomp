#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix_under_attack.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/starship_phoenix_under_attack_records.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L06_00346710 */
#include "vu0.h"


typedef struct {
    u8 pad[0x18];
    u8 *moby;
    u8 pad1C[4];
    vu0_v4 pos;
} LaserCollHit;


__asm__(".extern D_L06_001E07C8_00346710, 0");
__asm__(".extern D_L06_001DD298_00346710, 4");
__asm__(".extern D_L06_001DD250, 0");
extern u8 *D_L06_001E07C8_00346710[] __attribute__((section(".sdata")));
extern s32 D_L06_001DD298_00346710;
extern s32 laser_refractor_style_table_phoenix_attack_us[][4] __attribute__((section(".sdata")));
extern LaserCollHit D_L06_001E8440_00346710;
extern u8 *D_L06_001DED9C_00346710;
extern u8 *D_L06_001DEE80_00346710;
extern s32 D_L06_001DE940_00346710;
extern s32 level_current_us;
extern struct Hero hero_us;
extern u8 *hero_moby __attribute__((section(".data")));
extern u8 progress_flags_us[][16];
extern u8 rt_client_static_data_us[][8];

extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(u8 **, s32 *, void *);
extern void coll_ignore_list_restore(u8 **, s32 *);
extern s32 func_L01_00366240_00346710(void);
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
extern s32 moby_is_class_500_to_540_us(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern s32 laser_redirect_ready(void *, u8 *, s32);
extern void refractor_power_beam_us(s32, f32);


static __inline__ void vcopy_00347370(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Traces one segment of a laser emitter's beam for this frame. The beam can be bent by the
   Refractor, passes through or around some mobys, lights receivers and damages others; bent parts
   are traced by recursing into the next segment. */
void laser_l06_beam_trace_us(struct Moby *mob, LaserBeamTraceLaserEmitterVars *s, s32 idx, s32 flag) {
    vu0_v4 save;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 hp;
    vu0_v4 hn;
    vu0_v4 tp;
    LaserL06BeamTraceLaserDamageRecord q;
    LaserBeamSegment *seg = &s->seg[idx];
    LaserBeamHitState *slot = &s->slot[idx];
    s32 mask = 0x110001;
    s32 i;
    s32 hit;
    s32 r;
    s32 stop;
    struct Moby *m;

    save = seg->pos;
    vec_sub_ba(&dir, &seg->pos, &seg->unk_00);
    vec_set_length_us(&dir, &dir, 1.0f);
    if (idx == 2 || idx == 3) {
        mask = (mask & ~0x100000) | 0x200000;
    }
    qzero(&up);
    up.z = 1.0f;
    vec3_cross_us(&side, &dir, &up);
    vec_scale_us(&side, &side, rand_range_signed_us(0.5f, 1.0f));
    if (level_current_us == 16) {
        damage_info_fill(&q, mob, mask, 50.0f, &side);
    } else {
        damage_info_fill(&q, mob, mask, 1.0f, &side);
    }
    q.first = 9;
    q.cls = mob->oclass;
    m = s->moby;
    if (m != 0) {
        if (idx == 2 || idx == 3) {
            coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, m);
        } else {
            m->mode_flags &= 0xBFFF;
        }
    }
    if (func_L01_00366240_00346710()) {
        coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, hero_moby);
    }
    hit = 0;
    camera_moby_collision_disable(0);
    r = 0;
    slot->st = 0;
    laser_beam_switch_on((s32 *)seg, (s32 *)slot);
    if (flag == 0) {
        switch (idx) {
        case 1:
        case 3:
            r = refractor_clip_segment(seg, &seg->pos, &hp, &hn);
            if (r == 0) {
                break;
            }
            if (r == 2) {
                s->unk_00 = 1;
                refractor_set_incoming_beam(mob, idx, laser_refractor_style_table_phoenix_attack_us[idx][r], seg, &hp, -1);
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
                s->unk_00 = 1;
                refractor_set_incoming_beam(mob, idx, laser_refractor_style_table_phoenix_attack_us[idx][r], seg, &hp, -1);
                if (idx == 0) {
                    idx = 1;
                } else {
                    idx = 3;
                }
                vcopy_00347370(&s->seg[idx].unk_00, &seg->unk_00);
                seg->unk_00 = hn;
                seg->pos = hn;
                vcopy_00347370(&s->seg[idx].pos, &save);
                laser_l06_beam_trace_us(mob, s, idx, 1);
                coll_ignore_list_restore(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710);
                if (s->moby != 0 && idx != 2 && idx != 3) {
                    ((struct Moby *)s->moby)->mode_flags |= 0x4000;
                }
                camera_moby_collision_restore(0);
                return;
            }
            hit = 1;
            vec_scale_us(&seg->pos, &dir, 0.01f);
            vec_add_ab(&seg->pos, &seg->pos, &hp);
            if (idx == 0) {
                slot->st = 5;
            } else {
                slot->st = 6;
            }
            if (r & 2) {
                flag = 1;
            }
            break;
        }
    }
    a = seg->unk_00;
    b = seg->pos;
    stop = 0;
    for (i = 0; i < 5 && coll_line_us(&a, &b, 0, 0, &q); i++) {
        LaserCollHit *p = &D_L06_001E8440_00346710;
        struct Moby *o = p->moby;

        if (o == 0 || o->oclass == 0x1B92) {
            seg->pos = p->pos;
            slot->st = 1;
            if (s->moby == 0) {
                break;
            }
            if (idx == 2 || idx == 3) {
                if (s->unk_1C != 0) {
                    if (mob->mission != 0xFF && (progress_flags_us[level_current_us][mob->mission] & 0x80)) {
                        break;
                    }
                    if (s->unk_34 != -1 && rt_client_static_data_us[level_current_us][s->unk_34]) {
                        break;
                    }
                }
                laser_relay_shut_off(s->moby);
            }
            break;
        }
        if (o->oclass == 0x192F || o->oclass == 0x1930 ASIA_ONLY(|| o->oclass == 0x1A77)) {
            a = p->pos;
            if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, o)) {
                break;
            }
            continue;
        }
        if (o->oclass == 0x1BA8) {
            u8 *tgt = 0;
            s32 w;

            moby_set_triggered(o, 1);
            w = **(s32 **)&((struct Moby *)p->moby)->pvar;
            if (w != -1) {
                p->moby = D_L06_001DED9C_00346710 + (w << 8);
            }
            if ((s->moby_index != -1 && p->moby == D_L06_001DED9C_00346710 + (s->moby_index << 8)) ||
                (s->moby_index2 != -1 && p->moby == D_L06_001DED9C_00346710 + (s->moby_index2 << 8))) {
                tgt = D_L06_001E8440_00346710.moby;
            }
            if (tgt == 0) {
                *(vu0_q *)&a = *(vu0_q *)&D_L06_001E8440_00346710.pos;
                if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, D_L06_001E8440_00346710.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &tp);
            if (laser_path_reaches(seg, &tp, &tp)) {
                seg->pos = tp;
                s->target = tgt;
                laser_receiver_set_lit(tgt, (s32)mob, 1);
                slot->st = 3;
                break;
            }
            if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, tgt)) {
                break;
            }
            continue;
        }
        if (o->oclass == 0x1860 || o->oclass == 0x1751) {
            u8 *tgt = 0;

            if (o->oclass == 0x1860) {
                struct LaserRecord *t = (struct LaserRecord *)mob->parent;
                s32 k;

                if (t != 0 && (k = ((LaserRecordSettings *)t->settings)->cuboid) != -1 &&
                    1.3f * 1.3f < vec_distance_squared(&t->position, D_L06_001DEE80_00346710 + (k << 7) + 0x30)) {
                    a = p->pos;
                    if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, p->moby)) {
                        break;
                    }
                    continue;
                }
                if (s->tgt != 0) {
                    tgt = s->tgt;
                } else if ((s->moby_index != -1 && D_L06_001E8440_00346710.moby == D_L06_001DED9C_00346710 + (s->moby_index << 8)) ||
                           (s->moby_index2 != -1 && D_L06_001E8440_00346710.moby == D_L06_001DED9C_00346710 + (s->moby_index2 << 8))) {
                    tgt = D_L06_001E8440_00346710.moby;
                }
            } else {
                struct LaserBeamTraceVars *v = o->pvar;
                s32 k = v->unk_13C;

                if (k != -1 && 1.3f * 1.3f < vec_distance_squared(&o->position, D_L06_001DEE80_00346710 + (k << 7) + 0x30)) {
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, p->moby)) {
                        break;
                    }
                    continue;
                }
                tgt = 0;
                if ((s->moby_index != -1 && (u8 *)(void *)v->tgt == D_L06_001DED9C_00346710 + (s->moby_index << 8)) ||
                    (s->moby_index2 != -1 && (u8 *)(void *)v->tgt == D_L06_001DED9C_00346710 + (s->moby_index2 << 8))) {
                    tgt = v->tgt;
                }
            }
            if (tgt == 0) {
                *(vu0_q *)&a = *(vu0_q *)&D_L06_001E8440_00346710.pos;
                if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, D_L06_001E8440_00346710.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &tp);
            if (laser_path_reaches(seg, &tp, &tp)) {
                *(vu0_q *)&seg->pos = *(vu0_q *)&tp;
                s->target = tgt;
                laser_receiver_set_lit(tgt, (s32)mob, 1);
                slot->st = 3;
                break;
            }
            if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, tgt)) {
                break;
            }
            continue;
        }
        if (o->oclass == 0x185F) {
            if (o != s->moby) {
                if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, o)) {
                    break;
                }
                if (idx == 0 || idx == 2) {
                    stop = 1;
                    *(vu0_q *)&seg->pos = *(vu0_q *)&p->pos;
                    break;
                }
            }
            if (s->moby != 0 && (idx == 0 || idx == 1)) {
                slot->st = 4;
                *(vu0_q *)&seg->pos = *(vu0_q *)&((struct Moby *)s->moby)->position;
                break;
            }
            *(vu0_q *)&a = *(vu0_q *)&D_L06_001E8440_00346710.pos;
            if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, D_L06_001E8440_00346710.moby)) {
                break;
            }
            continue;
        }
        if (!(o->mode_flags & 0x4000)) {
            *(vu0_q *)&seg->pos = *(vu0_q *)&p->pos;
            slot->st = 1;
            if (s->moby == 0) {
                break;
            }
            if (idx == 2 || idx == 3) {
                if (s->unk_1C != 0) {
                    if (mob->mission != 0xFF && (progress_flags_us[level_current_us][mob->mission] & 0x80)) {
                        break;
                    }
                    if (s->unk_34 != -1 && rt_client_static_data_us[level_current_us][s->unk_34]) {
                        break;
                    }
                }
                laser_relay_shut_off(s->moby);
            }
            break;
        }
        if (o == (u8 *)hero_us.body_moby) {
            if (func_L01_00366240_00346710() == 0) {
                if (p->moby == (u8 *)hero_us.body_moby && shield_charger_points_get() != 0.0f) {
                    if (idx == 0 || idx == 2) {
                        stop = 1;
                        *(vu0_q *)&seg->pos = *(vu0_q *)&p->pos;
                        break;
                    }
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, p->moby)) {
                        break;
                    }
                    continue;
                }
            } else {
                *(vu0_q *)&a = *(vu0_q *)&p->pos;
                if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, p->moby)) {
                    break;
                }
                continue;
            }
        }
        if (idx == 0 || idx == 2) {
            stop = 1;
            *(vu0_q *)&seg->pos = *(vu0_q *)&D_L06_001E8440_00346710.pos;
            break;
        }
        *(vu0_q *)&a = *(vu0_q *)&D_L06_001E8440_00346710.pos;
        if (!coll_ignore_list_add(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710, D_L06_001E8440_00346710.moby)) {
            break;
        }
        if (D_L06_001E8440_00346710.moby == (u8 *)hero_us.body_moby) {
            if (hero_us.invulnerable_frames >= 2) {
                continue;
            }
        } else if (moby_is_class_500_to_540_us(D_L06_001E8440_00346710.moby) ||
                   (*(u8 **)&((struct Moby *)D_L06_001E8440_00346710.moby)->pclass != 0 && (*(u8 **)&((struct Moby *)D_L06_001E8440_00346710.moby)->pclass)[0x46] == 0x16)) {
            if (D_L06_001E8440_00346710.moby == slot->moby && D_L06_001DE940_00346710 - slot->time < 60) {
                continue;
            }
        } else {
            struct DamageRecord *y = moby_damage_record_us(D_L06_001E8440_00346710.moby);

            if (y == 0) {
                if (D_L06_001E8440_00346710.moby == slot->moby && D_L06_001DE940_00346710 - slot->time < 60) {
                    continue;
                }
            } else if (y->attacker == mob && y->attacker_frames < 59) {
                continue;
            }
        }
        slot->moby = D_L06_001E8440_00346710.moby;
        slot->time = D_L06_001DE940_00346710;
        class_sound_play(2, 0, D_L06_001E8440_00346710.moby, 0x1937);
        continue;
    }
    if (hit) {
        switch (idx) {
        case 1:
        case 3:
            if (vec3_dot_us(&dir, &seg->pos) < vec3_dot_us(&dir, &hp) + 0.01f) {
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
        if (hit && idx == 0 && laser_redirect_ready(mob, (u8 *)s, 1)) {
            if (level_current_us == 16) {
                refractor_power_beam_us((s32)mob, 50.0f);
            } else {
                refractor_power_beam_us((s32)mob, 2.0f);
            }
        }
    }
    if (slot->st == 5 || slot->st == 6 || stop) {
        if ((r & 2) || stop) {
            s32 again = 1;

            if (idx == 0) {
                idx = 1;
            } else {
                idx = 3;
            }
            vec_scale_us(&s->seg[idx].unk_00, &dir, -0.01f);
            if (stop != 0 || coll_line_us(&seg->pos, &hn, 0, hero_moby, 0) != 0) {
                struct Moby *h = D_L06_001E8440_00346710.moby;

                if (h == 0 || (!(h->mode_flags & 0x4000) && h->oclass != 0x1BA8 &&
                               h->oclass != 0x1860 && h->oclass != 0x185F)) {
                    again = 0;
                } else {
                    vec_add_ba(&s->seg[idx].unk_00, &s->seg[idx].unk_00, &seg->pos);
                }
            } else {
                vec_add_ba(&s->seg[idx].unk_00, &s->seg[idx].unk_00, &hn);
            }
            if (again) {
                *(vu0_q *)&s->seg[idx].pos = *(vu0_q *)&save;
                laser_l06_beam_trace_us(mob, s, idx, flag);
            } else {
                vcopy_00347370(&s->seg[idx].pos, &s->seg[idx].unk_00);
            }
        }
    }
    coll_ignore_list_restore(D_L06_001E07C8_00346710, &D_L06_001DD298_00346710);
    if (s->moby != 0 && idx != 2 && idx != 3) {
        ((struct Moby *)s->moby)->mode_flags |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L06_00346710 */
