#include "names/us/levels/level_04.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
/* Regional counterpart using the existing C for `laser_l06_beam_trace` (src/us/levels/`laser_l06_beam_trace`.c). */
#include "common.h"

/* localdecomp:start func_L04_00359740 */
#include "vu0.h"

typedef struct {
    vu0_v4 p0;
    vu0_v4 p1;
    s32 st;
    s32 t;
    u8 pad28[8];
} LaserBeamSegment;

typedef struct {
    s32 st;
    s32 t;
    u8 *moby;
    s32 time;
} LaserHitMoby;

typedef struct {
    s32 w0;
    u8 *moby;
    u8 *target;
    u8 pad0C[0x1C - 0x0C];
    s32 w1C;
    u8 pad20[4];
    s32 w24;
    s32 w28;
    u8 pad2C[4];
    u8 *p30;
    s32 w34;
    u8 pad38[0x50 - 0x38];
    LaserBeamSegment seg[4];
    LaserHitMoby slot[4];
} LaserMobyDamageRecord;

typedef struct {
    u8 pad[0x18];
    u8 *moby;
    u8 pad1C[4];
    vu0_v4 pos;
} LaserCollHit;

typedef struct {
    vu0_v4 dir;
    s32 owner;
    s32 mode;
    u8 first;
    u8 second;
    u16 cls;
    f32 dist;
    s32 enabled;
} LaserDamageRecord;

__asm__(".extern D_L04_001E18C8, 0");
__asm__(".extern D_L04_001DD5A0, 4");
__asm__(".extern D_L04_001DD558_00359740, 0");
extern u8 *laser_ignore_list_marcadia_us[] __attribute__((section(".sdata")));
extern s32 laser_ignore_count_marcadia_us;
extern s32 D_L04_001DD558_00359740[][4] __attribute__((section(".sdata")));
extern LaserCollHit coll_hit_result_marcadia_us;
extern u8 *moby_array_base_marcadia_us;
extern u8 *cuboid_table_us;
extern s32 frame_counter_marcadia_us;
extern s32 level_current_us;
typedef struct {
    u8 pad0[0x1DC];
    s16 h1DC;
    u8 pad1DE[0x25C0 - 0x1DE];
    u8 *moby;
} LaserHeroView;
extern LaserHeroView hero_us;
extern u8 *hero_moby __attribute__((section(".data")));
extern u8 progress_flags_us[][16];
extern u8 rt_client_static_data_us[][8];

extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(u8 **, s32 *, u8 *);
extern void coll_ignore_list_restore(u8 **, s32 *);
extern s32 func_L01_00366240_00359740(void);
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
extern s32 func_003BF5E0(void *);
extern u8 *func_0037E0B8(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_00388730(void *, void *);
extern s32 laser_redirect_ready(void *, u8 *, s32);
extern void refractor_power_beam(s32, f32);

static __inline__ void vcopy_00347370(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

void laser_l04_beam_trace(u8 *mob, LaserMobyDamageRecord *s, s32 idx, s32 flag) {
    vu0_v4 save;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 hp;
    vu0_v4 hn;
    vu0_v4 tp;
    LaserDamageRecord q;
    LaserBeamSegment *seg = &s->seg[idx];
    LaserHitMoby *slot = &s->slot[idx];
    s32 mask = 0x110001;
    s32 i;
    s32 hit;
    s32 r;
    s32 stop;
    u8 *m;

    *(vu0_q *)&save = *(vu0_q *)&seg->p1;
    vec_sub_ba(&dir, &seg->p1, &seg->p0);
    func_00388830(&dir, &dir, 1.0f);
    if (idx == 2 || idx == 3) {
        mask = (mask & ~0x100000) | 0x200000;
    }
    qzero(&up);
    up.z = 1.0f;
    func_00388758(&side, &dir, &up);
    func_003886E8(&side, &side, rand_range_signed(0.5f, 1.0f));
    if (level_current_us == 16) {
        damage_info_fill(&q, mob, mask, 50.0f, &side);
    } else {
        damage_info_fill(&q, mob, mask, 1.0f, &side);
    }
    q.first = 9;
    q.cls = *(u16 *)(mob + 0xAA);
    m = s->moby;
    if (m != 0) {
        if (idx == 2 || idx == 3) {
            coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, m);
        } else {
            *(u16 *)(m + 0x34) &= 0xBFFF;
        }
    }
    if (func_L01_00366240_00359740()) {
        coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, hero_moby);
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
            r = refractor_clip_segment(seg, &seg->p1, &hp, &hn);
            if (r == 0) {
                break;
            }
            if (r == 2) {
                s->w0 = 1;
                refractor_set_incoming_beam(mob, idx, D_L04_001DD558_00359740[idx][r], seg, &hp, -1);
            } else {
                hit = 1;
            }
            break;
        case 0:
        case 2:
            r = refractor_clip_segment(seg, &seg->p1, &hp, &hn);
            if (r == 0) {
                break;
            }
            if (r == 2) {
                s->w0 = 1;
                refractor_set_incoming_beam(mob, idx, D_L04_001DD558_00359740[idx][r], seg, &hp, -1);
                if (idx == 0) {
                    idx = 1;
                } else {
                    idx = 3;
                }
                vcopy_00347370(&s->seg[idx].p0, &seg->p0);
                *(vu0_q *)&seg->p0 = *(vu0_q *)&hn;
                *(vu0_q *)&seg->p1 = *(vu0_q *)&hn;
                vcopy_00347370(&s->seg[idx].p1, &save);
                laser_l04_beam_trace(mob, s, idx, 1);
                coll_ignore_list_restore(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us);
                if (s->moby != 0 && idx != 2 && idx != 3) {
                    *(u16 *)(s->moby + 0x34) |= 0x4000;
                }
                camera_moby_collision_restore(0);
                return;
            }
            hit = 1;
            func_003886E8(&seg->p1, &dir, 0.01f);
            vec_add_ab(&seg->p1, &seg->p1, &hp);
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
    *(vu0_q *)&a = *(vu0_q *)&seg->p0;
    *(vu0_q *)&b = *(vu0_q *)&seg->p1;
    stop = 0;
    for (i = 0; i < 5 && func_003CE740(&a, &b, 0, 0, &q); i++) {
        LaserCollHit *p = &coll_hit_result_marcadia_us;
        u8 *o = p->moby;

        if (o == 0 || *(s16 *)(o + 0xAA) == 0x1B92) {
            *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
            slot->st = 1;
            if (s->moby == 0) {
                break;
            }
            if (idx == 2 || idx == 3) {
                if (s->w1C != 0) {
                    if (mob[0xB0] != 0xFF && (progress_flags_us[level_current_us][mob[0xB0]] & 0x80)) {
                        break;
                    }
                    if (s->w34 != -1 && rt_client_static_data_us[level_current_us][s->w34]) {
                        break;
                    }
                }
                laser_relay_shut_off(s->moby);
            }
            break;
        }
        if (*(s16 *)(o + 0xAA) == 0x192F || *(s16 *)(o + 0xAA) == 0x1930) {
            *(vu0_q *)&a = *(vu0_q *)&p->pos;
            if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, o)) {
                break;
            }
            continue;
        }
        if (*(s16 *)(o + 0xAA) == 0x1BA8) {
            u8 *tgt = 0;
            s32 w;

            moby_set_triggered(o, 1);
            w = **(s32 **)(p->moby + 0x68);
            if (w != -1) {
                p->moby = moby_array_base_marcadia_us + (w << 8);
            }
            if ((s->w24 != -1 && p->moby == moby_array_base_marcadia_us + (s->w24 << 8)) ||
                (s->w28 != -1 && p->moby == moby_array_base_marcadia_us + (s->w28 << 8))) {
                tgt = coll_hit_result_marcadia_us.moby;
            }
            if (tgt == 0) {
                *(vu0_q *)&a = *(vu0_q *)&coll_hit_result_marcadia_us.pos;
                if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, coll_hit_result_marcadia_us.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &tp);
            if (laser_path_reaches(seg, &tp, &tp)) {
                *(vu0_q *)&seg->p1 = *(vu0_q *)&tp;
                s->target = tgt;
                laser_receiver_set_lit(tgt, (s32)mob, 1);
                slot->st = 3;
                break;
            }
            if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, tgt)) {
                break;
            }
            continue;
        }
        if (*(s16 *)(o + 0xAA) == 0x1860 || *(s16 *)(o + 0xAA) == 0x1751) {
            u8 *tgt = 0;

            if (*(s16 *)(o + 0xAA) == 0x1860) {
                u8 *t = *(u8 **)(mob + 0xB8);
                s32 k;

                if (t != 0 && (k = *(s32 *)(*(u8 **)(t + 0x68) + 0x13C)) != -1 &&
                    1.3f * 1.3f < vec_distance_squared(t + 0x10, cuboid_table_us + (k << 7) + 0x30)) {
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, p->moby)) {
                        break;
                    }
                    continue;
                }
                if (s->p30 != 0) {
                    tgt = s->p30;
                } else if ((s->w24 != -1 && coll_hit_result_marcadia_us.moby == moby_array_base_marcadia_us + (s->w24 << 8)) ||
                           (s->w28 != -1 && coll_hit_result_marcadia_us.moby == moby_array_base_marcadia_us + (s->w28 << 8))) {
                    tgt = coll_hit_result_marcadia_us.moby;
                }
            } else {
                u8 *v = *(u8 **)(o + 0x68);
                s32 k = *(s32 *)(v + 0x13C);

                if (k != -1 && 1.3f * 1.3f < vec_distance_squared(o + 0x10, cuboid_table_us + (k << 7) + 0x30)) {
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, p->moby)) {
                        break;
                    }
                    continue;
                }
                tgt = 0;
                if ((s->w24 != -1 && *(u8 **)(v + 0x12C) == moby_array_base_marcadia_us + (s->w24 << 8)) ||
                    (s->w28 != -1 && *(u8 **)(v + 0x12C) == moby_array_base_marcadia_us + (s->w28 << 8))) {
                    tgt = *(u8 **)(v + 0x12C);
                }
            }
            if (tgt == 0) {
                *(vu0_q *)&a = *(vu0_q *)&coll_hit_result_marcadia_us.pos;
                if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, coll_hit_result_marcadia_us.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &tp);
            if (laser_path_reaches(seg, &tp, &tp)) {
                *(vu0_q *)&seg->p1 = *(vu0_q *)&tp;
                s->target = tgt;
                laser_receiver_set_lit(tgt, (s32)mob, 1);
                slot->st = 3;
                break;
            }
            if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, tgt)) {
                break;
            }
            continue;
        }
        if (*(s16 *)(o + 0xAA) == 0x185F) {
            if (o != s->moby) {
                if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, o)) {
                    break;
                }
                if (idx == 0 || idx == 2) {
                    stop = 1;
                    *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
                    break;
                }
            }
            if (s->moby != 0 && (idx == 0 || idx == 1)) {
                slot->st = 4;
                *(vu0_q *)&seg->p1 = *(vu0_q *)(s->moby + 0x10);
                break;
            }
            *(vu0_q *)&a = *(vu0_q *)&coll_hit_result_marcadia_us.pos;
            if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, coll_hit_result_marcadia_us.moby)) {
                break;
            }
            continue;
        }
        if (!(*(u16 *)(o + 0x34) & 0x4000)) {
            *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
            slot->st = 1;
            if (s->moby == 0) {
                break;
            }
            if (idx == 2 || idx == 3) {
                if (s->w1C != 0) {
                    if (mob[0xB0] != 0xFF && (progress_flags_us[level_current_us][mob[0xB0]] & 0x80)) {
                        break;
                    }
                    if (s->w34 != -1 && rt_client_static_data_us[level_current_us][s->w34]) {
                        break;
                    }
                }
                laser_relay_shut_off(s->moby);
            }
            break;
        }
        if (o == hero_us.moby) {
            if (func_L01_00366240_00359740() == 0) {
                if (p->moby == hero_us.moby && shield_charger_points_get() != 0.0f) {
                    if (idx == 0 || idx == 2) {
                        stop = 1;
                        *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
                        break;
                    }
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, p->moby)) {
                        break;
                    }
                    continue;
                }
            } else {
                *(vu0_q *)&a = *(vu0_q *)&p->pos;
                if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, p->moby)) {
                    break;
                }
                continue;
            }
        }
        if (idx == 0 || idx == 2) {
            stop = 1;
            *(vu0_q *)&seg->p1 = *(vu0_q *)&coll_hit_result_marcadia_us.pos;
            break;
        }
        *(vu0_q *)&a = *(vu0_q *)&coll_hit_result_marcadia_us.pos;
        if (!coll_ignore_list_add(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us, coll_hit_result_marcadia_us.moby)) {
            break;
        }
        if (coll_hit_result_marcadia_us.moby == hero_us.moby) {
            if (hero_us.h1DC >= 2) {
                continue;
            }
        } else if (func_003BF5E0(coll_hit_result_marcadia_us.moby) ||
                   (*(u8 **)(coll_hit_result_marcadia_us.moby + 0x24) != 0 && (*(u8 **)(coll_hit_result_marcadia_us.moby + 0x24))[0x46] == 0x16)) {
            if (coll_hit_result_marcadia_us.moby == slot->moby && frame_counter_marcadia_us - slot->time < 60) {
                continue;
            }
        } else {
            u8 *y = func_0037E0B8(coll_hit_result_marcadia_us.moby);

            if (y == 0) {
                if (coll_hit_result_marcadia_us.moby == slot->moby && frame_counter_marcadia_us - slot->time < 60) {
                    continue;
                }
            } else if (*(u8 **)(y + 0x18) == mob && *(s16 *)(y + 0x1C) < 59) {
                continue;
            }
        }
        slot->moby = coll_hit_result_marcadia_us.moby;
        slot->time = frame_counter_marcadia_us;
        class_sound_play(2, 0, coll_hit_result_marcadia_us.moby, 0x1937);
        continue;
    }
    if (hit) {
        switch (idx) {
        case 1:
        case 3:
            if (func_00388730(&dir, &seg->p1) < func_00388730(&dir, &hp) + 0.01f) {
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
                refractor_power_beam((s32)mob, 50.0f);
            } else {
                refractor_power_beam((s32)mob, 2.0f);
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
            func_003886E8(&s->seg[idx].p0, &dir, -0.01f);
            if (stop != 0 || func_003CE740(&seg->p1, &hn, 0, hero_moby, 0) != 0) {
                u8 *h = coll_hit_result_marcadia_us.moby;

                if (h == 0 || (!(*(u16 *)(h + 0x34) & 0x4000) && *(s16 *)(h + 0xAA) != 0x1BA8 &&
                               *(s16 *)(h + 0xAA) != 0x1860 && *(s16 *)(h + 0xAA) != 0x185F)) {
                    again = 0;
                } else {
                    vec_add_ba(&s->seg[idx].p0, &s->seg[idx].p0, &seg->p1);
                }
            } else {
                vec_add_ba(&s->seg[idx].p0, &s->seg[idx].p0, &hn);
            }
            if (again) {
                *(vu0_q *)&s->seg[idx].p1 = *(vu0_q *)&save;
                laser_l04_beam_trace(mob, s, idx, flag);
            } else {
                vcopy_00347370(&s->seg[idx].p1, &s->seg[idx].p0);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list_marcadia_us, &laser_ignore_count_marcadia_us);
    if (s->moby != 0 && idx != 2 && idx != 3) {
        *(u16 *)(s->moby + 0x34) |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L04_00359740 */
