#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_004E8BC8 */
#include "vu0.h"
/* A rail of the level's list (open-rac-engine docs/research/hero-controller.md, "Grinding"):
   a bounding sphere, its spline (a point count, then 16-byte points from +0x10) and its kind. */
typedef struct {
    vu0_v4 center;             /* 0x00: w is the radius */
    u8 *spline;                    /* 0x10 */
    s32 kind;                      /* 0x14 */
    u8 pad_18[0x20 - 0x18];
} LevelRail;
extern LevelRail *level_rails;
extern s32 level_rail_count;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} RailNearestSpline;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} RailNearestSplineView;


/*
 * The nearest point of any rail in the level's list to `from`, within 0.9 u horizontally (0.3
 * while standing or walking, 0.5 more and 10 u vertically while +0x1F6 is set) and 1.5 u
 * vertically, with something solid under it unless no_probe; `ignored` skips one rail, `required`
 * takes only that one, and as the disguise (body kind 5) rails whose two ends are level in x are
 * skipped. Returns 1 with the rail, the point, its segment, parameter and kind.
 */
s32 rail_nearest(vu0_q *from, s32 *out_spline, vu0_q *out_point, s32 *out_segment, f32 *out_t, s32 *out_kind, s32 ignored, s32 required, s32 no_probe)
{
    extern s32 spline_nearest(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern f32 vec_distance(vu0_v4 *, vu0_v4 *);
    extern f32 vec_distance_xy(vu0_v4 *, vu0_v4 *);
    extern u8 hero[];
    vu0_v4 position, top, bottom;
    vu0_v4 *pos = &position;
    s32 segment;
    f32 t;
    s32 i;
    *(vu0_q *)&position = *from;
    for (i = 0; i < level_rail_count; i++) {
        f32 horizontal;
        f32 vertical;
        s32 solid;
        u8 *spline;
        if (ignored && (s32)level_rails[i].spline == ignored) continue;
        if (hero[0x25E4] == 5) {
            spline = level_rails[i].spline;
            if (spline && fabs_asm(((RailNearestSpline *)spline)->unk_10 - ((RailNearestSplineView *)(spline + ((*(s32 *)spline - 1) << 4)))->unk_10) < 0.1f) continue;
        }
        if (required && (s32)level_rails[i].spline != required) continue;
        if (*(s32 *)level_rails[i].spline == 0) continue;
        if (vec_distance(&level_rails[i].center, pos) > level_rails[i].center.w) continue;
        if (!spline_nearest(level_rails[i].spline, pos, out_point, &segment, &t, level_rails[i].kind, 12.0f, 10.0f, 0.0f)) continue;
        {
            struct RailNearestRatchet *ratchet = hero;
            horizontal = 0.9f;
            vertical = 1.5f;
            if ((u32)ratchet->state_type < 2) horizontal = 0.3f; /* state type: standing or walking */
            if (ratchet->unk_1F6 != 0) {
                horizontal += 0.5f;
                vertical = 10.0f;
            }
        }
        solid = 1;
        if (!no_probe) {
            *(vu0_q *)&top = *out_point;
            *(vu0_q *)&bottom = *out_point;
            top.z += 0.25f;
            bottom.z -= 1.0f;
            if (coll_line(&top, &bottom, 2, 0, 0) == 0) solid = 0;
        }
        {
            f32 distance = vec_distance_xy(pos, (vu0_v4 *)out_point);
            f32 dz = fabs_asm(pos->z - ((vu0_v4 *)out_point)->z);
            if (distance < horizontal && dz < vertical && solid) {
                *out_spline = (s32)level_rails[i].spline;
                *out_segment = segment;
                *out_t = t;
                *out_kind = level_rails[i].kind;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004E8BC8 */
