#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* types of `linked_pair_trigger_ready`, from upstream's L41_0041B308.c */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 moby_index;
    /* 0x0C */ s32 moby_index2;
} LinkedUnitVars;

/* declared by functions of L41_0041B308.c, which this file was cut from */
extern void unit_send_timer_message(void *, s32);

/* localdecomp:start func_L41_0041C2E8 */
extern s32 sphere_in_view_mp(void *, s32, f32);

/*
 * Tells whether a point is inside the view (sphere_in_view_mp with w = 1).
 * @param p the point.
 */
s32 point_in_view(vu0_v4 *point) {
    vu0_v4 sphere = *point;
    s32 r;

    sphere.w = 1.0f;
    r = ((s32 (*)(void *, s32))sphere_in_view_mp)(&sphere, 0);
    return ~r >> 31 != 0;
}
/* localdecomp:end func_L41_0041C2E8 */

/* localdecomp:start func_L41_0041C328 */
extern struct Moby *moby_array;
/*
 * Chooses between the two units this one is linked to (pVar +0x8 and +0xC): the one with the
 * smaller positive timer, or the only one set; sends it a timer message (unit_send_timer_message)
 * and clears its timer.
 * @param m the unit moby.
 * @param a1 the delay passed on.
 */
void linked_pair_trigger_ready(struct Moby *moby, s32 a1) {
    LinkedUnitVars *pvar = moby->pvar;
    struct Moby *first;
    struct Moby *second;
    struct Moby *chosen;

    first = pvar->moby_index >= 0 ? &moby_array[pvar->moby_index] : 0;
    second = pvar->moby_index2 >= 0 ? &moby_array[pvar->moby_index2] : 0;
    chosen = 0;
    if (first == 0 || second == 0) {
        if (first != 0) {
            chosen = first;
        } else if (second != 0) {
            chosen = second;
        }
    } else {
        LinkedUnitVars *first_pvar = first->pvar;
        LinkedUnitVars *second_pvar = second->pvar;
        if (first_pvar->unk_04 > 0.0f && second_pvar->unk_04 > 0.0f) {
            chosen = first_pvar->unk_04 < second_pvar->unk_04 ? first : second;
        } else if (first_pvar->unk_04 > 0.0f) {
            chosen = first;
        } else if (second_pvar->unk_04 > 0.0f) {
            chosen = second;
        }
    }
    if (chosen != 0) {
        LinkedUnitVars *chosen_pvar = chosen->pvar;
        unit_send_timer_message(chosen, a1);
        chosen_pvar->unk_04 = 0;
    }
}
/* localdecomp:end func_L41_0041C328 */
