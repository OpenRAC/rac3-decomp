#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L39_005BE850);

/* localdecomp:start func_L39_005BE878 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} MobyAimDamageRecord;
typedef int Q_005BE878 __attribute__((mode(TI)));

extern MobyAimDamageRecord *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);

/* Writes a moby's aim point: its position raised along its up axis by the height in its damage
   record, or the plain position when it has no record. */
void moby_aim_point_mp(u8 *moby, u8 *out_point, MobyAimDamageRecord *damage_record) {
    if (damage_record == 0) {
        damage_record = moby_damage_record(moby);
        if (damage_record == 0) {
            *(Q_005BE878 *)out_point = *(Q_005BE878 *)(moby + 0x10);
            return;
        }
    }
    vec_set_length(out_point, moby + 0xE0, damage_record->f10);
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
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern u8 *hero_local_get(s32);
extern s32 func_L39_00591760(s32, f32, void *, f32 *);

/* Tests a sphere against the camera of each local hero and returns the best result: -1 when no
   camera sees it, otherwise 0 or 1. If out is given, writes the squared nearest distance. */
s32 sphere_in_view_mp(s32 point, f32 *out, f32 radius) {
    f32 distance;
    f32 nearest;
    s32 result;
    s32 i;
    u8 *ratchet;
    s32 visibility;

    result = -1;
    nearest = 1024.0f;
    for (i = 0; i < *mp_local_player_count; i++) {
        ratchet = hero_local_get(i);
        if (ratchet != 0 && *(u8 **)(ratchet + 0x2530) != 0) {
            visibility = func_L39_00591760(point, radius, *(u8 **)(ratchet + 0x2530) + 0x3B0, &distance);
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
