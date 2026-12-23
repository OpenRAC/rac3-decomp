#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_0034C8A0 */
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
} LaserBeamHitState;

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
    LaserBeamHitState slot[4];
} LaserEmitterVars;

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

__asm__(".extern D_L11_001E0808, 0");
__asm__(".extern D_L11_001DD320, 4");
__asm__(".extern D_L11_001DD2D8, 0");
extern u8 *laser_ignore_list[] __attribute__((section(".sdata")));
extern s32 laser_ignore_count;
extern s32 laser_refractor_style_table[][4] __attribute__((section(".sdata")));
extern LaserCollHit coll_hit_result;
extern u8 *moby_array;
extern u8 *cuboids;
extern s32 frame_counter;
extern s32 level_current;
typedef struct {
    u8 pad0[0x1DC];
    s16 h1DC;
    u8 pad1DE[0x25C0 - 0x1DE];
    u8 *moby;
} LaserHeroView;
extern LaserHeroView hero;
extern u8 *hero_moby __attribute__((section(".data")));
extern u8 progress_flags[][16];
extern u8 D_001BBB18[][8];

extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_ignore_list_add(u8 **, s32 *, u8 *);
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
extern u8 *moby_damage_record(void *);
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
void laser_beam_trace(u8 *emitter, LaserEmitterVars *emitter_state, s32 beam_index, s32 skip_gadget) {
    vu0_v4 save;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 hp;
    vu0_v4 hn;
    vu0_v4 tp;
    LaserDamageRecord damage;
    LaserBeamSegment *seg = &emitter_state->seg[beam_index];
    LaserBeamHitState *slot = &emitter_state->slot[beam_index];
    s32 hit_mask = 0x110001;
    s32 i;
    s32 hit;
    s32 r;
    s32 stop;
    u8 *m;

    *(vu0_q *)&save = *(vu0_q *)&seg->p1;
    vec_sub_ba(&dir, &seg->p1, &seg->p0);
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
    damage.cls = *(u16 *)(emitter + 0xAA);
    m = emitter_state->moby;
    if (m != 0) {
        if (beam_index == 2 || beam_index == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, m);
        } else {
            *(u16 *)(m + 0x34) &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby);
    }
    hit = 0;
    camera_moby_collision_disable(0);
    r = 0;
    slot->st = 0;
    laser_beam_switch_on((s32 *)seg, (s32 *)slot);
    if (skip_gadget == 0) {
        switch (beam_index) {
        case 1:
        case 3:
            r = refractor_clip_segment(seg, &seg->p1, &hp, &hn);
            if (r == 0) {
                break;
            }
            if (r == 2) {
                emitter_state->w0 = 1;
                refractor_set_incoming_beam(emitter, beam_index, laser_refractor_style_table[beam_index][r], seg, &hp, -1);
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
                emitter_state->w0 = 1;
                refractor_set_incoming_beam(emitter, beam_index, laser_refractor_style_table[beam_index][r], seg, &hp, -1);
                if (beam_index == 0) {
                    beam_index = 1;
                } else {
                    beam_index = 3;
                }
                vcopy_0034C8A0(&emitter_state->seg[beam_index].p0, &seg->p0);
                *(vu0_q *)&seg->p0 = *(vu0_q *)&hn;
                *(vu0_q *)&seg->p1 = *(vu0_q *)&hn;
                vcopy_0034C8A0(&emitter_state->seg[beam_index].p1, &save);
                laser_beam_trace(emitter, emitter_state, beam_index, 1);
                coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                if (emitter_state->moby != 0 && beam_index != 2 && beam_index != 3) {
                    *(u16 *)(emitter_state->moby + 0x34) |= 0x4000;
                }
                camera_moby_collision_restore(0);
                return;
            }
            hit = 1;
            vec_scale(&seg->p1, &dir, 0.01f);
            vec_add_ab(&seg->p1, &seg->p1, &hp);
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
    *(vu0_q *)&a = *(vu0_q *)&seg->p0;
    *(vu0_q *)&b = *(vu0_q *)&seg->p1;
    stop = 0;
    for (i = 0; i < 5 && coll_line(&a, &b, 0, 0, &damage); i++) {
        LaserCollHit *p = &coll_hit_result;
        u8 *o = p->moby;

        if (o == 0 || *(s16 *)(o + 0xAA) == 0x1B92) {
            *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
            slot->st = 1;
            if (emitter_state->moby == 0) {
                break;
            }
            if (beam_index == 2 || beam_index == 3) {
                if (emitter_state->w1C != 0) {
                    if (emitter[0xB0] != 0xFF && (progress_flags[level_current][emitter[0xB0]] & 0x80)) {
                        break;
                    }
                    if (emitter_state->w34 != -1 && D_001BBB18[level_current][emitter_state->w34]) {
                        break;
                    }
                }
                laser_relay_shut_off(emitter_state->moby);
            }
            break;
        }
        if (*(s16 *)(o + 0xAA) == 0x192F || *(s16 *)(o + 0xAA) == 0x1930 || *(s16 *)(o + 0xAA) == 0x1A77) {
            *(vu0_q *)&a = *(vu0_q *)&p->pos;
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, o)) {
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
                p->moby = moby_array + (w << 8);
            }
            if ((emitter_state->w24 != -1 && p->moby == moby_array + (emitter_state->w24 << 8)) ||
                (emitter_state->w28 != -1 && p->moby == moby_array + (emitter_state->w28 << 8))) {
                tgt = coll_hit_result.moby;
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
                *(vu0_q *)&seg->p1 = *(vu0_q *)&tp;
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
        if (*(s16 *)(o + 0xAA) == 0x1860 || *(s16 *)(o + 0xAA) == 0x1751) {
            u8 *tgt = 0;

            if (*(s16 *)(o + 0xAA) == 0x1860) {
                u8 *t = *(u8 **)(emitter + 0xB8);
                s32 k;

                if (t != 0 && (k = *(s32 *)(*(u8 **)(t + 0x68) + 0x13C)) != -1 &&
                    1.3f * 1.3f < vec_distance_squared(t + 0x10, cuboids + (k << 7) + 0x30)) {
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
                if (emitter_state->p30 != 0) {
                    tgt = emitter_state->p30;
                } else if ((emitter_state->w24 != -1 && coll_hit_result.moby == moby_array + (emitter_state->w24 << 8)) ||
                           (emitter_state->w28 != -1 && coll_hit_result.moby == moby_array + (emitter_state->w28 << 8))) {
                    tgt = coll_hit_result.moby;
                }
            } else {
                u8 *v = *(u8 **)(o + 0x68);
                s32 k = *(s32 *)(v + 0x13C);

                if (k != -1 && 1.3f * 1.3f < vec_distance_squared(o + 0x10, cuboids + (k << 7) + 0x30)) {
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
                tgt = 0;
                if ((emitter_state->w24 != -1 && *(u8 **)(v + 0x12C) == moby_array + (emitter_state->w24 << 8)) ||
                    (emitter_state->w28 != -1 && *(u8 **)(v + 0x12C) == moby_array + (emitter_state->w28 << 8))) {
                    tgt = *(u8 **)(v + 0x12C);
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
                *(vu0_q *)&seg->p1 = *(vu0_q *)&tp;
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
        if (*(s16 *)(o + 0xAA) == 0x185F) {
            if (o != emitter_state->moby) {
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, o)) {
                    break;
                }
                if (beam_index == 0 || beam_index == 2) {
                    stop = 1;
                    *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
                    break;
                }
            }
            if (emitter_state->moby != 0 && (beam_index == 0 || beam_index == 1)) {
                slot->st = 4;
                *(vu0_q *)&seg->p1 = *(vu0_q *)(emitter_state->moby + 0x10);
                break;
            }
            *(vu0_q *)&a = *(vu0_q *)&coll_hit_result.pos;
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby)) {
                break;
            }
            continue;
        }
        if (!(*(u16 *)(o + 0x34) & 0x4000)) {
            *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
            slot->st = 1;
            if (emitter_state->moby == 0) {
                break;
            }
            if (beam_index == 2 || beam_index == 3) {
                if (emitter_state->w1C != 0) {
                    if (emitter[0xB0] != 0xFF && (progress_flags[level_current][emitter[0xB0]] & 0x80)) {
                        break;
                    }
                    if (emitter_state->w34 != -1 && D_001BBB18[level_current][emitter_state->w34]) {
                        break;
                    }
                }
                laser_relay_shut_off(emitter_state->moby);
            }
            break;
        }
        if (o == hero.moby) {
            if (refractor_is_deployed() == 0) {
                if (p->moby == hero.moby && shield_charger_points_get() != 0.0f) {
                    if (beam_index == 0 || beam_index == 2) {
                        stop = 1;
                        *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
                        break;
                    }
                    *(vu0_q *)&a = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
            } else {
                *(vu0_q *)&a = *(vu0_q *)&p->pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                    break;
                }
                continue;
            }
        }
        if (beam_index == 0 || beam_index == 2) {
            stop = 1;
            *(vu0_q *)&seg->p1 = *(vu0_q *)&coll_hit_result.pos;
            break;
        }
        *(vu0_q *)&a = *(vu0_q *)&coll_hit_result.pos;
        if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_hit_result.moby)) {
            break;
        }
        if (coll_hit_result.moby == hero.moby) {
            if (hero.h1DC >= 2) {
                continue;
            }
        } else if (moby_is_class_500_to_540(coll_hit_result.moby) ||
                   (*(u8 **)(coll_hit_result.moby + 0x24) != 0 && (*(u8 **)(coll_hit_result.moby + 0x24))[0x46] == 0x16)) {
            if (coll_hit_result.moby == slot->moby && frame_counter - slot->time < 50) {
                continue;
            }
        } else {
            u8 *y = moby_damage_record(coll_hit_result.moby);

            if (y == 0) {
                if (coll_hit_result.moby == slot->moby && frame_counter - slot->time < 50) {
                    continue;
                }
            } else if (*(u8 **)(y + 0x18) == emitter && *(s16 *)(y + 0x1C) < 49) {
                continue;
            }
        }
        slot->moby = coll_hit_result.moby;
        slot->time = frame_counter;
        class_sound_play(2, 0, coll_hit_result.moby, 0x1937);
        continue;
    }
    if (hit) {
        switch (beam_index) {
        case 1:
        case 3:
            if (vec3_dot(&dir, &seg->p1) < vec3_dot(&dir, &hp) + 0.01f) {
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
                refractor_power_beam((s32)emitter, 2.0f);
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
            vec_scale(&emitter_state->seg[beam_index].p0, &dir, -0.01f);
            if (stop != 0 || coll_line(&seg->p1, &hn, 0, hero_moby, 0) != 0) {
                u8 *h = coll_hit_result.moby;

                if (h == 0 || (!(*(u16 *)(h + 0x34) & 0x4000) && *(s16 *)(h + 0xAA) != 0x1BA8 &&
                               *(s16 *)(h + 0xAA) != 0x1860 && *(s16 *)(h + 0xAA) != 0x185F)) {
                    again = 0;
                } else {
                    vec_add_ba(&emitter_state->seg[beam_index].p0, &emitter_state->seg[beam_index].p0, &seg->p1);
                }
            } else {
                vec_add_ba(&emitter_state->seg[beam_index].p0, &emitter_state->seg[beam_index].p0, &hn);
            }
            if (again) {
                *(vu0_q *)&emitter_state->seg[beam_index].p1 = *(vu0_q *)&save;
                laser_beam_trace(emitter, emitter_state, beam_index, skip_gadget);
            } else {
                vcopy_0034C8A0(&emitter_state->seg[beam_index].p1, &emitter_state->seg[beam_index].p0);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (emitter_state->moby != 0 && beam_index != 2 && beam_index != 3) {
        *(u16 *)(emitter_state->moby + 0x34) |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L11_0034C8A0 */
