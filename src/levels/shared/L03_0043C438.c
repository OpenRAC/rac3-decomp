#include "common.h"

/* localdecomp:start func_L03_0043C438 */
extern u16 **D_L03_001D6764_0043C438;
extern s32 D_L03_001D6768_0043C438;
extern char *D_L03_001E085C_0043C438;
extern f32 func_0038CF00(void *, void *);

/* Returns the index of the entry nearest to the object, taken from group idx; when that gives
   nothing (or idx is -1) it searches every group. Returns -1 if there is none. */
s32 func_L03_0043C438(void *object, s32 group)
{
    s32 best = -1;
    f32 best_distance;
    u16 *entry;
    char *point;
    s32 i;

    if (group != -1) {
        best_distance = 9999.0f;
        entry = D_L03_001D6764_0043C438[group];
        while (entry != 0 && (((s16 *)entry)[-1] >= 0 || entry == D_L03_001D6764_0043C438[group])
               && (point = D_L03_001E085C_0043C438 + (*entry & 0x7FFF) * 64) != 0) {
            f32 d = func_0038CF00(point + 0x30, (char *)object + 0x10);
            if (d < best_distance) {
                best_distance = d;
                best = *entry & 0x7FFF;
            }
            entry++;
        }
    }
    if (best == -1) {
        best_distance = 9999.0f;
        for (i = 0; i < D_L03_001D6768_0043C438; i++) {
            entry = D_L03_001D6764_0043C438[i];
            while (entry != 0 && (((s16 *)entry)[-1] >= 0 || entry == D_L03_001D6764_0043C438[i])
                   && (point = D_L03_001E085C_0043C438 + (*entry & 0x7FFF) * 64) != 0) {
                f32 d = func_0038CF00(point + 0x30, (char *)object + 0x10);
                if (d < best_distance) {
                    best_distance = d;
                    best = *entry & 0x7FFF;
                }
                entry++;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L03_0043C438 */
