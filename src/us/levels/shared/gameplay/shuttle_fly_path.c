#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L05_0032A4D8 (src/levels/shared/L05_0032A4D8.c): the speed's step is
 * the target times 1/60 where PAL's is times 0.02, the maximum turn steps are 5/6 of PAL's and the
 * accelerations (the speed's and the turns') 25/36 of PAL's: per 60 Hz frame and per frame squared */
/* localdecomp:start func_L05_00329BB8 */
typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} ShuttlePath;
typedef struct {
    u8 pad0[0x90];
    s32 t90[4];
    u8 padA0[0x15C - 0xA0];
    s32 i15C;
    s32 i160;
    f32 f164;
    f32 f168;
    u8 pad16C[4];
    f32 f170;
    f32 f174;
    f32 f178;
    u8 pad17C[4];
    vu0_v4 v180;
    vu0_v4 v190;
} ShuttleFlightVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    u8 mC0[0x30];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} ShuttleMoby;
typedef struct {
    u8 pad0[0x70];
    vu0_v4 r70;
} ShuttleStopCuboid;
extern ShuttlePath *map_path_table_daxx_us[];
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
extern f32 func_L01_00474678(s32, s32, f32, f32, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CE68(void *, void *);
extern void fe_func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 hover_ride_path_advance(ShuttleFlightVars *, ShuttlePath *, s32 *, f32, f32);
extern void hover_ride_path_point(ShuttleFlightVars *, ShuttlePath *, s32, void *, f32);
extern void rider_carrier_lean_from_motion(ShuttleMoby *, ShuttleFlightVars *, void *, f32 *, f32 *);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038CED8(void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 fe_func_0038DBA0(f32, f32);

s32 shuttle_fly_path(ShuttleMoby *o, ShuttleFlightVars *s) {
    vu0_v4 dir;
    vu0_v4 pos = o->pos;
    vu0_v4 rot;
    vu0_v4 tgt;
    vu0_v4 d2;
    f32 tmp;
    s32 seg;
    ShuttlePath *path = map_path_table_daxx_us[s->i160];
    ShuttleStopCuboid *t = (ShuttleStopCuboid *)(cuboids_us + (s->t90[s->i15C] << 7));
    f32 f = func_L01_00474678(s->i160, 1, s->v180.w, s->f164, 20.0f);
    f32 g;
    f32 h;
    f32 dot;
    f32 lim;
    /* Dead initialiser (sp is set again from dot below). It is the only use of the 20.0 after the
     * call, so cse gives the call's argument and this compare one pseudo that crosses the call:
     * retail's 20.0 in the saved $f20 (mov.s $f14,$f20). Flow drops the dead stores, jump2 the
     * leftover branch and its compare. Precedent: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c
     * gives a constant a second use with a dead store (velocity[2] = 0.0f) so it stays in a saved
     * register. No live form exists: retail deletes the compare in flow2, after reload. */
    f32 sp = (f < 20.0f) ? f : 20.0f;
    f32 u;
    s32 r;
    s32 end;

    if (s->f164 < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], &s->v180);
    } else {
        seg = s->f164;
        if (seg == path->n - 1) {
            vec_sub_ba(&dir, &s->v190, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    fe_func_0038CF68(&dir, &dir, 1.0f);
    dot = fe_func_0038CE68(&dir, o->mC0);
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
    fe_func_003C41A0(&tmp, &s->f168, f, 0.00222222228f, 0.00222222228f, sp * 0.0166666675f);
    r = 0;
    g = hover_ride_path_advance(s, path, &seg, s->f164, s->f168);
    s->f164 = g;
    end = 0;
    if (seg >= path->n - 1) {
        seg = path->n - 1;
        end = 1;
    }
    u = g - seg;
    if (end && 1.0f <= u) {
        u = 1.0f;
        r = 1;
        s->f164 = g - s->f168 / path->pts[seg].w;
    }
    hover_ride_path_point(s, path, seg, &o->pos, u);
    rot.x = 0.0f;
    if ((rot.x < s->v180.w && seg == -1) || (s->v180.w < rot.x && seg == 0)) {
        rider_carrier_lean_from_motion(o, s, &pos, &rot.x, &rot.y);
        rot.x = fe_func_0038DAB8(rot.x, t->r70.x);
        if (0.43633232f < rot.y) {
            rot.y = 0.43633232f;
        } else if (rot.y < -0.43633232f) {
            rot.y = -0.43633232f;
        }
        rot.y = fe_func_0038DAB8(rot.y, t->r70.y);
        rot.z = o->fF8;
    } else if (seg >= path->n - 2) {
        rider_carrier_lean_from_motion(o, s, &pos, &rot.x, &rot.y);
        rot.x = -rot.x;
        rot.y = -rot.y;
        rot.x = fe_func_0038DAB8(rot.x, t->r70.x);
        if (0.43633232f < rot.y) {
            rot.y = 0.43633232f;
        } else if (rot.y < -0.43633232f) {
            rot.y = -0.43633232f;
        }
        rot.y = fe_func_0038DAB8(rot.y, t->r70.y);
        rot.z = t->r70.z;
    } else {
        lim = s->f168 * shuttle_fly_look_ahead_scale_us;
        if (shuttle_fly_max_look_ahead_us < lim) {
            lim = shuttle_fly_max_look_ahead_us;
        } else if (lim < shuttle_fly_min_look_ahead_us) {
            lim = shuttle_fly_min_look_ahead_us;
        }
        h = hover_ride_path_advance(s, path, &seg, s->f164, lim);
        seg = h;
        hover_ride_path_point(s, path, seg, &tgt, h - seg);
        vec_sub_ab(&d2, &tgt, &o->pos);
        rot.y = -fe_func_0038D160(fe_func_0038CED8(&d2), d2.z);
        if (0.43633232f < rot.y) {
            rot.y = 0.43633232f;
        } else if (rot.y < -0.43633232f) {
            rot.y = -0.43633232f;
        }
        rot.z = fe_func_0038D160(d2.x, d2.y);
    }
    angle_approach(&o->fF4, rot.y, &s->f174, 0.000484813703f, 0.000484813703f, 0.0872664675f, 0);
    angle_approach(&o->fF8, rot.z, &s->f178, 0.000727220555f, 0.000727220555f, 0.0872664675f, 0);
    rot.x = fe_func_0038DAB8(rot.x, s->f178 * s->f168 * -50.0f);
    if (0.43633232f < rot.x) {
        rot.x = 0.43633232f;
    } else if (rot.x < -0.43633232f) {
        rot.x = -0.43633232f;
    }
    angle_approach(&o->fF0, rot.x, &s->f170, 0.000484813703f, 0.000484813703f, 0.0872664675f, 0);
    rot = t->r70;
    if (0.01f < __builtin_fabsf(fe_func_0038DBA0(o->fF0, rot.x))
        || 0.01f < __builtin_fabsf(fe_func_0038DBA0(o->fF4, rot.y))
        || 0.01f < __builtin_fabsf(fe_func_0038DBA0(o->fF8, rot.z))) {
        r = 0;
    }
    return r ^ 1;
}
/* localdecomp:end func_L05_00329BB8 */
