#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_06.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001ded9c.h"

/* localdecomp:start func_L06_00347370 */
#include "vu0.h"

typedef struct {
    vu0_v4 p0;
    vu0_v4 p1;
    s32 st;
    s32 t;
    u8 pad28[8];
} LaserBeamSegment;

typedef struct {
    s32 end_type;
    s32 t;
    u8 *moby;
    s32 time;
} LaserBeamHitState;

typedef struct {
    s32 w0;
    u8 *relay;
    u8 *receiver;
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

__asm__(".extern D_L06_001E07C8, 0");
__asm__(".extern D_L06_001DD258, 4");
__asm__(".extern D_L06_001DD210, 0");
extern u8 *laser_ignore_list[] __attribute__((section(".sdata")));
extern s32 laser_ignore_count;
extern s32 laser_refractor_style_table[][4] __attribute__((section(".sdata")));
extern LaserCollHit coll_output_megabot;
extern u8 *moby_array;
extern u8 *level_cuboids_phoenix_attack;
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

/* Copies a 16-byte vector from s to d. */
static __inline__ void vcopy_00347370(void *dest, void *source) {
    *(vu0_q *)dest = *(vu0_q *)source;
}

/* Traces one segment of a laser emitter's beam for this frame. The beam can be bent by the
   Refractor, passes through or around some mobys, lights receivers and damages others; bent
   parts are traced by recursing into the next segment. */
void laser_l06_beam_trace(u8 *emitter, LaserEmitterVars *beam, s32 segment, s32 refracted) {
    vu0_v4 old_end;
    vu0_v4 dir;
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit_point;
    vu0_v4 exit_point;
    vu0_v4 receiver_point;
    LaserDamageRecord damage;
    LaserBeamSegment *seg = &beam->seg[segment];
    LaserBeamHitState *end = &beam->slot[segment];
    s32 mask = 0x110001;
    s32 i;
    s32 hit;
    s32 clip_result;
    s32 blocked;
    u8 *relay;

    *(vu0_q *)&old_end = *(vu0_q *)&seg->p1;
    vec_sub_ba(&dir, &seg->p1, &seg->p0);
    vec_set_length(&dir, &dir, 1.0f);
    if (segment == 2 || segment == 3) {
        mask = (mask & ~0x100000) | 0x200000;
    }
    qzero(&up);
    up.z = 1.0f;
    vec3_cross(&side, &dir, &up);
    vec_scale(&side, &side, rand_range_signed(0.5f, 1.0f));
    if (level_current == 16) {
        damage_info_fill(&damage, emitter, mask, 50.0f, &side);
    } else {
        damage_info_fill(&damage, emitter, mask, 1.0f, &side);
    }
    damage.first = 9;
    damage.cls = *(u16 *)(emitter + 0xAA);
    relay = beam->relay;
    if (relay != 0) {
        if (segment == 2 || segment == 3) {
            coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, relay);
        } else {
            *(u16 *)(relay + 0x34) &= 0xBFFF;
        }
    }
    if (refractor_is_deployed()) {
        coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, hero_moby);
    }
    hit = 0;
    camera_moby_collision_disable(0);
    clip_result = 0;
    end->end_type = 0;
    laser_beam_switch_on((s32 *)seg, (s32 *)end);
    if (refracted == 0) {
        switch (segment) {
        case 1:
        case 3:
            clip_result = refractor_clip_segment(seg, &seg->p1, &hit_point, &exit_point);
            if (clip_result == 0) {
                break;
            }
            if (clip_result == 2) {
                beam->w0 = 1;
                refractor_set_incoming_beam(emitter, segment, laser_refractor_style_table[segment][clip_result], seg, &hit_point, -1);
            } else {
                hit = 1;
            }
            break;
        case 0:
        case 2:
            clip_result = refractor_clip_segment(seg, &seg->p1, &hit_point, &exit_point);
            if (clip_result == 0) {
                break;
            }
            if (clip_result == 2) {
                beam->w0 = 1;
                refractor_set_incoming_beam(emitter, segment, laser_refractor_style_table[segment][clip_result], seg, &hit_point, -1);
                if (segment == 0) {
                    segment = 1;
                } else {
                    segment = 3;
                }
                vcopy_00347370(&beam->seg[segment].p0, &seg->p0);
                *(vu0_q *)&seg->p0 = *(vu0_q *)&exit_point;
                *(vu0_q *)&seg->p1 = *(vu0_q *)&exit_point;
                vcopy_00347370(&beam->seg[segment].p1, &old_end);
                laser_l06_beam_trace(emitter, beam, segment, 1);
                coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
                if (beam->relay != 0 && segment != 2 && segment != 3) {
                    *(u16 *)(beam->relay + 0x34) |= 0x4000;
                }
                camera_moby_collision_restore(0);
                return;
            }
            hit = 1;
            vec_scale(&seg->p1, &dir, 0.01f);
            vec_add_ab(&seg->p1, &seg->p1, &hit_point);
            if (segment == 0) {
                end->end_type = 5;
            } else {
                end->end_type = 6;
            }
            if (clip_result & 2) {
                refracted = 1;
            }
            break;
        }
    }
    *(vu0_q *)&from = *(vu0_q *)&seg->p0;
    *(vu0_q *)&to = *(vu0_q *)&seg->p1;
    blocked = 0;
    /* Up to five hits: each moby the beam passes is added to the ignore list and the line is
       cast again. */
    for (i = 0; i < 5 && coll_line(&from, &to, 0, 0, &damage); i++) {
        LaserCollHit *p = &coll_output_megabot;
        u8 *o = p->moby;

        if (o == 0 || *(s16 *)(o + 0xAA) == 0x1B92) {
            *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
            end->end_type = 1;
            if (beam->relay == 0) {
                break;
            }
            if (segment == 2 || segment == 3) {
                if (beam->w1C != 0) {
                    if (emitter[0xB0] != 0xFF && (progress_flags[level_current][emitter[0xB0]] & 0x80)) {
                        break;
                    }
                    if (beam->w34 != -1 && D_001BBB18[level_current][beam->w34]) {
                        break;
                    }
                }
                laser_relay_shut_off(beam->relay);
            }
            break;
        }
        if (*(s16 *)(o + 0xAA) == 0x192F || *(s16 *)(o + 0xAA) == 0x1930 || *(s16 *)(o + 0xAA) == 0x1A77) {
            *(vu0_q *)&from = *(vu0_q *)&p->pos;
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
            if ((beam->w24 != -1 && p->moby == moby_array + (beam->w24 << 8)) ||
                (beam->w28 != -1 && p->moby == moby_array + (beam->w28 << 8))) {
                tgt = coll_output_megabot.moby;
            }
            if (tgt == 0) {
                *(vu0_q *)&from = *(vu0_q *)&coll_output_megabot.pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_output_megabot.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &receiver_point);
            if (laser_path_reaches(seg, &receiver_point, &receiver_point)) {
                *(vu0_q *)&seg->p1 = *(vu0_q *)&receiver_point;
                beam->receiver = tgt;
                laser_receiver_set_lit(tgt, (s32)emitter, 1);
                end->end_type = 3;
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
                    1.3f * 1.3f < vec_distance_squared(t + 0x10, level_cuboids_phoenix_attack + (k << 7) + 0x30)) {
                    *(vu0_q *)&from = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
                if (beam->p30 != 0) {
                    tgt = beam->p30;
                } else if ((beam->w24 != -1 && coll_output_megabot.moby == moby_array + (beam->w24 << 8)) ||
                           (beam->w28 != -1 && coll_output_megabot.moby == moby_array + (beam->w28 << 8))) {
                    tgt = coll_output_megabot.moby;
                }
            } else {
                u8 *v = *(u8 **)(o + 0x68);
                s32 k = *(s32 *)(v + 0x13C);

                if (k != -1 && 1.3f * 1.3f < vec_distance_squared(o + 0x10, level_cuboids_phoenix_attack + (k << 7) + 0x30)) {
                    *(vu0_q *)&from = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
                tgt = 0;
                if ((beam->w24 != -1 && *(u8 **)(v + 0x12C) == moby_array + (beam->w24 << 8)) ||
                    (beam->w28 != -1 && *(u8 **)(v + 0x12C) == moby_array + (beam->w28 << 8))) {
                    tgt = *(u8 **)(v + 0x12C);
                }
            }
            if (tgt == 0) {
                *(vu0_q *)&from = *(vu0_q *)&coll_output_megabot.pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_output_megabot.moby)) {
                    break;
                }
                continue;
            }
            laser_receiver_get_point(tgt, &receiver_point);
            if (laser_path_reaches(seg, &receiver_point, &receiver_point)) {
                *(vu0_q *)&seg->p1 = *(vu0_q *)&receiver_point;
                beam->receiver = tgt;
                laser_receiver_set_lit(tgt, (s32)emitter, 1);
                end->end_type = 3;
                break;
            }
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, tgt)) {
                break;
            }
            continue;
        }
        if (*(s16 *)(o + 0xAA) == 0x185F) {
            if (o != beam->relay) {
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, o)) {
                    break;
                }
                if (segment == 0 || segment == 2) {
                    blocked = 1;
                    *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
                    break;
                }
            }
            if (beam->relay != 0 && (segment == 0 || segment == 1)) {
                end->end_type = 4;
                *(vu0_q *)&seg->p1 = *(vu0_q *)(beam->relay + 0x10);
                break;
            }
            *(vu0_q *)&from = *(vu0_q *)&coll_output_megabot.pos;
            if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_output_megabot.moby)) {
                break;
            }
            continue;
        }
        if (!(*(u16 *)(o + 0x34) & 0x4000)) {
            *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
            end->end_type = 1;
            if (beam->relay == 0) {
                break;
            }
            if (segment == 2 || segment == 3) {
                if (beam->w1C != 0) {
                    if (emitter[0xB0] != 0xFF && (progress_flags[level_current][emitter[0xB0]] & 0x80)) {
                        break;
                    }
                    if (beam->w34 != -1 && D_001BBB18[level_current][beam->w34]) {
                        break;
                    }
                }
                laser_relay_shut_off(beam->relay);
            }
            break;
        }
        if (o == hero.moby) {
            if (refractor_is_deployed() == 0) {
                if (p->moby == hero.moby && shield_charger_points_get() != 0.0f) {
                    if (segment == 0 || segment == 2) {
                        blocked = 1;
                        *(vu0_q *)&seg->p1 = *(vu0_q *)&p->pos;
                        break;
                    }
                    *(vu0_q *)&from = *(vu0_q *)&p->pos;
                    if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                        break;
                    }
                    continue;
                }
            } else {
                *(vu0_q *)&from = *(vu0_q *)&p->pos;
                if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, p->moby)) {
                    break;
                }
                continue;
            }
        }
        if (segment == 0 || segment == 2) {
            blocked = 1;
            *(vu0_q *)&seg->p1 = *(vu0_q *)&coll_output_megabot.pos;
            break;
        }
        *(vu0_q *)&from = *(vu0_q *)&coll_output_megabot.pos;
        if (!coll_ignore_list_add(laser_ignore_list, &laser_ignore_count, coll_output_megabot.moby)) {
            break;
        }
        if (coll_output_megabot.moby == hero.moby) {
            if (hero.h1DC >= 2) {
                continue;
            }
        } else if (moby_is_class_500_to_540(coll_output_megabot.moby) ||
                   (*(u8 **)(coll_output_megabot.moby + 0x24) != 0 && (*(u8 **)(coll_output_megabot.moby + 0x24))[0x46] == 0x16)) {
            if (coll_output_megabot.moby == end->moby && frame_counter - end->time < 50) {
                continue;
            }
        } else {
            u8 *y = moby_damage_record(coll_output_megabot.moby);

            if (y == 0) {
                if (coll_output_megabot.moby == end->moby && frame_counter - end->time < 50) {
                    continue;
                }
            } else if (*(u8 **)(y + 0x18) == emitter && *(s16 *)(y + 0x1C) < 49) {
                continue;
            }
        }
        end->moby = coll_output_megabot.moby;
        end->time = frame_counter;
        class_sound_play(2, 0, coll_output_megabot.moby, 0x1937);
        continue;
    }
    if (hit) {
        switch (segment) {
        case 1:
        case 3:
            if (vec3_dot(&dir, &seg->p1) < vec3_dot(&dir, &hit_point) + 0.01f) {
                hit = 0;
            }
            break;
        case 0:
        case 2:
            if (end->end_type != 5 && end->end_type != 6) {
                hit = 0;
            }
            break;
        }
        if (hit && segment == 0 && laser_redirect_ready(emitter, (u8 *)beam, 1)) {
            if (level_current == 16) {
                refractor_power_beam((s32)emitter, 50.0f);
            } else {
                refractor_power_beam((s32)emitter, 2.0f);
            }
        }
    }
    /* Segment 0 continues in segment 1, segment 2 in segment 3. */
    if (end->end_type == 5 || end->end_type == 6 || blocked) {
        if ((clip_result & 2) || blocked) {
            s32 again = 1;

            if (segment == 0) {
                segment = 1;
            } else {
                segment = 3;
            }
            vec_scale(&beam->seg[segment].p0, &dir, -0.01f);
            if (blocked != 0 || coll_line(&seg->p1, &exit_point, 0, hero_moby, 0) != 0) {
                u8 *h = coll_output_megabot.moby;

                if (h == 0 || (!(*(u16 *)(h + 0x34) & 0x4000) && *(s16 *)(h + 0xAA) != 0x1BA8 &&
                               *(s16 *)(h + 0xAA) != 0x1860 && *(s16 *)(h + 0xAA) != 0x185F)) {
                    again = 0;
                } else {
                    vec_add_ba(&beam->seg[segment].p0, &beam->seg[segment].p0, &seg->p1);
                }
            } else {
                vec_add_ba(&beam->seg[segment].p0, &beam->seg[segment].p0, &exit_point);
            }
            if (again) {
                *(vu0_q *)&beam->seg[segment].p1 = *(vu0_q *)&old_end;
                laser_l06_beam_trace(emitter, beam, segment, refracted);
            } else {
                vcopy_00347370(&beam->seg[segment].p1, &beam->seg[segment].p0);
            }
        }
    }
    coll_ignore_list_restore(laser_ignore_list, &laser_ignore_count);
    if (beam->relay != 0 && segment != 2 && segment != 3) {
        *(u16 *)(beam->relay + 0x34) |= 0x4000;
    }
    camera_moby_collision_restore(0);
}
/* localdecomp:end func_L06_00347370 */
