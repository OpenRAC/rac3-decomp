#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003D0120 */
extern s32 damage_queue_get(struct Moby *, s32, s32);
extern void moby_break_with_effects(struct Moby *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`; no replacement moby is left and only the glint pieces are thrown. */
void breakable_no_wreck_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_with_effects(moby, 15, 0, 0, 1, 0, 0, 0, 0xC050C020, -20.0f, 0.0f);
    }
}
/* localdecomp:end func_L03_003D0120 */

/* localdecomp:start func_L03_003D0190 */
extern struct Moby *moby_spawn(s32, s32);
extern s32 rand_below(s32);
extern void matrix_from_angles(void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void moby_update_bounds(void *);

/* Spawns a moby of the class at the source's position with the same relative scale, angles and
   color field; with flip set, half the time it is turned half a turn first. Returns it, or 0. */
struct Moby *moby_spawn_replacement(struct Moby *source, s32 moby_class, s32 flip) {
    f32 matrix[4][4];
    struct Moby *moby = moby_spawn(moby_class, 0x80);
    if (moby != 0) {
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->scale *= source->scale / source->pclass->scale;
        moby->position = source->position;
        if (flip != 0 && rand_below(2) != 0) {
            matrix_from_angles(matrix, &source->rotation);
            vec_rotate_axis(matrix[1], matrix[1], matrix, 3.1415927f);
            vec_rotate_axis(matrix[2], matrix[2], matrix, 3.1415927f);
            matrix_to_angles(matrix, &moby->rotation);
        } else {
            moby->rotation = source->rotation;
        }
        moby->light = source->light;
        moby->mode_flags = 0;
        moby_update_bounds(moby);
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L03_003D0190 */
