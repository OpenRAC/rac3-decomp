#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/weapons/laser_register_gadget_hits.h"
#include "vu0.h"

/* localdecomp:start func_L04_0035B430 */
extern s32 refractor_clip_segment(void *, void *, void *, void *);
extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
extern void laser_receiver_get_point(u8 *a0, void *out);
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_L04_001DD518, 8");
extern s32 laser_refractor_style_table[2];
extern s32 laser_redirected_style_table_marcadia[2];

/* Reports the beams that hit the gadget's sphere: clips the first beam, and the redirected one
   when there is a relay, and registers each with its hit point and style. With a target moby it
   also re-aims the redirect direction at it. */
void laser_register_gadget_hits(void *moby, u8 *pvars) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 entry;
    vu0_v4 exit;
    s32 sides;

    *(vu0_q *)&start = *(vu0_q *)(pvars + 0x50);
    if (*(s32 *)(pvars + 0xA0) == 1) {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x90);
    } else {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x60);
    }
    sides = refractor_clip_segment(&start, &end, &entry, &exit);
    if (sides == 0 && *(s32 *)(pvars + 0x110) == 5) {
        *(vu0_q *)&entry = *(vu0_q *)(pvars + 0x60);
        sides = 1;
    }
    if (sides != 0 && sides != 2) {
        refractor_set_incoming_beam(moby, 0, laser_refractor_style_table[sides], &start, &entry, -1);
        *(s32 *)pvars = 1;
    }
    if (*(s32 *)(pvars + 4) != 0) {
        *(vu0_q *)&start = *(vu0_q *)(pvars + 0xB0);
        if (*(s32 *)(pvars + 0x100) == 1) {
            *(vu0_q *)&end = *(vu0_q *)(pvars + 0xF0);
        } else {
            *(vu0_q *)&end = *(vu0_q *)(pvars + 0xC0);
        }
        sides = refractor_clip_segment(&start, &end, &entry, &exit);
        if (sides != 0 && sides != 2) {
            refractor_set_incoming_beam(moby, 2, laser_redirected_style_table_marcadia[sides], &start, &entry, -1);
            *(s32 *)pvars = 1;
        }
        if (*(s32 *)(pvars + 8) != 0) {
            laser_receiver_get_point(*(u8 **)(pvars + 8), &end);
            vec_sub_ab(pvars + 0x150, &end, &start);
            vec_set_length(pvars + 0x150, pvars + 0x150, 1.0f);
        }
    }
}
/* localdecomp:end func_L04_0035B430 */

/* localdecomp:start func_L04_0035B5D8 */
extern s32 laser_gadget_get_surface(void *, void *);
extern s32 laser_gadget_get_direction(void *);
extern void matrix_invert_rotation(void *, void *);
extern s32 refractor_clip_segment(void *, void *, void *, void *);
extern f32 segment_closest_point(void *, void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 segment_intersect_xy(void *, void *, void *, void *, f32 *);
typedef union { u8 b[0x2600]; void *ptr[0x980]; } LaserHeroView;
extern u8 hero[];
extern s32 level_current;

/* Works out in out the point where the beam meets the gadget to be redirected: clips the beam to
   the gadget's sphere and intersects it with the gadget's facing in the hero's frame. Without a
   sphere hit it is the closest point of the beam to the gadget; level 11 uses the entry point. */
void laser_redirect_point(void *moby, u8 *pvars, vu0_v4 *out) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 gadget_pos;
    vu0_v4 gadget_dir;
    vu0_v4 entry;
    vu0_v4 exit;
    vu0_v4 along;
    vu0_v4 plane_a;
    vu0_v4 plane_b;
    vu0_v4 hero_axes[3];
    vu0_v4 raw_entry;
    f32 t;
    s32 r;

    *(vu0_q *)&start = *(vu0_q *)(pvars + 0x50);
    if (*(s32 *)(pvars + 0xA0) == 1) {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x90);
    } else {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x60);
    }
    laser_gadget_get_surface(&gadget_pos, &gadget_dir);
    laser_gadget_get_direction(&gadget_dir);
    matrix_invert_rotation(hero_axes, (u8 *)((LaserHeroView *)hero)->ptr[0x25C0 / 4] + 0xC0);
    r = refractor_clip_segment(&start, &end, &entry, &exit);
    *(vu0_q *)&raw_entry = *(vu0_q *)&entry;
    if (r == 0) {
        segment_closest_point(out, &start, &end, &gadget_pos);
        return;
    }
    if ((r ^ 1) & 1) {
        *(vu0_q *)&entry = *(vu0_q *)&start;
    }
    if (!(r & 2)) {
        *(vu0_q *)&exit = *(vu0_q *)&end;
    }
    vec_rotate_by_matrix(&entry, &entry, hero_axes);
    vec_rotate_by_matrix(&exit, &exit, hero_axes);
    vec_rotate_by_matrix(&gadget_pos, &gadget_pos, hero_axes);
    vec_rotate_by_matrix(&gadget_dir, &gadget_dir, hero_axes);
    vec_scale(&plane_a, &gadget_dir, -5.0f);
    vec_add_ab(&plane_a, &plane_a, &gadget_pos);
    vec_scale(&plane_b, &gadget_dir, 5.0f);
    vec_add_ab(&plane_b, &plane_b, &gadget_pos);
    if (segment_intersect_xy(&entry, &exit, &plane_a, &plane_b, &t) != 0) {
        vec_sub_ab(&along, &exit, &entry);
        vec_scale(out, &along, t);
        vec_add_ab(out, out, &entry);
    } else if (t <= 0.0f) {
        *(vu0_q *)out = *(vu0_q *)&entry;
    } else {
        *(vu0_q *)out = *(vu0_q *)&exit;
    }
    vec_rotate_by_matrix(out, out, (u8 *)((LaserHeroView *)hero)->ptr[0x25C0 / 4] + 0xC0);
    if (level_current == 0xB) {
        *(vu0_q *)out = *(vu0_q *)&raw_entry;
    }
}
/* localdecomp:end func_L04_0035B5D8 */

