#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `aquatos_pulsing_prop_update` in src/levels/shared/L08_003B3E60.c. Constants
 * changed from PAL to NTSC-U: 0.0977384 -> 0.0814487.
 */
/* localdecomp:start func_L08_003B1F50 */
#include "vu0.h"

extern u8 D_001D558C;
__asm__(".extern D_001D558C, 16");
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_follow_parent(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);


/* Update of a moby that pulses in color and, once D_001D558C is set while its pvars word +4 is
   non-zero, spawns a class 0x1BBE moby 3 units behind itself and switches to animation 3. */
void aquatos_pulsing_prop_update_us(struct Moby *o) {
    struct ClassL08_003b1f50Vars *st;
    struct Moby *m;
    vu0_v4 v;

    st = o->pvar;
    if (o->in_view != 0) {
        moby_colour_pulse(o, st, 0x80909090, 0x80404040, DEG_TO_RAD(280.0f) * NTSC_FRAME_TIME);
    }
    if (st->unk_04 != 0) {
        if (o->state == 0) {
            if (D_001D558C != 0) {
                o->state = 1;
                m = moby_spawn_us(0x1BBE, 0x80);
                vec_set_length_us(&v, o->matrix, -3.0f);
                moby_follow_parent(m, o);
                vec_add_ba(&m->position, &m->position, &v);
                angle_add_us(m->rotation.z, DEG_TO_RAD(180.0f));
                mat3_from_euler_vu0_us(&m->matrix[0], &m->rotation);
                m->scale = ((ClassL08_003b1f50RecordUnk24 *)m->pclass)->unk_24 * 4.0f;
                if (o->cur_seq != 3) {
                    moby_anim_blend_us(o, 3, 0, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L08_003B1F50 */
