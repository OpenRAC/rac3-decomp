#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/koros_records.h"
#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_0035CB20 */
#include "vu0.h"
extern struct KorosVentQuadrantAngleBounds koros_vent_quadrant_angle_bounds_us;
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant0_us[];
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant1_us[];
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant2_us[];
extern KorosVentMobyUpdateView koros_vent_bangle_order_quadrant3_us[];
__asm__(".extern D_L14_001DD724, 4");
extern s32 koros_vent_duration_frames_us;
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern void func_L14_0035C9C0_0035CB20(void *, s32);
extern void moby_set_state(void *, s32, s32);
/* Picks the side of the moby that was hit. If enough health is gone, breaks off the first bangle
   still attached in that quadrant's order, starts venting from it and enters state 2. */
void koros_vent_break_side_bangle_us(void *moby, void *target) {
    struct Moby *a0 = moby;
    struct KorosVentQuadrantAngleBounds thr = koros_vent_quadrant_angle_bounds_us;
    KorosVentMobyUpdateView l0 = koros_vent_bangle_order_quadrant0_us[0];
    KorosVentMobyUpdateView l1 = koros_vent_bangle_order_quadrant1_us[0];
    KorosVentMobyUpdateView l2 = koros_vent_bangle_order_quadrant2_us[0];
    KorosVentMobyUpdateView l3 = koros_vent_bangle_order_quadrant3_us[0];
    u8 *table[4] = { l0.b, l1.b, l2.b, l3.b };
    vu0_v4 v;
    struct KorosVentBreakRecord *s;
    u8 *sel;
    f32 f;
    s32 i;
    s32 j;
    s32 d;
    s32 b;
    u16 mask;
    s = a0->pvar;
    vec_sub_ba(&v, target, &a0->position);
    v.z = 0.0f;
    vec_set_length_us(&v, &v, 1.0f);
    f = fabs_asm(fast_asin_us(vec3_dot_us(&v, &a0->matrix[1])) - 1.5707964f);
    if (0.0f < vec3_dot_us(&v, &a0->matrix[0])) {
        f = 6.2831855f - f;
    }
    d = 4 - (s32)(s->health_left / (f32)s->unk_04 * 4.0f);
    f += 0.7853982f;
    sel = l1.b;
    i = 0;
    do {
        mask = a0->bangles;
loop:
        if (i < 4) {
            j = i++;
            if (!(thr.unk_00[j] < f)) goto loop;
            if (!(f <= thr.unk_00[i])) goto loop;
            sel = table[j];
        }
    } while (0);
    for (j = 0; j < 4; j++) {
        b = sel[j];
        if ((mask >> b) & 1) {
            if (d + s->bangle_count >= 5) {
                func_L14_0035C9C0_0035CB20(a0, b);
                moby_set_state(a0, 2, -1);
                s->vent_side = b;
                s->vent_frames = (koros_vent_duration_frames_us);
                return;
            }
        }
    }
}
/* localdecomp:end func_L14_0035CB20 */
