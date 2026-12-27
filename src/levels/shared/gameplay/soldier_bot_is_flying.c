#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/soldier_bot.h"

/* localdecomp:start func_L05_00355AE8 */
/* Returns 1 when the moby's current animation or next one is 11, 12 or 13. */
s32 soldier_bot_is_in_flight_anim(struct Moby *moby) {
    s32 result = 0;
    u8 next_anim;
    if ((u32)(moby->prev_seq - 11) < 3 || (next_anim = moby->cur_seq, next_anim == 12) || next_anim == 13 || next_anim == 11) result = 1;
    return result;
}
/* localdecomp:end func_L05_00355AE8 */

LINKER_REMNANT("asm/levels", func_L05_00355B28);

/* localdecomp:start func_L05_00355B30 */
/* Returns 1 when the moby is in animation 18 or 19 and neither current nor next animation is 20.
   For the Soldier Bot this probably means it is flying. */
s32 soldier_bot_is_flying(struct Moby *moby) {
    s32 result = 0;
    if ((u32)(moby->prev_seq - 18) < 2 || moby->cur_seq == 19 || moby->cur_seq == 18) {
        if (moby->prev_seq != 20) {
            result = moby->cur_seq != 20;
        }
    }
    return result;
}
/* localdecomp:end func_L05_00355B30 */

/* localdecomp:start func_L05_00355B80 */
/* Returns 1 when the moby's current or next animation is 7, 11 or 14. */
s32 soldier_bot_is_in_landing_anim(struct Moby *moby) {
    s32 result;
    u8 next_anim;
    u8 anim;

    anim = moby->prev_seq;
    result = 0;
    if ((anim == 0xB) || (anim == 7) || (anim == 0xE) || (next_anim = (moby->cur_seq), (next_anim == 0xB)) || (next_anim == 7) || (next_anim == 0xE)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_00355B80 */

LINKER_REMNANT("asm/levels", func_L05_00355BD0);

/* localdecomp:start func_L05_00355BD8 */
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Returns whether the point p is in front of the moby: its offset from the moby, taken into the
   moby's own axes, has a positive x. */
s32 moby_is_point_in_front(struct Moby *moby, void *point) {
    vu0_v4 offset;
    vu0_v4 inverse_basis[3];
    vec_sub_ba(&offset, point, &moby->position);
    matrix_invert_rotation(inverse_basis, moby->matrix);
    vec_rotate_by_matrix(&offset, &offset, inverse_basis);
    return 0.0f < offset.x;
}
/* localdecomp:end func_L05_00355BD8 */

/* localdecomp:start func_L05_00355C48 */
extern void soldier_bot_short_line_check(f32);

/* Returns the result of `soldier_bot_short_line_check` at height 0.5; the moby passed by the caller goes
   straight through to it. */
void soldier_bot_path_clear_low(void) {
    soldier_bot_short_line_check(0.5f);
}
/* localdecomp:end func_L05_00355C48 */

/* localdecomp:start func_L05_00355C70 */

/* Returns the result of `soldier_bot_short_line_check` at height 2; the moby passed by the caller goes
   straight through to it. */
void soldier_bot_path_clear_high(void) {
    soldier_bot_short_line_check(2.0f);
}
/* localdecomp:end func_L05_00355C70 */

/* localdecomp:start func_L05_00355C98 */
typedef union {
    vu0_q q;
    f32 f[4];
} SoldierBotPoint;
extern void vec_distance(vu0_q *, vu0_q *);
extern void vec_distance_xy(vu0_q *, vu0_q *);



/* Returns the distance between two points: in 3D when pvars +0x3DA is set or the bot is flying,
   otherwise across x and y only. */
f32 soldier_bot_point_distance(struct Moby *moby, SoldierBotPoint *from, SoldierBotPoint *to) {
    SoldierBotPoint from_copy;
    SoldierBotPoint to_copy;
    SoldierBotPoint *to_ptr = &to_copy;
    from_copy.q = from->q;
    to_copy.q = to->q;
    if (((struct SoldierBotVars *)moby->pvar)->delayed != 0 || soldier_bot_is_flying(moby) != 0) {
        return ((f32 (*)(void *, void *))vec_distance)(&from_copy, to_ptr);
    }
    return ((f32 (*)(void *, void *))vec_distance_xy)(&from_copy, to_ptr);
}
/* localdecomp:end func_L05_00355C98 */

/* localdecomp:start func_L05_00355D00 */
extern s32 soldier_bot_is_flying(struct Moby *a0);
/* Returns the distance from the moby to the point: in 3D when pvars +0x3DA is set or the bot is
   flying, otherwise across x and y only. */
void soldier_bot_distance_to_point(struct Moby *moby, vu0_q *point) {
    vu0_q point_copy = *point;
    if (((struct SoldierBotVars *)moby->pvar)->delayed != 0 || ((s32 (*)(struct Moby *))soldier_bot_is_flying)(moby) != 0) {
        vec_distance(&*(vu0_q *)&moby->position, &point_copy);
    } else {
        vec_distance_xy(&*(vu0_q *)&moby->position, &point_copy);
    }
}
/* localdecomp:end func_L05_00355D00 */

/* localdecomp:start func_L05_00355D60 */



/* Returns the distance between two mobys: in 3D when the first one's pvars +0x3DA is set or it
   is flying, otherwise across x and y only. */
void soldier_bot_distance_to_moby(struct Moby *moby, struct Moby *other) {
    if (((struct SoldierBotVars *)moby->pvar)->delayed != 0 || ((s32 (*)(struct Moby *moby))soldier_bot_is_flying)(moby) != 0) {
        ((void (*)(f32 *moby, f32 *other))vec_distance)((u8 *)&moby->position, (u8 *)&other->position);
    } else {
        ((void (*)(f32 *moby, f32 *other))vec_distance_xy)((u8 *)&moby->position, (u8 *)&other->position);
    }
}
/* localdecomp:end func_L05_00355D60 */
