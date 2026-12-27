#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00349E40 */

extern f32 D_L31_001DD160_00349E40;
extern f32 D_L31_001DD170_00349E40;
extern f32 D_L31_001DD174_00349E40;
extern f32 D_L31_001DD178_00349E40;
extern s32 D_L31_001DD17C_00349E40;
extern f32 D_L31_001DD188_00349E40;
extern f32 D_L31_001DD18C_00349E40;
extern s32 D_L31_001DD194_00349E40;
extern f32 D_L31_001DD198_00349E40;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Sets the moby's state with moby_set_state, then per state selects an animation with
 * moby_anim_blend and sets the f48 speed value (and advances f44 by f4C in states 1 and 4). */
void vidcomic_thrower_set_state_us(struct Moby *m, s32 arg) {
    moby_set_state(m, arg, -1);
    switch (m->state) {
    case 0:
        break;
    case 0x42:
        m->anim_speed = 0.0f;
        break;
    case 1:
        if (m->cur_seq != 6) {
            moby_anim_blend_us(m, 6, D_L31_001DD198_00349E40, D_L31_001DD194_00349E40);
        }
        m->anim_speed = D_L31_001DD170_00349E40;
        m->anim_time += m->anim_step;
        break;
    case 2:
        if (m->cur_seq != 4) {
            moby_anim_blend_us(m, 4, 0, D_L31_001DD17C_00349E40);
        }
        m->anim_speed = D_L31_001DD178_00349E40;
        break;
    case 3:
        if (m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, D_L31_001DD17C_00349E40);
        }
        m->anim_speed = D_L31_001DD174_00349E40;
        break;
    case 4:
        moby_anim_blend_us(m, 5, D_L31_001DD188_00349E40, D_L31_001DD18C_00349E40);
        m->anim_time += m->anim_step;
        break;
    case 5:
        if (m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, D_L31_001DD17C_00349E40);
        }
        m->anim_speed = D_L31_001DD160_00349E40;
        break;
    }
}
/* localdecomp:end func_L31_00349E40 */
