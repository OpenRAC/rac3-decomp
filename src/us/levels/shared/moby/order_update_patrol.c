#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"

extern s32 *map_path_table_veldin_us[];
extern void walker_set_path(void *, void *, s32, s32);

/* localdecomp:start func_L01_00335328 */
/* Per-frame update of a patrol along the orders' path. The patrol mode (orders +0x13) decides
   what happens: 2 pauses at each new point, 3 runs back and forth, 4 does both, and other modes
   stop at the end (setting vars +0x5E). Pausing is signalled by setting the controller's +0xBC to
   1. */
s32 order_update_patrol_us(struct Moby *a, struct OrderVars *b, u8 *c, struct OrderActorData *d, s32 t0, struct OrderOrders *cfg, struct OrderActorVtable *vt) {
    extern s32 walker_follow_path_by_index(u8 *, s32);
    extern void walker_set_path(void *, void *, s32, s32);
    s32 old;
    if (cfg->path_index != -1 && b->unk_5E == 0) {
        old=d->previous_point;
        if (walker_follow_path_by_index(c,cfg->path_index)) {
            if (cfg->unk_13==3 || cfg->unk_13==4) {
                s32 *path=map_path_table_veldin_us[cfg->path_index];
                if (d->unk_25A==0) {
                    walker_set_path(c,path,path[0]-1,0);
                } else {
                    walker_set_path(c,path,0,0);
                }
            } else {
                b->unk_5E=1;
                a->class_byte=1;
            }
            if (cfg->unk_13==4) a->class_byte=1;
        } else if (cfg->unk_13==2 || cfg->unk_13==4) {
            if (d->previous_point!=old) a->class_byte=1;
        }
    }
    if (cfg->unk_97==0) {
        ((*(void (**)(u8 *,s32,s32))&vt->unk_24))(c,0,10);
    } else {
        ((*(void (**)(u8 *,s32,s32))&vt->unk_20))(c,0,10);
    }
    return 0;
}
/* localdecomp:end func_L01_00335328 */
