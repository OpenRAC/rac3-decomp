#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `node_turret_reset` in src/levels/shared/weapons/turret_link_is_base_light.c.
 * Constants changed from PAL to NTSC-U: 50 -> 60.
 */
/* localdecomp:start func_L39_0055CDB0 */


extern s32 net_time_us[];
__asm__(".extern D_L39_002412AC, 16");
extern s32 frame_count_mp_us;
__asm__(".extern D_L39_0024C05C, 16");
extern u8 *mp_moby_instances_us;
extern void moby_sounds_stop_mp(void *, s32);
extern s32 turret_link_is_base_light(u8 *);
extern s32 turret_link_is_siege_node(u8 *);

/* Initialises a moby's state: copies flag bits and a value from its class data, sets up its child
 * object (flags, call `moby_sounds_stop_mp`), resets its timers and a 0x3C-based timer, and starts a
 * pending slot if it has one. */
void node_turret_reset_us(struct Moby *s) {
    NodeTurretClass *p = s->pclass;
    NodeTurretResetVars *q = s->pvar;
    s32 t;
    NodeTurretTargetSlot *r = (NodeTurretTargetSlot *)&q->unk_200;

    s->mode_flags &= 0xFFBE;
    s->mode_flags |= p->unk_44 & 0x1000;
    s->collision = p->collision;
    q->moby->unk_34 |= 0x41;
    q->moby->unk_34 &= 0xEFFF;
    q->moby->unk_98 = 0;
    moby_sounds_stop_mp(q->moby, 1);
    s->hit = 0xFF;
    r->unk_04 = 0;
    t = frame_count_mp_us + 0x3C;
    r->unk_08 = net_time_us[0];
    q->unk_200 = 0xFFFFFFFF;
    q->next_think = t;
    q->unk_220 = 0;
    q->damage.health = q->damage.max_health;
    if (q->unk_24C >= 0) {
        if (turret_link_is_base_light(mp_moby_instances_us + (q->unk_24C << 8)) == 0) {
            turret_link_is_siege_node(mp_moby_instances_us + (q->unk_24C << 8));
        }
    }
}
/* localdecomp:end func_L39_0055CDB0 */
