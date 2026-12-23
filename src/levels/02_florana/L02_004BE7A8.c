#include "common.h"

/* localdecomp:start func_L02_004BE7A8 */
typedef struct V4_4BE7A8 { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4BE7A8;
typedef struct Q_4BE7A8 { f32 x, y, z, w; } Q_4BE7A8;
typedef struct L_4BE7A8 { s32 n; s32 p4, p8, pc; Q_4BE7A8 q[1]; } L_4BE7A8;
typedef struct E_4BE7A8 { s32 f0, f4, f8; f32 radius; L_4BE7A8 *spline; s32 flags; s32 f18, f1C; } E_4BE7A8;
typedef struct P_4BE7A8 { u8 pad[0x25E4]; u8 mode; } P_4BE7A8;

extern E_4BE7A8 *D_L02_001DE610;
__asm__(".extern D_L02_001DE610, 16");
extern s32 D_L02_001DE614;
__asm__(".extern D_L02_001DE614, 16");
extern E_4BE7A8 *D_001DE610_sda;
__asm__(".extern D_001DE610_sda, 4");
extern s32 D_001DE614_sda;
__asm__(".extern D_001DE614_sda, 4");
extern P_4BE7A8 D_1A4BE0;
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_00476B98(s32, void *, void *, s32 *, f32 *, s32, f32, f32, f32);

/* Searches the level's table of splines (probably grind rails) for one passing close to
   position: within 1.7 units across and 1.5 in height. Returns 1 and gives the spline, the
   nearest point, segment, offset and the entry's flags; skip_rail is ignored and only_rail, if
   set, is the sole one tried. */
s32 func_L02_004BE7A8(V4_4BE7A8 *position, s32 *out_rail, V4_4BE7A8 *out_point, s32 *out_segment, f32 *out_offset, s32 *out_flags, s32 skip_rail, s32 only_rail)
{
    V4_4BE7A8 probe = *position;
    V4_4BE7A8 *probe_ptr = &probe;
    s32 segment;
    f32 offset;
    s32 i;
    for (i = 0; i < D_L02_001DE614; i++) {
        L_4BE7A8 *rail;
        if (skip_rail == 0 || D_L02_001DE610[i].spline != (L_4BE7A8 *)skip_rail) {
            if (D_1A4BE0.mode == 5 && (rail = D_L02_001DE610[i].spline) != 0) {
                /* With hero +0x25E4 at 5, splines whose ends meet in x (probably loops) are
                   skipped. */
                if (__builtin_fabsf(rail->q[0].x - rail->q[rail->n - 1].x) < 0.1f) continue;
            }
            if (only_rail == 0 || D_L02_001DE610[i].spline == (L_4BE7A8 *)only_rail) {
                if (D_L02_001DE610[i].spline->n != 0) {
                    f32 distance = func_0038CF00(&D_L02_001DE610[i], probe_ptr);
                    if (!(D_L02_001DE610[i].radius < distance)) {
                        if (func_L01_00476B98((s32)D_L02_001DE610[i].spline, probe_ptr, out_point, &segment, &offset, D_L02_001DE610[i].flags, 12.0f, 10.0f, 0.0f)) {
                            if (func_0038CF38(probe_ptr, out_point) < 1.7f) {
                                if (__builtin_fabsf(probe_ptr->z - out_point->z) < 1.5f) {
                                    *out_rail = (s32)D_001DE610_sda[i].spline;
                                    *out_segment = segment;
                                    *out_offset = offset;
                                    *out_flags = D_L02_001DE610[i].flags;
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
