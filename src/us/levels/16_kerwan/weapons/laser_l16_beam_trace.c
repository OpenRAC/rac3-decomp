#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/kerwan_records.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_00360D30 */
#include "vu0.h"

typedef struct {
    s32 unk_00;
    LaserL16BeamTraceLaserHitMoby *relay;
    LaserL16BeamTraceLaserHitMoby *tgt;
    u8 pad0C[0x10];
    s32 unk_1C;
    u8 pad20[4];
    s32 moby_index;
    s32 unk_28;
    u8 pad2C[4];
    LaserL16BeamTraceLaserHitMoby *tgt2;
    s32 unk_34;
    u8 pad38[0x50 - 0x38];
    LaserL16BeamTraceLaserBeamSegment ent[4];
    LaserL22BeamTraceLaserBeamHitState inf[4];
} LaserEmitterVars;
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ LaserL16BeamTraceLaserHitMoby *tgt;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ vu0_v4 pos;
} LaserCollHit;
extern LaserCollHit D_L16_001E98C0_00360D30;
extern struct Hero hero_us;
extern s32 level_current_us;
extern s32 D_L16_001DFC40_00360D30;
extern u8 *D_L16_001E0240_00360D30;
extern u8 *D_L16_001E015C_00360D30;
extern void *hero_moby[];
extern u8 progress_flags_us[];
extern u8 rt_client_static_data_us[];
extern u8 *D_L16_001E1B48_00360D30[15] __attribute__((section(".sdata")));
__asm__(".extern D_L16_001E1B48_00360D30, 4");
extern s32 laser_ignore_count_kerwan_us;
__asm__(".extern D_L16_001DD788, 4");
extern LaserRefractorStyleRow laser_refractor_style_table_kerwan_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L16_001DD740, 4");

extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(void *, void *, void *);
extern void coll_ignore_list_restore(void *, void *);
extern void laser_beam_switch_on(void *, void *);
extern s32 laser_path_reaches(void *, void *, void *);
extern s32 func_L01_00366240_00360D30(void);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern s32 refractor_clip_segment(void *, void *, void *, void *);
extern void refractor_set_incoming_beam(void *, s32, void *, void *, void *, s32);
extern void laser_receiver_set_lit(void *, void *, s32);
extern void laser_receiver_get_point(void *, void *);
extern void laser_relay_shut_off(void *);
extern s32 coll_line_us(void *, void *, void *, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 shield_charger_points_get_alt(void);
extern s32 moby_is_class_500_to_540_us(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void class_sound_play(s32, s32, void *, s32);
extern s32 laser_redirect_ready(void *, void *, s32);
extern void refractor_power_beam_us(void *, f32);
extern void moby_set_triggered(void *, s32);
extern void laser_l16_beam_trace_us(struct Moby *, LaserEmitterVars *, s32, s32);


static __inline__ void vcopy_00361998(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Traces one of a laser emitter's four beam segments for this frame. The beam can be bent by the
   Refractor, passes through or around some mobys, lights receivers and damages others; bent or
   continued parts are traced by recursing into the next segment. */
void laser_l16_beam_trace_us(struct Moby *obj, LaserEmitterVars *s, s32 k, s32 flag)
{
    vu0_v4 v00, v10, v20, v30, v40, v50, v60, v70, v80;
    LaserDamageRecord g90;
    LaserL16BeamTraceLaserBeamSegment *e = &s->ent[k];
    LaserL22BeamTraceLaserBeamHitState *inf = &s->inf[k];
    s32 cnt, want, res, dflag, d4;
    s32 col;
    LaserCollHit *h;
    LaserL16BeamTraceLaserHitMoby *hp, *tgt, *o2;
    struct DamageRecord *r2;
    struct LaserL16BeamTraceB68 *b68;
    s32 i2, f2;

    vcopy_00361998(&v00, &e->b);
    vec_sub_ba(&v10, &e->b, &e->a);
    vec_set_length_us(&v10, &v10, 1.0f);
    col = 0x110001;
    if (k == 2 || k == 3) col += 0x100000;
    qzero(&v20);
    v20.z = 1.0f;
    vec3_cross_us(&v30, &v10, &v20);
    vec_scale_us(&v30, &v30, rand_range_signed_us(0.5f, 1.0f));
    if (level_current_us == 0x10) {
        damage_info_fill(&g90, obj, col, 50.0f, &v30);
    } else {
        damage_info_fill(&g90, obj, col, 1.0f, &v30);
    }
    g90.unk_18 = 9;
    g90.oclass = obj->oclass;
    if (s->relay != 0) {
        if (k == 2 || k == 3) {
            coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, s->relay);
        } else {
            s->relay->mode_flags &= 0xBFFF;
        }
    }
    if (func_L01_00366240_00360D30()) {
        coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, hero_moby[0]);
    }
    want = 0;
    camera_moby_collision_disable(0);
    res = 0;
    inf->st = 0;
    laser_beam_switch_on(e, inf);
    if (flag == 0) {
        switch (k) {
        case 1:
        case 3:
            res = refractor_clip_segment(e, &e->b, &v60, &v70);
            if (res != 0) {
                if (res == 2) {
                    s->unk_00 = 1;
                    {
                        s32 off = k * 16 + 8;
                        refractor_set_incoming_beam(obj, k, *(void **)((u8 *)laser_refractor_style_table_kerwan_us + off), e, &v60, -1);
                    }
                } else {
                    want = 1;
                }
            }
            break;
        case 0:
        case 2:
            res = refractor_clip_segment(e, &e->b, &v60, &v70);
            if (res != 0) {
                if (res == 2) {
                    s->unk_00 = 1;
                    {
                        s32 off = k * 16 + 8;
                        refractor_set_incoming_beam(obj, k, *(void **)((u8 *)laser_refractor_style_table_kerwan_us + off), e, &v60, -1);
                    }
                    if (k != 0) k = 3; else k = 1;
                    vcopy_00361998(&s->ent[k].a, &e->a);
                    vcopy_00361998(&e->a, &v70);
                    vcopy_00361998(&e->b, &v70);
                    vcopy_00361998(&s->ent[k].b, &v00);
                    laser_l16_beam_trace_us(obj, s, k, 1);
                    coll_ignore_list_restore(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us);
                    if (s->relay != 0 && k != 2 && k != 3) {
                        s->relay->mode_flags |= 0x4000;
                    }
                    camera_moby_collision_restore(0);
                    return;
                }
                want = 1;
                vec_scale_us(&e->b, &v10, 0.01f);
                vec_add_ab(&e->b, &e->b, &v60);
                if (k == 0) inf->st = 5; else inf->st = 6;
                if (res & 2) flag = 1;
            }
            break;
        }
    }
    d4 = 0;
    if (k == 2 || k == 3) d4 = 1;
    dflag = 0;
    vcopy_00361998(&v40, &e->a);
    vcopy_00361998(&v50, &e->b);
    for (cnt = 0; cnt < 5 && coll_line_us(&v40, &v50, 0, 0, &g90); cnt++) {
        h = &D_L16_001E98C0_00360D30;
        hp = h->tgt;
        if (hp == 0 || hp->oclass == 0x1B92) {
            vcopy_00361998(&e->b, &h->pos);
            inf->st = 1;
            if (s->relay != 0 && d4) {
                if (s->unk_1C != 0) {
                    if (obj->mission != 0xFF) {
                        if (progress_flags_us[obj->mission + (level_current_us << 4)] & 0x80) break;
                    }
                    if (s->unk_34 != -1) {
                        if (rt_client_static_data_us[s->unk_34 + (level_current_us << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(s->relay);
            }
            break;
        }
        if (hp->oclass == 0x192F || hp->oclass == 0x1930 ASIA_ONLY(|| hp->oclass == 0x1A77)) {
            vcopy_00361998(&v40, &h->pos);
            if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, hp) == 0) break;
            continue;
        }
        if (hp->oclass == 0x1BA8) {
            tgt = 0;
            moby_set_triggered(hp, 1);
            i2 = *(s32 *)h->tgt->pvar;
            if (i2 != -1) h->tgt = (LaserL16BeamTraceLaserHitMoby *)(D_L16_001E015C_00360D30 + (i2 << 8));
            if ((s->moby_index != -1 && (u8 *)h->tgt == D_L16_001E015C_00360D30 + (s->moby_index << 8)) ||
                (s->unk_28 != -1 && (u8 *)h->tgt == D_L16_001E015C_00360D30 + (s->unk_28 << 8))) {
                tgt = D_L16_001E98C0_00360D30.tgt;
            }
            if (tgt == 0) {
                vcopy_00361998(&v40, &D_L16_001E98C0_00360D30.pos);
                if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, D_L16_001E98C0_00360D30.tgt) == 0) break;
                continue;
            }
            laser_receiver_get_point(tgt, &v80);
            if (laser_path_reaches(e, &v80, &v80)) {
                vcopy_00361998(&e->b, &v80);
                s->tgt = tgt;
                laser_receiver_set_lit(tgt, obj, 1);
                inf->st = 3;
                break;
            }
            if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, tgt) == 0) break;
            continue;
        }
        if (hp->oclass == 0x1860 || hp->oclass == 0x1751) {
            tgt = 0;
            if (hp->oclass == 0x1860) {
                struct Moby *o = obj->parent;
                if (o != 0) {
                    s32 j = ((LaserL16BeamTraceLaserHitMobyUnk68 *)o->pvar)->unk_13C;
                    if (j != -1) {
                        if (vec_distance_squared(&o->position, D_L16_001E0240_00360D30 + (j << 7) + 0x30) > 1.6899998f) {
                            vcopy_00361998(&v40, &h->pos);
                            if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, h->tgt) == 0) break;
                            continue;
                        }
                    }
                }
                if (s->tgt2 != 0) {
                    tgt = s->tgt2;
                } else if ((s->moby_index != -1 && (u8 *)D_L16_001E98C0_00360D30.tgt == D_L16_001E015C_00360D30 + (s->moby_index << 8)) ||
                           (s->unk_28 != -1 && (u8 *)D_L16_001E98C0_00360D30.tgt == D_L16_001E015C_00360D30 + (s->unk_28 << 8))) {
                    tgt = D_L16_001E98C0_00360D30.tgt;
                }
            } else {
                s32 j;
                b68 = hp->pvar;
                j = b68->unk_13C;
                if (j != -1) {
                    if (vec_distance_squared(&hp->pos, D_L16_001E0240_00360D30 + (j << 7) + 0x30) > 1.6899998f) {
                            vcopy_00361998(&v40, &h->pos);
                            if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, h->tgt) == 0) break;
                            continue;
                        }
                }
                tgt = 0;
                if ((s->moby_index != -1 && b68->unk_12C == D_L16_001E015C_00360D30 + (s->moby_index << 8)) ||
                    (s->unk_28 != -1 && b68->unk_12C == D_L16_001E015C_00360D30 + (s->unk_28 << 8))) {
                    tgt = b68->unk_12C;
                }
            }
            if (tgt == 0) {
                vcopy_00361998(&v40, &D_L16_001E98C0_00360D30.pos);
                if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, D_L16_001E98C0_00360D30.tgt) == 0) break;
                continue;
            }
            laser_receiver_get_point(tgt, &v80);
            if (laser_path_reaches(e, &v80, &v80)) {
                vcopy_00361998(&e->b, &v80);
                s->tgt = tgt;
                laser_receiver_set_lit(tgt, obj, 1);
                inf->st = 3;
                break;
            }
            if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, tgt) == 0) break;
            continue;
        }
        if (hp->oclass == 0x185F) {
            if (hp != s->relay) {
                if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, hp) == 0) break;
                if (k == 0 || k == 2) {
                    dflag = 1;
                    vcopy_00361998(&e->b, &h->pos);
                    break;
                }
            }
            if (s->relay != 0 && (k == 0 || k == 1)) {
                inf->st = 4;
                vcopy_00361998(&e->b, &s->relay->pos);
                break;
            }
            vcopy_00361998(&v40, &D_L16_001E98C0_00360D30.pos);
            if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, D_L16_001E98C0_00360D30.tgt) == 0) break;
            continue;
        }
        if (!(hp->mode_flags & 0x4000)) {
            vcopy_00361998(&e->b, &h->pos);
            inf->st = 1;
            if (s->relay != 0 && d4) {
                if (s->unk_1C != 0) {
                    if (obj->mission != 0xFF) {
                        if (progress_flags_us[obj->mission + (level_current_us << 4)] & 0x80) break;
                    }
                    if (s->unk_34 != -1) {
                        if (rt_client_static_data_us[s->unk_34 + (level_current_us << 3)] != 0) break;
                    }
                }
                laser_relay_shut_off(s->relay);
            }
            break;
        }
        if (hp == (LaserL16BeamTraceLaserHitMoby *)hero_us.body_moby) {
            if (func_L01_00366240_00360D30()) {
                vcopy_00361998(&v40, &h->pos);
                if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, h->tgt) == 0) break;
                continue;
            }
            if (h->tgt == (LaserL16BeamTraceLaserHitMoby *)hero_us.body_moby && shield_charger_points_get_alt() != 0.0f) {
                if (k == 0 || k == 2) {
                    dflag = 1;
                    vcopy_00361998(&e->b, &h->pos);
                    break;
                }
                vcopy_00361998(&v40, &h->pos);
                if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, h->tgt) == 0) break;
                continue;
            }
        }
        if (k == 0 || k == 2) {
            dflag = 1;
            vcopy_00361998(&e->b, &D_L16_001E98C0_00360D30.pos);
            break;
        }
        vcopy_00361998(&v40, &D_L16_001E98C0_00360D30.pos);
        if (coll_ignore_list_add(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us, D_L16_001E98C0_00360D30.tgt) == 0) break;
        if (D_L16_001E98C0_00360D30.tgt == (LaserL16BeamTraceLaserHitMoby *)hero_us.body_moby) {
            if (hero_us.invulnerable_frames >= 2) continue;
        } else if (moby_is_class_500_to_540_us(D_L16_001E98C0_00360D30.tgt) != 0 ||
                   ((o2 = D_L16_001E98C0_00360D30.tgt->pclass) != 0 && o2->unk_46 == 0x16)) {
            if (D_L16_001E98C0_00360D30.tgt == inf->moby && D_L16_001DFC40_00360D30 - inf->time < 60) continue;
        } else {
            r2 = moby_damage_record_us(D_L16_001E98C0_00360D30.tgt);
            if (r2 == 0) {
                if (D_L16_001E98C0_00360D30.tgt == inf->moby && D_L16_001DFC40_00360D30 - inf->time < 60) continue;
            } else {
                if (r2->attacker == obj && r2->attacker_frames < 0x3B) continue;
            }
        }
        inf->moby = D_L16_001E98C0_00360D30.tgt;
        inf->time = D_L16_001DFC40_00360D30;
        class_sound_play(2, 0, D_L16_001E98C0_00360D30.tgt, 0x1937);
    }
    if (want) {
        switch (k) {
        case 1:
        case 3: {
            f32 a = vec3_dot_us(&v10, &e->b);
            if (a < vec3_dot_us(&v10, &v60) + 0.01f) want = 0;
            break;
        }
        case 0:
        case 2:
            if (inf->st != 5 && inf->st != 6) want = 0;
            break;
        }
        if (want != 0 && k == 0) {
            if (laser_redirect_ready(obj, s, 1)) {
                if (level_current_us == 0x10) {
                    refractor_power_beam_us(obj, 50.0f);
                } else {
                    refractor_power_beam_us(obj, 2.0f);
                }
            }
        }
    }
    if (inf->st == 5 || inf->st == 6 || dflag) {
        if ((res & 2) || dflag) {
            f2 = 1;
            if (k == 0) k = 1; else k = 3;
            vec_scale_us(&s->ent[k], &v10, -0.01f);
            if (dflag != 0 || coll_line_us(&e->b, &v70, 0, hero_moby[0], 0) != 0) {
                struct Moby *t = D_L16_001E98C0_00360D30.tgt;
                if (t == 0 || !((t->mode_flags & 0x4000) || t->oclass == 0x1BA8 || t->oclass == 0x1860 || t->oclass == 0x185F)) {
                    f2 = 0;
                } else {
                    vec_add_ba(&s->ent[k].a, &s->ent[k].a, &e->b);
                }
            } else {
                vec_add_ba(&s->ent[k].a, &s->ent[k].a, &v70);
            }
            if (f2) {
                vcopy_00361998(&s->ent[k].b, &v00);
                laser_l16_beam_trace_us(obj, s, k, flag);
            } else {
                vcopy_00361998(&s->ent[k].b, &s->ent[k].a);
            }
        }
    }
    coll_ignore_list_restore(D_L16_001E1B48_00360D30, &laser_ignore_count_kerwan_us);
    if (s->relay != 0 && k != 2 && k != 3) {
        s->relay->mode_flags |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L16_00360D30 */