/* localdecomp:start func_L04_0035B838 */
extern s32 laser_gadget_is_deflecting(void *);
extern f32 vec_distance(void *, void *);
extern u8 item_weapon_rows[];

/* Returns 1 when the gadget is redirecting this emitter's beam (or force is set) and the relay
   is more than 1.2 units from the redirect point, or there is no relay. */
s32 laser_redirect_ready(void *moby, u8 *pvars, s32 force) {
    vu0_v4 point;
    f32 distance;

    if (!((*(s32 *)(hero + 0x25C4) == 1 || item_weapon_rows[0x1434] != 0) && laser_gadget_is_deflecting(moby) != 0)) {
        if (force == 0) {
            return 0;
        }
    }
    if (*(u8 **)(pvars + 4) != 0) {
        laser_redirect_point(moby, pvars, &point);
        distance = vec_distance(*(u8 **)(pvars + 4) + 0x10, &point);
    } else {
        distance = 2.4f;
    }
    return 1.2f < distance;
}
/* localdecomp:end func_L04_0035B838 */

/* localdecomp:start func_L04_0035B908 */
typedef int u128_35A960 __attribute__((mode(TI)));

typedef struct {
    u128_35A960 a;
    u128_35A960 b;
    s32 active;
} LaserBeamSegment;

extern s32 line_sound_out_of_range(u128_35A960 *, u128_35A960 *, f32);
extern u32 line_sound_create_empty(void);
extern s32 line_sound_set_source(u32, s32, s32, s32);
extern void line_sound_set_radius(u32, f32);
extern void line_sound_set_ends(u32, u128_35A960 *, u128_35A960 *);
extern void line_sound_release(u32);

/* Keeps the looping positional sound of one beam (its two halves p and q) along its visible
   length: creates it when the line comes within 24 units of the camera, moves it, and frees it
   when too far or both halves are off. */
void laser_beam_sound_update(s32 moby, LaserBeamSegment *beam, LaserBeamSegment *beam_after, u32 *handle) {
    u128_35A960 ends[2];
    u32 new_handle;

    if (beam->active == 1 || beam_after->active == 1) {
        if (beam->active == 1) {
            ends[0] = beam->a;
            if (beam_after->active == 1) {
                ends[1] = beam_after->b;
            } else {
                ends[1] = beam->b;
            }
        } else {
            ends[0] = beam_after->a;
            ends[1] = beam_after->b;
        }
        if (*handle == 0xFFFFFFFF) {
            if (line_sound_out_of_range(&ends[0], &ends[1], 24.0f) == 0) {
                new_handle = line_sound_create_empty();
                *handle = new_handle;
                line_sound_set_source(new_handle, 0, moby, 6455);
                line_sound_set_radius(*handle, 24.0f);
                line_sound_set_ends(*handle, &ends[0], &ends[1]);
            }
        } else if (line_sound_out_of_range(&ends[0], &ends[1], 24.0f) == 0) {
            line_sound_set_ends(*handle, &ends[0], &ends[1]);
        } else {
            line_sound_release(*handle);
            *handle = 0xFFFFFFFF;
        }
    } else if (*handle != 0xFFFFFFFF) {
        line_sound_release(*handle);
        *handle = 0xFFFFFFFF;
    }
}
/* localdecomp:end func_L04_0035B908 */

