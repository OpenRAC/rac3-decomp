#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"

/*
 * NTSC-U version of `shuttle_fly_path`: the speed's step is the target times 1/60 where PAL's is
 * times 0.02, the maximum turn steps are 5/6 of PAL's and the accelerations (the speed's and the
 * turns') 25/36 of PAL's: per 60 Hz frame and per frame squared.
 */
/* localdecomp:start func_L05_00329BB8 */
extern struct MapPathTable *map_path_table_daxx_us[];
extern u8 *cuboids_us;
__asm__(".extern D_L05_001DC8F4, 4");
extern f32 shuttle_fly_alignment_scale_us;
__asm__(".extern D_L05_001DC8F8, 4");
extern f32 shuttle_fly_min_speed_us;
__asm__(".extern D_L05_001DC900, 4");
extern f32 shuttle_fly_look_ahead_scale_us;
__asm__(".extern D_L05_001DC904, 4");
extern f32 shuttle_fly_max_look_ahead_us;
__asm__(".extern D_L05_001DC908, 4");
extern f32 shuttle_fly_min_look_ahead_us;
extern f32 level_spline_length_get(s32, s32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fe_func_0038CE68(void *, void *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern f32 hover_ride_path_advance(ShuttleFlightVars *, struct MapPathTable *, s32 *, f32, f32);
extern void hover_ride_path_point(ShuttleFlightVars *, struct MapPathTable *, s32, void *, f32);
extern void rider_carrier_lean_from_motion(struct Moby *, ShuttleFlightVars *, void *, f32 *, f32 *);
extern f32 angle_add_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_between_us(f32, f32);

/* Flies the moby one frame along its current path towards a stop, easing speed and turning and
   banking it, and matching the stop cuboid's rotation at the ends. Returns 0 once it is at the
   end of the path and level with that rotation, otherwise 1. */
s32 shuttle_fly_path_us(struct Moby *o, ShuttleFlightVars *s) {
    vu0_v4 dir;
    vu0_v4 pos = o->position;
    vu0_v4 rot;
    vu0_v4 tgt;
    vu0_v4 d2;
    f32 tmp;
#ifdef VERSION_KR
    f32 lim;
#else
    s32 seg;
#endif
    struct MapPathTable *path = map_path_table_daxx_us[s->spline_index];
    Cuboid *t = (Cuboid *)(cuboids_us + (s->unk_90[s->unk_15C] << 7));
    f32 f = level_spline_length_get(s->spline_index, 1, s->unk_180.w, s->unk_164, 20.0f);
#ifndef VERSION_KR
    f32 g;
#endif
    f32 h;
    f32 dot;
#ifdef VERSION_KR
    f32 g;
    s32 seg;
#else
    f32 lim;
#endif
    /* Dead initialiser (sp is set again from dot below). It is the only use of the 20.0 after the
     * call, so cse gives the call's argument and this compare one pseudo that crosses the call:
     * retail's 20.0 in the saved $f20 (mov.s $f14,$f20). Flow drops the dead stores, jump2 the
     * leftover branch and its compare. Precedent: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c
     * gives a constant a second use with a dead store (velocity[2] = 0.0f) so it stays in a saved
     * register. No live form exists: retail deletes the compare in flow2, after reload. */
#ifdef VERSION_KR
    f32 sp = (((20.0f > f) == 0)) ? 20.0f : f;
#else
    f32 sp = (f < 20.0f) ? f : 20.0f;
#endif
    f32 u;
    s32 r;
    s32 end;

    if (s->unk_164 < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], &s->unk_180);
    } else {
        seg = s->unk_164;
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, &s->unk_190, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    vec_set_length_us(&dir, &dir, 1.0f);
    dot = fe_func_0038CE68(&dir, o->matrix);
    if (dot <= 0.0f) {
        sp = shuttle_fly_min_speed_us;
    } else {
        dot = dot * shuttle_fly_alignment_scale_us;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        sp = shuttle_fly_min_speed_us + (20.0f - shuttle_fly_min_speed_us) * dot;
    }
    tmp = 0.0f;
    approach_eased_us(&tmp, &s->distance, f, 0.00222222228f, 0.00222222228f, sp * NTSC_FRAME_TIME);
    r = 0;
    g = hover_ride_path_advance(s, path, &seg, s->unk_164, s->distance);
    s->unk_164 = g;
    end = 0;
    if (seg >= path->count - 1) {
#ifdef VERSION_KR
        end = 1;
#endif
        seg = path->count - 1;
        end = 1;
    }
    u = g - seg;
#ifdef VERSION_KR
    if (end && u >= 1.0f) {
        r = 1;
#else
    if (end && 1.0f <= u) {
#endif
        u = 1.0f;
        r = 1;
        s->unk_164 = g - s->distance / path->pts[seg].w;
    }
    hover_ride_path_point(s, path, seg, &o->position, u);
    rot.x = 0.0f;
    if ((rot.x < s->unk_180.w && seg == -1) || (s->unk_180.w < rot.x && seg == 0)) {
        rider_carrier_lean_from_motion(o, s, &pos, &rot.x, &rot.y);
        rot.x = angle_add_us(rot.x, t->angles.x);
        if (DEG_TO_RAD(25.0f) < rot.y) {
            rot.y = DEG_TO_RAD(25.0f);
        } else if (rot.y < -DEG_TO_RAD(25.0f)) {
            rot.y = -DEG_TO_RAD(25.0f);
        }
        rot.y = angle_add_us(rot.y, t->angles.y);
        rot.z = o->rotation.z;
    } else if (seg >= path->count - 2) {
        rider_carrier_lean_from_motion(o, s, &pos, &rot.x, &rot.y);
        rot.x = -rot.x;
        rot.y = -rot.y;
        rot.x = angle_add_us(rot.x, t->angles.x);
        if (DEG_TO_RAD(25.0f) < rot.y) {
            rot.y = DEG_TO_RAD(25.0f);
        } else if (rot.y < -DEG_TO_RAD(25.0f)) {
            rot.y = -DEG_TO_RAD(25.0f);
        }
        rot.y = angle_add_us(rot.y, t->angles.y);
        rot.z = t->angles.z;
    } else {
        lim = s->distance * shuttle_fly_look_ahead_scale_us;
        if (shuttle_fly_max_look_ahead_us < lim) {
            lim = shuttle_fly_max_look_ahead_us;
        } else if (lim < shuttle_fly_min_look_ahead_us) {
            lim = shuttle_fly_min_look_ahead_us;
        }
        h = hover_ride_path_advance(s, path, &seg, s->unk_164, lim);
        seg = h;
        hover_ride_path_point(s, path, seg, &tgt, h - seg);
        vec_sub_ab(&d2, &tgt, &o->position);
        rot.y = -fe_func_0038D160(vec_length_xy_us(&d2), d2.z);
        if (DEG_TO_RAD(25.0f) < rot.y) {
            rot.y = DEG_TO_RAD(25.0f);
        } else if (rot.y < -DEG_TO_RAD(25.0f)) {
            rot.y = -DEG_TO_RAD(25.0f);
        }
        rot.z = fe_func_0038D160(d2.x, d2.y);
    }
    angle_approach(&o->rotation.y, rot.y, &s->goal2_x, (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, 0);
    angle_approach(&o->rotation.z, rot.z, &s->goal3_x, (DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, 0);
    rot.x = angle_add_us(rot.x, s->goal3_x * s->distance * -50.0f);
    if (DEG_TO_RAD(25.0f) < rot.x) {
        rot.x = DEG_TO_RAD(25.0f);
    } else if (rot.x < -DEG_TO_RAD(25.0f)) {
        rot.x = -DEG_TO_RAD(25.0f);
    }
    angle_approach(&o->rotation.x, rot.x, &s->goal_x, (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, 0);
    rot = t->angles;
    if (0.01f < __builtin_fabsf(angle_between_us(o->rotation.x, rot.x))
        || 0.01f < __builtin_fabsf(angle_between_us(o->rotation.y, rot.y))
        || 0.01f < __builtin_fabsf(angle_between_us(o->rotation.z, rot.z))) {
        r = 0;
    }
    return r ^ 1;
}
/* localdecomp:end func_L05_00329BB8 */
