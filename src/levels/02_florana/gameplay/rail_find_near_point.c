#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/rail_find_near_point.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"

/* localdecomp:start func_L02_004BE7A8 */
typedef struct RailSpline {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 pc;
    /* 0x10 */ Vec4f q[1];
} RailSpline;
typedef struct LevelRailEntry {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 radius;
    /* 0x10 */ RailSpline *spline;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} LevelRailEntry;

extern LevelRailEntry *level_rails;
__asm__(".extern D_L02_001DE610, 16");
extern s32 level_rail_count;
__asm__(".extern D_L02_001DE614, 16");
extern LevelRailEntry *level_rails_sda;
__asm__(".extern D_001DE610_sda, 4");
extern s32 level_rail_count_sda;
__asm__(".extern D_001DE614_sda, 4");
extern struct Hero hero;
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 spline_nearest(s32, void *, void *, s32 *, f32 *, s32, f32, f32, f32);

/* Searches the level's table of splines (probably grind rails) for one passing close to
   position: within 1.7 units across and 1.5 in height. Returns 1 and gives the spline, the
   nearest point, segment, offset and the entry's flags; skip_rail is ignored and only_rail, if
   set, is the sole one tried. */
s32 rail_find_near_point(vu0_v4 *position, s32 *out_rail, vu0_v4 *out_point, s32 *out_segment, f32 *out_offset, s32 *out_flags, s32 skip_rail, s32 only_rail)
{
    vu0_v4 probe = *position;
    vu0_v4 *probe_ptr = &probe;
    s32 segment;
    f32 offset;
    s32 i;
    for (i = 0; i < level_rail_count; i++) {
        RailSpline *rail;
        if (skip_rail == 0 || level_rails[i].spline != (RailSpline *)skip_rail) {
            if (hero.body_kind == 5 && (rail = level_rails[i].spline) != 0) {
                /* With hero +0x25E4 at 5, splines whose ends meet in x (probably loops) are
                   skipped. */
                if (__builtin_fabsf(rail->q[0].x - rail->q[rail->n - 1].x) < 0.1f) continue;
            }
            if (only_rail == 0 || level_rails[i].spline == (RailSpline *)only_rail) {
                if (level_rails[i].spline->n != 0) {
                    f32 distance = vec_distance(&level_rails[i], probe_ptr);
                    if (!(level_rails[i].radius < distance)) {
                        if (spline_nearest((s32)level_rails[i].spline, probe_ptr, out_point, &segment, &offset, level_rails[i].flags, 12.0f, 10.0f, 0.0f)) {
                            if (vec_distance_xy(probe_ptr, out_point) < 1.7f) {
                                if (__builtin_fabsf(probe_ptr->z - out_point->z) < 1.5f) {
                                    *out_rail = (s32)level_rails_sda[i].spline;
                                    *out_segment = segment;
                                    *out_offset = offset;
                                    *out_flags = level_rails[i].flags;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L02_004BE7A8 */