/* localdecomp:start func_L04_0035BA58 */
extern s32 moby_is_triggered(void *);
extern s32 timer_tick(void *);
extern s32 laser_relay_is_shutting_off(u8 *);
extern void annihilator_v5_update_0035BA58(void *);
extern void laser_relay_shut_off(u8 *);
extern void laser_beam_switch_off(void *, void *);
extern u8 *moby_array;
extern s32 frame_counter;

typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } LaserBeamHitState;
typedef struct { u8 b[0x30]; } LaserBeamSlot;
typedef struct {
    s32 w0;
    u8 *w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 pad20[3];
    s32 w2C;
    u8 pad30[0x20];
    LaserBeamSlot q[4];
    LaserBeamHitState p[4];
} LaserEmitterVars;

/* Updates whether the emitter is on from its up to two switch mobys and returns it. A change
   waits 30 frames; turning off also drops the relay moby and fades all four beams. With the
   latch flag set the switches are forgotten after the first change. */
s32 laser_emitter_switch_update(void *moby, LaserEmitterVars *pvars) {
    s32 all_triggered;
    s32 i;
    s32 switch_a;
    s32 none;
    LaserBeamHitState *hit;
    LaserBeamSlot *beam;
    none = -1;
    switch_a = pvars->wC;
    if (switch_a == none && pvars->w10 == none) {
        return pvars->w18;
    }
    all_triggered = 1;
    if (switch_a != none && moby_is_triggered(moby_array + (switch_a << 8)) == 0) {
        all_triggered = 0;
    }
    if (pvars->w10 != none && moby_is_triggered(moby_array + (pvars->w10 << 8)) == 0) {
        all_triggered = 0;
    }
    if (all_triggered == pvars->w14) {
        if (pvars->w18 != 0) {
            if (pvars->w2C == 0) {
                pvars->w2C = 30;
            }
            if (timer_tick(&pvars->w2C) != 0) {
                if (pvars->w4 != 0) {
                    if (laser_relay_is_shutting_off(pvars->w4) != 0) {
                        annihilator_v5_update_0035BA58(pvars->w4);
                        pvars->w4 = 0;
                    } else {
                        laser_relay_shut_off(pvars->w4);
                    }
                }
                beam = pvars->q;
                hit = pvars->p;
                for (i = 0; i < 4; i++, beam++, hit++) {
                    if (hit->w4 < frame_counter) {
                        laser_beam_switch_off(beam, hit);
                    }
                }
                pvars->w18 = 0;
            }
        } else {
            pvars->w2C = 0;
            if (pvars->w4 != 0 && laser_relay_is_shutting_off(pvars->w4) != 0) {
                annihilator_v5_update_0035BA58(pvars->w4);
                pvars->w4 = 0;
            }
        }
    } else if (pvars->w18 == 0) {
        if (pvars->w2C == 0) {
            pvars->w2C = 30;
        }
        if (timer_tick(&pvars->w2C) != 0) {
            pvars->w18 = 1;
        }
    } else {
        pvars->w2C = 0;
    }
    if (pvars->w1C != 0 && pvars->w18 != pvars->w14) {
        pvars->wC = -1;
        pvars->w10 = -1;
    }
    return pvars->w18;
}
/* localdecomp:end func_L04_0035BA58 */

