#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/levels.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_003B3E60 */
#include "vu0.h"

extern u8 D_001D558C;
__asm__(".extern D_001D558C, 16");
extern struct ClassL08_003b1f50Record *moby_spawn(s32, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_follow_parent(void *, void *);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);


/* Update of a moby that pulses in color and, once D_001D558C is set while its pvars word +4 is
   non-zero, spawns a class 0x1BBE moby 3 units behind itself and switches to animation 3. */
void aquatos_pulsing_prop_update(struct Moby *moby) {
    struct ClassL08_003b1f50Vars *pvars;
    struct ClassL08_003b1f50Record *spawned;
    vu0_v4 offset;

    pvars = moby->pvar;
    if (moby->in_view != 0) {
        moby_colour_pulse(moby, pvars, 0x80909090, 0x80404040, 0.097738445f);
    }
    if (pvars->unk_04 != 0) {
        if (moby->state == 0) {
            if (D_001D558C != 0) {
                moby->state = 1;
                spawned = moby_spawn(0x1BBE, 0x80);
                vec_set_length(&offset, moby->matrix, -3.0f);
                moby_follow_parent(spawned, moby);
                vec_add_ba(&spawned->unk_10, &spawned->unk_10, &offset);
                /* The result (yaw plus pi) is discarded, so the new moby keeps the same yaw. */
                angle_add(spawned->angle, 3.1415927f);
                mat3_from_euler_vu0(spawned->unk_C0, spawned->unk_F0);
                spawned->unk_2C = ((ClassL08_003b1f50RecordUnk24 *)spawned->unk_24)->unk_24 * 4.0f;
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L08_003B3E60 */
