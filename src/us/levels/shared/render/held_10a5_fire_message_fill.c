#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_render_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `mp_node_send_event_1` in src/levels/shared/weapons/mine_spawn_lobbed.c.
 * Constants changed from PAL to NTSC-U: 0.4 -> 0.333333.
 */
extern void func_0038CF68_0053CA28(void *, void *, f32);

/* localdecomp:start func_L39_0053CA28 */
extern f32 func_0038CEA8_0053CA28(void *);

/* Copies a packed counter and phase from a linked object into message b, and when b's type is 8
 * clamps a vector at p+32 to length 0.333 and copies it into b. */
void held_10a5_fire_message_fill_us(struct Moby *a0, struct Held10a5FireMessageFillMessage *b) {
    struct Held10a5FireMessageFillRecord *p = a0->pvar;
    struct Held10a5FirePlayer *q = p->player;
    s32 d;
    s32 e;
    f32 *v;
    f32 *dst;

    if (q != 0 && q->unk_1A14 != 0) {
        e = q->unk_44EE;
        d = q->unk_44ED;
        if (e == 3) {
            d += 2;
        } else {
            d += 1;
        }
        d = d % 256;
        e = (e + 1) % 4;
        b->unk_08 = (d << 8) | e;
        if (b->unk_03 == 8) {
            v = (f32 *)&p->velocity_x;
            if (0.333333343f < func_0038CEA8_0053CA28(v)) {
                func_0038CF68_0053CA28(v, v, 0.333333343f);
            }
            dst = (f32 *)(b->unk_18);
            dst[0] = p->velocity_x;
            dst[1] = v[1];
            dst[2] = v[2];
        }
    }
}
/* localdecomp:end func_L39_0053CA28 */
