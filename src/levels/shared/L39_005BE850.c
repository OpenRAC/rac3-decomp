#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_005BE850);

/* localdecomp:start func_L39_005BE878 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} S_005BE878;
typedef int Q_005BE878 __attribute__((mode(TI)));

extern S_005BE878 *func_00382348(void *);
extern void func_0038CF68(void *, void *, f32);

/* Writes a moby's aim point: its position raised along its up axis by the height in its damage
   record, or the plain position when it has no record. */
void func_L39_005BE878(u8 *moby, u8 *out_point, S_005BE878 *damage_record) {
    if (damage_record == 0) {
        damage_record = func_00382348(moby);
        if (damage_record == 0) {
            *(Q_005BE878 *)out_point = *(Q_005BE878 *)(moby + 0x10);
            return;
        }
    }
    func_0038CF68(out_point, moby + 0xE0, damage_record->f10);
    __asm__ __volatile__(
        "lqc2 $vf2, 0x10(%0)\n"
        "lqc2 $vf1, 0x0(%1)\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, 0x0(%1)\n"
        : : "r"(moby), "r"(out_point) : "memory");
}
/* localdecomp:end func_L39_005BE878 */

LINKER_REMNANT("asm/levels", func_L39_005BE8E8);

/* localdecomp:start func_L39_005BE900 */
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern u8 *func_L39_0061BF38(s32);
extern s32 func_L39_00591760(s32, f32, void *, f32 *);

/* Tests a sphere against the camera of each local hero and returns the best result: -1 when no
   camera sees it, otherwise 0 or 1. If out is given, writes the squared nearest distance. */
s32 func_L39_005BE900(s32 point, f32 *out, f32 radius) {
    f32 distance;
    f32 nearest;
    s32 result;
    s32 i;
    u8 *hero;
    s32 visibility;

    result = -1;
    nearest = 1024.0f;
    for (i = 0; i < *D_L39_00241120; i++) {
        hero = func_L39_0061BF38(i);
        if (hero != 0 && *(u8 **)(hero + 0x2530) != 0) {
            visibility = func_L39_00591760(point, radius, *(u8 **)(hero + 0x2530) + 0x3B0, &distance);
            if (visibility != -1) {
                if (visibility > result) {
                    result = visibility;
                }
                if (distance < nearest) {
                    nearest = distance;
                }
            }
        }
    }
    if (out != 0) {
        *out = nearest * nearest;
    }
    return result;
}
/* localdecomp:end func_L39_005BE900 */