/* localdecomp:start func_L04_0035BC10 */
extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
extern void refractor_power_beam(void *, f32);
extern void laser_receiver_set_lit(void *, void *, s32);
extern s32 laser_relay_is_shutting_off(u8 *);
extern void annihilator_v5_update_0035BC10(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void segment_clip_positive(void *, void *);
extern void laser_l04_beam_trace(void *, void *, s32, s32);
extern u8 *laser_gadget_get_hit_moby(void *);
extern f32 vec_distance_squared(void *, void *);
extern void laser_gadget_get_target_point(void *);
extern void vec_set_length(void *, void *, f32);
extern void laser_receiver_get_point(u8 *a0, void *out);
extern s32 laser_path_reaches(void *, void *, void *);
extern void laser_relay_shut_off(u8 *);
extern u8 *laser_relay_spawn(void *);
extern void laser_gadget_reset_deflection(void *, void *);
extern void laser_beam_switch_off(void *, void *);
extern void laser_register_gadget_hits(void *, u8 *);
extern void laser_update_draw_distance(u8 *, u8 *);
extern s32 level_current;
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 progress_flags[];
extern u8 D_001BBB18[];
extern u8 *cuboid_table;
extern s32 frame_counter;
extern f32 laser_relay_width_scale;

/* Per-frame work of a laser emitter: clears last frame's effect on the gadget and target, traces
   the main beam, lets the gadget redirect it into a receiver (class 0x1860), traces the
   redirected beam from the relay, then updates sounds, gadget hits and draw distance. */
void laser_emitter_trace(u8 *moby, u8 *pvars) {
    vu0_v4 relay_pos;
    vu0_v4 aim_point;
    vu0_v4 aim_dir;
    u8 *beam;
    u8 *receiver;
    u8 *hits;
    u8 *first_hits;
    u8 *other;
    s32 redirect;
    s32 chk;
    s32 i;
    f32 f;
    u8 *p2;

    if (*(s32 *)pvars != 0) {
        refractor_set_incoming_beam(moby, -1, 0, moby + 0x10, moby + 0x10, -1);
        refractor_power_beam(moby, 0.0f);
        *(s32 *)pvars = 0;
    }
    if (*(u8 **)(pvars + 8) != 0) {
        laser_receiver_set_lit(*(u8 **)(pvars + 8), moby, 0);
        *(s32 *)(pvars + 8) = 0;
    }
    if (laser_emitter_switch_update(moby, (LaserEmitterVars *)pvars) == 0) {
        laser_beam_sound_update((s32)moby, (LaserBeamSegment *)(pvars + 0x50), (LaserBeamSegment *)(pvars + 0x80), (u32 *)(pvars + 0x40));
        laser_beam_sound_update((s32)moby, (LaserBeamSegment *)(pvars + 0xB0), (LaserBeamSegment *)(pvars + 0xE0), (u32 *)(pvars + 0x44));
        return;
    }
    if (*(u8 **)(pvars + 4) != 0 && laser_relay_is_shutting_off(*(u8 **)(pvars + 4)) != 0) {
        annihilator_v5_update_0035BC10(*(u8 **)(pvars + 4));
        *(s32 *)(pvars + 4) = 0;
    }
    i = -1;
    if (*(s32 *)(pvars + 0x4C) == i) {
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    }
    beam = pvars + 0x50;
    first_hits = pvars + 0x110;
    if (*(s32 *)(pvars + 0x20) == i) {
        vec_scale(beam, moby + 0xC0, 0.33f);
    } else if (*(s32 *)(pvars + 0x20) != 0) {
        vec_scale(beam, moby + 0xC0, 0.23f);
    } else {
        vec_scale(beam, moby + 0xC0, 0.33f);
    }
    vec_add_ab(beam, beam, moby + 0x10);
    p2 = beam + 0x10;
    f = level_current == 0xB ? 80.0f : 40.0f;
    vec_scale(p2, moby + 0xC0, f);
    vec_add_ba(p2, p2, moby + 0x10);
    segment_clip_positive(moby + 0x10, p2);
    laser_l04_beam_trace(moby, pvars, 0, 0);
    if (laser_redirect_ready(moby, pvars, 0) != 0) {
        redirect = 0;
        receiver = laser_gadget_get_hit_moby(moby);
        if (receiver != 0 && *(s16 *)(receiver + 0xAA) == 0x1860 && receiver != *(u8 **)(pvars + 8)) {
            if (*(s32 *)(*(u8 **)(receiver + 0x68) + 4) != -1) {
                redirect = 1;
            } else {
                other = *(u8 **)(*(u8 **)(receiver + 0xB8) + 0x68);
                if (vec_distance_squared(other + 0x2C0, cuboid_table + (*(s32 *)(other + 0x13C) << 7) + 0x30) < 0.25f) {
                    redirect = 1;
                }
            }
        }
        chk = redirect != 0;
        if (redirect != 0) {
            laser_redirect_point(moby, pvars, &relay_pos);
            laser_gadget_get_target_point(&aim_point);
            vec_sub_ab(&aim_dir, &aim_point, &relay_pos);
            vec_set_length(&aim_dir, &aim_dir, 1.0f);
            if (receiver != 0) {
                laser_receiver_get_point(receiver, &aim_point);
                vec_sub_ab(&aim_dir, &aim_point, &relay_pos);
                vec_set_length(&aim_dir, &aim_dir, 1.0f);
            }
            if (chk) {
                if (laser_path_reaches(&relay_pos, &aim_point, &aim_point) == 0) {
                    redirect = 0;
                }
            }
            if (redirect != 0) {
                if (*(u8 **)(pvars + 4) != 0) {
                    laser_relay_shut_off(*(u8 **)(pvars + 4));
                }
                *(u8 **)(pvars + 4) = laser_relay_spawn(&relay_pos);
                *(vu0_q *)(pvars + 0x150) = *(vu0_q *)&aim_dir;
                if (receiver != 0 && *(s32 *)(*(u8 **)(receiver + 0x68) + 4) == -1) {
                    *(u8 **)(pvars + 0x30) = receiver;
                }
                *(s32 *)(pvars + 0x110) = 4;
                laser_gadget_reset_deflection(moby, &relay_pos);
                if (*(u8 **)(pvars + 8) != 0) {
                    laser_receiver_set_lit(*(u8 **)(pvars + 8), moby, 0);
                    *(s32 *)(pvars + 8) = 0;
                }
            }
        }
    }
    if (*(u8 **)(pvars + 4) != 0) {
        beam = pvars + 0xB0;
        if (*(s32 *)(pvars + 0x110) != 4 && *(s32 *)(pvars + 0x120) != 4) {
            if (*(s32 *)(pvars + 0x1C) == 0
               || ((moby[0xB0] == 0xFF || (progress_flags[moby[0xB0] + (level_current_sda << 4)] & 0x80) == 0)
                   && (*(s32 *)(pvars + 0x34) == -1 || D_001BBB18[*(s32 *)(pvars + 0x34) + (level_current_sda << 3)] == 0))) {
                laser_relay_shut_off(*(u8 **)(pvars + 4));
            }
        } else {
            *(vu0_q *)beam = *(vu0_q *)(*(u8 **)(pvars + 4) + 0x10);
            vec_scale(beam + 0x10, pvars + 0x150, level_current == 0xB ? 80.0f : 40.0f);
            vec_add_ab(beam + 0x10, beam + 0x10, beam);
            segment_clip_positive(beam, beam + 0x10);
            laser_l04_beam_trace(moby, pvars, 2, 0);
        }
    }
    beam = pvars + 0x50;
    hits = first_hits;
    for (i = 0; i < 4; i++, beam += 0x30, hits += 0x10) {
        if (*(s32 *)(hits + 4) < frame_counter) {
            laser_beam_switch_off(beam, hits);
        }
    }
    laser_beam_sound_update((s32)moby, (LaserBeamSegment *)(pvars + 0x50), (LaserBeamSegment *)(pvars + 0x80), (u32 *)(pvars + 0x40));
    laser_beam_sound_update((s32)moby, (LaserBeamSegment *)(pvars + 0xB0), (LaserBeamSegment *)(pvars + 0xE0), (u32 *)(pvars + 0x44));
    if (*(u8 **)(pvars + 4) != 0) {
        other = *(u8 **)(pvars + 4);
        if (*(s32 *)(pvars + 0xA0) == 1) {
            *(f32 *)(other + 0x2C) = *(f32 *)(*(u8 **)(other + 0x24) + 0x24) * 1.5f * laser_relay_width_scale;
        } else {
            *(f32 *)(other + 0x2C) = *(f32 *)(*(u8 **)(other + 0x24) + 0x24) * 1.5f;
        }
    }
    laser_register_gadget_hits(moby, pvars);
    laser_update_draw_distance(moby, pvars);
}
/* localdecomp:end func_L04_0035BC10 */

/* localdecomp:start func_L04_0035C1B8 */
#include "vu0.h"
extern f32 vec_distance_squared(void *, void *);
__asm__(".extern D_L04_001DD4E8, 4");
__asm__(".extern D_L04_001DD4EC, 4");
__asm__(".extern D_L04_001DD4F0, 4");
__asm__(".extern D_L04_001DD4F4, 4");
extern f32 laser_emitter_update_dist_margin;
extern s32 laser_emitter_update_dist_max;
extern f32 laser_emitter_draw_dist;
extern s32 laser_emitter_draw_dist_max;

/* Sets the emitter's update distance (+0x30) and draw distance (+0x32) from the farthest end of
   its live beams, each capped by a tunable. */
void laser_update_draw_distance(u8 *moby, u8 *pvars) {
    f32 farthest;
    f32 d;
    s32 i;
    u8 *beam;

    farthest = 0.0f;
    beam = pvars + 0x50;
    for (i = 3; i >= 0; i--) {
        if (*(s32 *)(beam + 0x20) != 0) {
            d = vec_distance_squared(moby + 0x10, beam + 0x10);
            if (farthest < d) {
                farthest = d;
            }
        }
        beam += 0x30;
    }
    if (farthest > 0.0f) {
        s32 v1;
        s32 v2;

        farthest = sqrt_asm(farthest) + 0.99f;
        v1 = (s32)(farthest + laser_emitter_update_dist_margin);
        if (v1 > laser_emitter_update_dist_max) {
            v1 = laser_emitter_update_dist_max;
        }
        moby[0x30] = v1;
        v2 = (s32)(farthest + laser_emitter_draw_dist);
        if (v2 > laser_emitter_draw_dist_max) {
            v2 = laser_emitter_draw_dist_max;
        }
        *(s16 *)(moby + 0x32) = v2;
    } else {
        moby[0x30] = laser_emitter_update_dist_max;
        *(s16 *)(moby + 0x32) = 0;
    }
}
/* localdecomp:end func_L04_0035C1B8 */

/* localdecomp:start func_L04_0035C2B0 */
#include "vu0.h"
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance_squared_0035C2B0(void *, void *);
extern u8 camera_transform_marcadia_0035C2B0[];
__asm__(".extern D_L04_001DD4F0_0035C2B0, 4");
extern f32 laser_emitter_draw_dist_0035C2B0;

/* Writes 1 to a1 when the sphere of radius w at a0 is in view and within draw distance of the
   camera, else 0; a2 gets the fade, 0 up close rising to 1 over the last 4 units. */
void laser_point_visibility(void *point, void *visible, void *fade, f32 radius) {
    vu0_v4 sphere;
    f32 dist_sq;
    f32 fade_start;

    sphere = *(vu0_v4 *)point;
    sphere.w = radius;
    if (sphere_frustum_classify(&sphere, laser_emitter_draw_dist_0035C2B0) == -1) {
        *(s32 *)visible = 0;
        *(f32 *)fade = 1.0f;
        return;
    }
    dist_sq = vec_distance_squared_0035C2B0(camera_transform_marcadia_0035C2B0, point);
    if (laser_emitter_draw_dist_0035C2B0 * laser_emitter_draw_dist_0035C2B0 < dist_sq) {
        *(s32 *)visible = 0;
        *(f32 *)fade = 1.0f;
        return;
    }
    *(s32 *)visible = 1;
    fade_start = laser_emitter_draw_dist_0035C2B0 - 4.0f;
    if (fade_start * fade_start < dist_sq) {
        dist_sq = sqrt_asm(dist_sq) - fade_start;
        *(f32 *)fade = dist_sq * 0.25f;
    } else {
        *(f32 *)fade = 0.0f;
    }
}
/* localdecomp:end func_L04_0035C2B0 */

/* localdecomp:start func_L04_0035C398 */
typedef struct { s32 a; f32 b; s32 c; f32 d; } LaserBeamEndVisibility;
typedef struct { u8 pad0[4]; s32 f4; u8 pad8[0x98]; s32 fA0; } LaserEmitterGlowVars;
__asm__(".extern D_L04_001DD508, 8");
extern f32 laser_beam_widths[2];
extern void laser_point_visibility(void *, void *, void *, f32);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 colour_lerp(f32, s32, s32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draws the glow billboards at the ends of beam n (0 to 3), faded by distance: red for beams 0
   and 1, blue for 2 and 3. Which ends get one depends on the beam and whether there is a relay. */
void laser_draw_end_glows(LaserEmitterGlowVars *pvars, s32 n) {
    LaserBeamEndVisibility vis;
    u8 *beam = (u8 *)pvars + (n * 0x30 + 0x50);
    f32 size = laser_beam_widths[n] * 0.225f;
    s32 color;

    laser_point_visibility(beam, &vis.a, &vis.b, size);
    laser_point_visibility(beam + 0x10, &vis.c, &vis.d, size);
    packet_set_gs_register(0x47, 0x53001);
    if (n == 0) {
        if (pvars->fA0 == 1 || pvars->f4 == 0) {
            if (vis.c != 0) {
                color = colour_lerp(vis.d, 0xFF3020FF, 0xFF000000);
                fx_billboard(beam + 0x10, 0x39, color, 1, size + size, size, rand_angle());
                color = colour_lerp(vis.d, 0x4F3020FF, 0xFF000000);
                fx_billboard(beam + 0x10, 0x39, color, 1, size * 2.5f, size, rand_angle());
                color = colour_lerp(vis.d, 0x606040FF, 0xFF000000);
                fx_billboard(beam + 0x10, 0x31, color, 1, size * 3.0f, size, rand_angle());
            }
        }
    }
    if (n == 1) {
        if (vis.a != 0) {
            color = colour_lerp(vis.b, 0xFF3020FF, 0xFF000000);
            fx_billboard(beam, 0x39, color, 1, size + size, size, rand_angle());
            color = colour_lerp(vis.b, 0x4F3020FF, 0xFF000000);
            fx_billboard(beam, 0x39, color, 1, size * 2.5f, size, rand_angle());
            color = colour_lerp(vis.b, 0x606040FF, 0xFF000000);
            fx_billboard(beam, 0x31, color, 1, size * 3.0f, size, rand_angle());
        }
        if (pvars->f4 == 0) {
            if (vis.c != 0) {
                color = colour_lerp(vis.d, 0xFF3020FF, 0xFF000000);
                fx_billboard(beam + 0x10, 0x39, color, 1, size + size, size, rand_angle());
                color = colour_lerp(vis.d, 0x4F3020FF, 0xFF000000);
                fx_billboard(beam + 0x10, 0x39, color, 1, size * 2.5f, size, rand_angle());
                color = colour_lerp(vis.d, 0x606040FF, 0xFF000000);
                fx_billboard(beam + 0x10, 0x31, color, 1, size * 3.0f, size, rand_angle());
            }
        }
    }
    if (n == 2) {
        if (vis.c != 0) {
            color = colour_lerp(vis.d, 0xFFFF2040, 0xFF000000);
            fx_billboard(beam + 0x10, 0x39, color, 1, size + size, size, rand_angle());
            color = colour_lerp(vis.d, 0x4FFF2040, 0xFF000000);
            fx_billboard(beam + 0x10, 0x39, color, 1, size * 2.5f, size, rand_angle());
            color = colour_lerp(vis.d, 0x60FF4060, 0xFF000000);
            fx_billboard(beam + 0x10, 0x31, color, 1, size * 3.0f, size, rand_angle());
        }
    }
    if (n == 3) {
        if (vis.a != 0) {
            color = colour_lerp(vis.b, 0xFFFF2040, 0xFF000000);
            fx_billboard(beam, 0x39, color, 1, size + size, size, rand_angle());
            color = colour_lerp(vis.b, 0x4FFF2040, 0xFF000000);
            fx_billboard(beam, 0x39, color, 1, size * 2.5f, size, rand_angle());
            color = colour_lerp(vis.b, 0x60FF4060, 0xFF000000);
            fx_billboard(beam, 0x31, color, 1, size * 3.0f, size, rand_angle());
        }
        if (vis.c != 0) {
            color = colour_lerp(vis.d, 0xFFFF2040, 0xFF000000);
            fx_billboard(beam + 0x10, 0x39, color, 1, size + size, size, rand_angle());
            color = colour_lerp(vis.d, 0x4FFF2040, 0xFF000000);
            fx_billboard(beam + 0x10, 0x39, color, 1, size * 2.5f, size, rand_angle());
            color = colour_lerp(vis.d, 0x60FF4060, 0xFF000000);
            fx_billboard(beam + 0x10, 0x31, color, 1, size * 3.0f, size, rand_angle());
        }
    }
}
/* localdecomp:end func_L04_0035C398 */

/* localdecomp:start func_L04_0035C9C8 */
#include "vu0.h"
typedef struct {
    vu0_v4 a;
    vu0_v4 b;
    s32 state;
    s32 time;
    u8 pad28[8];
} LaserBeamDrawEntry;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[0x2C];
    LaserBeamDrawEntry items[4];
} LaserEmitterDrawVars;
typedef struct {
    s32 f30;
    s32 f34;
    f32 f38;
    s32 col0;
    s32 col1;
    f32 size;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
} LaserRingParams;
extern f32 vec_distance(void *, void *);
extern f32 segment_closest_point(void *, void *, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 colour_lerp(f32, s32, s32);
extern s32 colour_lerp_0035C9C8(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern void fx_beam_rings(void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern u8 camera_transform_marcadia[];
extern s32 frame_counter;
__asm__(".extern D_L04_001DD4F0, 4");
extern f32 laser_emitter_draw_dist;
__asm__(".extern D_L04_001DD4F8, 8");
extern s32 laser_beam_colors[2];
__asm__(".extern D_L04_001DD508, 8");
extern f32 laser_beam_widths[2];

/* Draw callback of a laser emitter: draws each visible beam as fading rings, then the end glows
   of the live beams and the glow at the emitter's muzzle. Does nothing when the emitter is off
   and its main beam has stopped fading, or beyond its draw distance. */
void laser_emitter_draw(u8 *moby) {
    vu0_v4 closest;
    vu0_v4 muzzle;
    vu0_v4 sphere;
    LaserRingParams ring_params;
    vu0_v4 muzzle_step;
    LaserEmitterDrawVars *pvars;
    LaserBeamDrawEntry *beam;
    f32 camera_dist;
    f32 dist_sq;
    f32 t;
    f32 f1;
    f32 f2;
    s32 i;
    s32 r;

    pvars = *(LaserEmitterDrawVars **)(moby + 0x68);
    if (pvars->f18 == 0) {
        beam = pvars->items;
        if (beam->state != 1) {
            if (beam->state != 2) {
                return;
            }
            if (frame_counter - beam->time >= 8) {
                return;
            }
        }
    }
    camera_dist = vec_distance(camera_transform_marcadia, moby + 0x10);
    if ((f32)*(s16 *)(moby + 0x32) < camera_dist) {
        return;
    }
    ring_params.f30 = 10;
    ring_params.f34 = 8;
    ring_params.f38 = 1.25f;
    ring_params.f50 = 0.06f;
    ring_params.f54 = 0.05f;
    ring_params.f58 = 0.2f;
    ring_params.f5C = 0.6f;
    ring_params.f60 = 1.2f;
    ring_params.f64 = 15;
    ring_params.f68 = 15.0f;
    ring_params.f6C = 20.0f;
    ring_params.f70 = 0;
    ring_params.f74 = 0;
    ring_params.f78 = 0;
    ring_params.f7C = 0x45;
    beam = pvars->items;
    for (i = 0; i < 4; i++, beam++) {
        segment_closest_point(&closest, &beam->a, &beam->b, camera_transform_marcadia);
        dist_sq = vec_distance_squared(&closest, camera_transform_marcadia);
        if (laser_emitter_draw_dist * laser_emitter_draw_dist < dist_sq) {
            continue;
        }
        vec3_lerp(&sphere, &beam->a, &beam->b, 0.5f);
        sphere.w = vec_distance(&beam->a, &beam->b) * 0.5f;
        if (sphere_frustum_classify(&sphere, laser_emitter_draw_dist) == -1) {
            continue;
        }
        ring_params.col0 = laser_beam_colors[i];
        ring_params.col1 = colour_lerp_0035C9C8(0xFF000000, ring_params.col0, 0.5f);
        t = laser_emitter_draw_dist - 4.0f;
        if (t * t < dist_sq) {
            f32 k;

            dist_sq = sqrt_asm(dist_sq) - t;
            k = dist_sq * 0.25f;
            ring_params.col0 = colour_lerp_0035C9C8(ring_params.col0, 0xFF000000, k);
            ring_params.col1 = colour_lerp_0035C9C8(ring_params.col1, 0xFF000000, k);
        }
        ring_params.size = laser_beam_widths[i] * 0.225f * rand_range(1.0f, 1.0375f);
        if (pvars->items[1].state == 1) {
            if (i == 2) {
                ring_params.size *= 0.6f;
            } else if (i == 3) {
                ring_params.size *= 0.6f;
            }
        }
        if (i == 0) {
            ring_params.f48 = 0.5f;
            ring_params.f4C = 0.55f;
        } else {
            ring_params.f48 = 1.0f;
            ring_params.f4C = 0.0f;
        }
        fx_beam_rings((u8 *)pvars + (i * 0x30 + 0x50), &ring_params);
    }
    packet_set_gs_register(0x47, 0x513F1);
    beam = pvars->items;
    for (i = 0; i < 4; i++, beam++) {
        if (beam->state == 1) {
            laser_draw_end_glows((LaserEmitterGlowVars *)pvars, i);
        }
    }
    if (camera_dist < laser_emitter_draw_dist) {
        *(vu0_q *)&sphere = *(vu0_q *)(moby + 0x10);
        sphere.w = 2.0f;
        if (sphere_frustum_classify(&sphere, laser_emitter_draw_dist) == -1) {
            return;
        }
        r = pvars->f20;
        if (r == -1) {
            vec_scale(&muzzle, moby + 0xC0, 0.25f);
        } else if (r != 0) {
            vec_scale(&muzzle, moby + 0xC0, 0.35f);
        } else {
            vec_scale(&muzzle, moby + 0xC0, 0.45f);
        }
        vec_add_ba(&muzzle, &muzzle, moby + 0x10);
        f1 = rand_range(1.0f, 1.0375f) * 0.45f;
        fx_billboard(&muzzle, 0x39, 0x302020FF, 1, f1, 0.3f, rand_angle());
        if (pvars->f20 < 0) {
            return;
        }
        vec_scale(&muzzle_step, moby + 0xC0, 0.35f);
        vec_add_ab(&muzzle, &muzzle_step, &muzzle);
        f2 = rand_range(1.0f, 1.0375f) * 0.33749998f;
        fx_billboard(&muzzle, 0x39, 0x302020FF, 1, f2, 0.3f, rand_angle());
    }
}
/* localdecomp:end func_L04_0035C9C8 */
