#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* localdecomp:start func_L39_005598D8 */
extern f32 squad_crowding_distance;
extern f32 vec_distance_xy(u8 *, u8 *);
/* Returns 1 if another listed squad member is closer (horizontally) to the given one than the
   crowding distance, else 0. */
s32 squad_member_is_crowded(struct Moby *controller, u8 *member) {
    u8 *vars = controller->pvar;
    u8 *other;
    s32 i;
    if (member == 0) {
        return 0;
    }
    for (i = 0; i < *(s32 *)vars; i++) {
        other = ((u8 **)(vars + 16))[i];
        if (other != 0 && other != member && vec_distance_xy(other + 16, member + 16) < squad_crowding_distance) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005598D8 */

/* localdecomp:start func_L39_00559980 */
extern s32 rand_below_mp(s32);
extern void vec_random_direction_length(u8 *, f32, f32);
extern s32 squad_member_is_crowded(struct Moby *, u8 *);
extern f32 vec_length(u8 *);
extern void vec_set_length(u8 *, u8 *, f32);
extern f32 squad_jitter_min_length;
extern f32 squad_jitter_max_length;

/* Varies the five formation offsets: each has a 1 in 10 chance per call of being replaced with a
   random vector, and is halved while its member is crowded by another. */
void squad_jitter_offsets(struct Moby *controller) {
    SquadOffsetVars *squad = controller->pvar;
    f32 shrink = 0.5f;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (rand_below_mp(10) == 0) {
            vec_random_direction_length(squad->item[i], squad_jitter_min_length, squad_jitter_max_length);
        }
        if (squad_member_is_crowded(controller, squad->ptr[i]) != 0) {
            f32 new_length = vec_length(squad->item[i]) * shrink;
            vec_set_length(squad->item[i], squad->item[i], new_length);
        }
    }
}
/* localdecomp:end func_L39_00559980 */
