#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B70F0 */
extern s32 sound_stream_queue_add(s32, struct Moby *, s32, s32);
extern f32 lensq_cc2e8(void *);
extern void arena_boss_set_state_us(struct Moby *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void arena_boss_update_leap_destination(void);

/* Sends the boss into its next attack (state 8, or 9 after the first phase). If it is 12 or more
   units from its home point it first leaps to a spot 7 units from home toward its current
   position. */
void arena_boss_return_and_attack_us(struct Moby *obj) {
    struct ArenaBossVars *sub = obj->pvar;
    vu0_v4 d;
    s32 r;

    if (sub->unk_29E == 0) {
        sound_stream_queue_add(8, obj, 0, 0x78);
        sub->unk_29E = 0x4B0;
    }
    vec_sub_ba(&d, &obj->position, &sub->target_info.position);
    d.z = 0.0f;
    r = 8;
    if (sub->unk_296 != 0) {
        r = 9;
    }
    if (lensq_cc2e8(&d) < 144.0f) {
        arena_boss_set_state_us(obj, r);
        return;
    }
    vec_set_length_us(&d, &d, 7.0f);
    vec_add_ab(&sub->point, &sub->target_info.position, &d);
    sub->point.z = ((struct Moby *)sub->target)->position.z;
    sub->next_state = r;
    sub->flag = 0;
    sub->unk_290 = arena_boss_update_leap_destination;
    arena_boss_set_state_us(obj, 10);
}
/* localdecomp:end func_L07_003B70F0 */
