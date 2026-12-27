#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
#include "structs/globals_weapons.h"

/*
 * NTSC-U version of `shot_events_update` in src/levels/shared/weapons/shot_event_replay.c: timeout
 * 0x12D frames instead of 0xFB.
 */
/* localdecomp:start func_L39_0066C158 */
#include "vu0.h"


extern struct ShotEventActiveList *shot_event_active_list_us;
extern void vec_scale_us(void *, void *, f32);
extern void shot_event_replay_us(void *, u8 *, u8 *);
extern struct ShotEventActiveList *shot_event_free(struct ShotEventActiveList *);

/* Updates every active shot event: counts down a local shot's lifetime, replays a remote one
   once, then waits for the projectile to disappear (or 301 frames) and frees the record. */
void shot_events_update_us(void)
{
    struct ShotEventActiveList *n;
    vu0_v4 pos;
    vu0_v4 tmp;
    u8 *target;
    s32 v;
    long done = 3;

    n = shot_event_active_list_us;
    while (n != 0) {
        switch (n->state) {
        case 0:
            if (--n->timer <= 0) {
                n->state = 1;
            }
            n = n->next;
            break;
        case 1:
            if (n->moby != 0) {
                v = n->spawned;
                if (v == 0) {
                    pos = *(vu0_v4 *)&((struct Moby *)n->moby)->free_until;
                    vec_scale_us(&tmp, n->moby + 0x40, 0.5f);
                    vec_add_ab(&pos, &pos, &tmp);
                    vec_scale_us(&tmp, n->moby + 0x20, 0.5f);
                    vec_add_ab(&pos, &pos, &tmp);
                    target = 0;
                    if (n->own_a != 0) {
                        target = n->own_a->target;
                    }
                    if (n->own_b != 0) {
                        target = n->own_b->target;
                    }
                    if (n->own_c != 0) {
                        target = n->own_c->target;
                    }
                    shot_event_replay_us(&pos, (u8 *)n, target);
                }
                v = 2;
                n->state = v;
            }
            n = n->next;
            break;
        case 2:
            if (++n->timer >= 0x12D || n->unk_28 == 0) {
                n->state = done;
            } else if (n->unk_28->unk_20 == 0xFE) {
                n->state = done;
            } else if (n->unk_28->unk_20 == 0xFD) {
                n->state = done;
            }
            n = n->next;
            break;
        case 3:
            n = shot_event_free(n);
            break;
        }
    }
}
/* localdecomp:end func_L39_0066C158 */
