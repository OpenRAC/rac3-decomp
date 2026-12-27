#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_enemies_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

typedef void (*Fn_335C70)(u8 *);


/* localdecomp:start func_L01_00335048 */
s32 order_update_move_us(u8 *a, struct OrderVars *b, struct OrderActor *m, struct OrderActorData *d, s32 value, struct OrderOrders *cfg, struct OrderActorVtable *vt)
{
    extern s32 walker_follow_path_by_index(struct OrderActor *, s32);
    extern s32 order_start_move(u8 *, s32, struct OrderActor *, struct OrderActorData *, s32, struct OrderOrders *);
    extern void nav_goal_update_us(struct OrderActor *, void *, s32, s32);
    extern void walker_step_facing_point(struct OrderActor *, void *);
    if (cfg->path_index != -1 && cfg->unk_99 == 0 && b->unk_5E == 0) {
        if (walker_follow_path_by_index(m, cfg->path_index)) {
            order_start_move(a, (s32)b, m, d, value, cfg);
            b->unk_5E = 1;
        }
    } else if (cfg->unk_10 != 2 && cfg->unk_11 != 2) {
        if (cfg->cuboid_index != -1 || cfg->moby_index != -1) {
            struct HeroPosition *position = &d->goal;
            nav_goal_update_us(m, position, 0, 0);
            walker_step_facing_point(m, position);
        }
    }
    if (cfg->unk_97 == 0) {
        ((*(void (**)(u8 *, s32, s32))&vt->unk_24))(m, 0, 10);
    } else {
        ((*(void (**)(u8 *, s32, s32))&vt->unk_20))(m, 0, 10);
    }
    return 0;
}
/* localdecomp:end func_L01_00335048 */
