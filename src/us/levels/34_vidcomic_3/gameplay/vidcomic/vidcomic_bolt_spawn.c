#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"

/* NTSC-U version of `vidcomic_bolt_spawn`. Constants changed from PAL to NTSC-U: 333 -> 400. */
/* localdecomp:start func_L34_00350880 */
s32 moby_spawn_us(s32, s32);
void moby_follow_parent(s32, s32);
void func_003C7C38(s32);
void moby_set_state(s32, s32, s32);

/* Spawns a moby of class 0x16F4 attached to the parent arg0 with moby_follow_parent, sets its vars,
 * and when arg1 is nonzero shrinks it to 0.4 and puts it in state 2; returns the moby. */
s32 vidcomic_bolt_spawn_us(s32 moby, s32 arg1) {
    struct Moby *p = (struct Moby *)moby_spawn_us(0x16F4, 0x80);
    struct VidcomicBoltVars *st;

    if (p != 0) {
        moby_follow_parent((s32)p, moby);
        *(s32 *)&p->rotation.y = 0;
        func_003C7C38((s32)p);
        st = p->pvar;
        st->unk_00 = 0x190;
        st->unk_10 = -1;
        st->unk_14 = 0;
        if (arg1 != 0) {
            p->scale = p->scale * 0.4f;
            moby_set_state((s32)p, 2, -1);
        }
    }
    return (s32)p;
}
/* localdecomp:end func_L34_00350880 */
