#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066EAA8 (src/levels/shared/L39_0066E378.c): timeout 0x12D frames instead of 0xFB */
/* localdecomp:start func_L39_0066C158 */
#include "vu0.h"

typedef struct { u8 pad[0x20]; u8 b20; } Src_0066C158;
typedef struct { u8 pad[0x2524]; u8 *target; } OwnA_0066C158;
typedef struct { u8 pad[0x2D0]; u8 *target; } OwnB_0066C158;
typedef struct { u8 pad[0x1C]; u8 *target; } OwnC_0066C158;
typedef struct ShotEvent {
    u8 pad0[0x24];
    struct ShotEvent *next;
    Src_0066C158 *src;
    u8 pad2C[0x36 - 0x2C];
    s16 state;
    s32 timer;
    u8 pad3C[4];
    OwnA_0066C158 *ownA;
    OwnB_0066C158 *ownB;
    OwnC_0066C158 *ownC;
    u8 *moby;
    u8 pad50[0x64 - 0x50];
    s32 spawned;
} ShotEvent;

extern ShotEvent *shot_event_active_list_us;
extern void func_003886E8(void *, void *, f32);
extern void shot_event_replay(void *, u8 *, u8 *);
extern ShotEvent *shot_event_free(ShotEvent *);

void shot_events_update_us(void)
{
    ShotEvent *n;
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
                    pos = *(vu0_v4 *)(n->moby + 0xA0);
                    func_003886E8(&tmp, n->moby + 0x40, 0.5f);
                    vec_add_ab(&pos, &pos, &tmp);
                    func_003886E8(&tmp, n->moby + 0x20, 0.5f);
                    vec_add_ab(&pos, &pos, &tmp);
                    target = 0;
                    if (n->ownA != 0) {
                        target = n->ownA->target;
                    }
                    if (n->ownB != 0) {
                        target = n->ownB->target;
                    }
                    if (n->ownC != 0) {
                        target = n->ownC->target;
                    }
                    shot_event_replay(&pos, (u8 *)n, target);
                }
                v = 2;
                n->state = v;
            }
            n = n->next;
            break;
        case 2:
            if (++n->timer >= 0x12D || n->src == 0) {
                n->state = done;
            } else if (n->src->b20 == 0xFE) {
                n->state = done;
            } else if (n->src->b20 == 0xFD) {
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
