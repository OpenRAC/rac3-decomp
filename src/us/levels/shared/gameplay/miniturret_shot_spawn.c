#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032C608 */
typedef struct {
    vu0_v4 pos;
    vu0_v4 vel;
    f32 life;
    u8 *owner;
    u8 pad[8];
} Slot;

extern Slot D_L01_00277110[];
extern void moby_point_position_us(void *, s32, void *);

/* Adds an entry to a 100-slot global table: takes the first free slot and stores the object as
 * owner with a 120.0 life, the given velocity and the object's point 1 position, and bumps a
 * counter in the object's data. */
void miniturret_shot_spawn_us(struct Moby *obj, vu0_v4 *vel) {
    struct MiniturretTurretFireVars *s = obj->pvar;
    vu0_v4 pos;
    Slot *p;
    Slot *end;
    f32 life;
    moby_point_position_us(obj, 1, &pos);
    life = 120.0f;
    p = D_L01_00277110;
    end = p + 100;
    for (; (s32)p < (s32)end; p++) {
        if (p->owner == 0) {
            s->counter += 1;
            p->owner = obj;
            p->life = life;
            p->vel = *vel;
            p->pos = pos;
            break;
        }
    }
}
/* localdecomp:end func_L01_0032C608 */
