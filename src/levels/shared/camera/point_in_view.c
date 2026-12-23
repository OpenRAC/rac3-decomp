#include "common.h"

/* types of func_L41_0041C328, from upstream's L41_0041B308.c */
typedef struct { s32 f0; f32 f4; s32 f8; s32 fC; } V_0041C328;
typedef struct { u8 p0[0x68]; V_0041C328 *vars; u8 p6C[0x100 - 0x6C]; } M_0041C328;

/* declared by functions of L41_0041B308.c, which this file was cut from */
extern void func_L41_0041C170(void *, s32);

/* localdecomp:start func_L41_0041C2E8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0041C2E8;
extern s32 func_L39_005BE900(void *, s32, f32);

/* point_in_view: Tells whether a point is inside the view (sphere_in_view_mp with w = 1).
 * @param p the point.
 */
s32 func_L41_0041C2E8(V4_0041C2E8 *point) {
    V4_0041C2E8 sphere = *point;
    s32 r;

    sphere.w = 1.0f;
    r = ((s32 (*)(void *, s32))func_L39_005BE900)(&sphere, 0);
    return ~r >> 31 != 0;
}
/* localdecomp:end func_L41_0041C2E8 */

/* localdecomp:start func_L41_0041C328 */
extern M_0041C328 *D_L41_0024865C;
extern void func_L41_0041C170(void *, s32);
/* linked_pair_trigger_ready: Chooses between the two units this one is linked to (pVar +0x8 and +0xC): the one with the smaller positive timer (+0x4), or the only one set; sends it a timer message (unit_send_timer_message) and clears its timer.
 * @param m the unit moby.
 * @param a1 the delay passed on.
 */
void func_L41_0041C328(M_0041C328 *moby, s32 a1) {
    V_0041C328 *pvar = moby->vars;
    M_0041C328 *first;
    M_0041C328 *second;
    M_0041C328 *chosen;

    first = pvar->f8 >= 0 ? &D_L41_0024865C[pvar->f8] : 0;
    second = pvar->fC >= 0 ? &D_L41_0024865C[pvar->fC] : 0;
    chosen = 0;
    if (first == 0 || second == 0) {
        if (first != 0) {
            chosen = first;
        } else if (second != 0) {
            chosen = second;
        }
    } else {
        V_0041C328 *first_pvar = first->vars;
        V_0041C328 *second_pvar = second->vars;
        if (first_pvar->f4 > 0.0f && second_pvar->f4 > 0.0f) {
            chosen = first_pvar->f4 < second_pvar->f4 ? first : second;
        } else if (first_pvar->f4 > 0.0f) {
            chosen = first;
        } else if (second_pvar->f4 > 0.0f) {
            chosen = second;
        }
    }
    if (chosen != 0) {
        V_0041C328 *chosen_pvar = chosen->vars;
        func_L41_0041C170(chosen, a1);
        chosen_pvar->f4 = 0;
    }
}
/* localdecomp:end func_L41_0041C328 */
