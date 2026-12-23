#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0055D828 (src/levels/shared/L39_0055D7F8.c): 50 -> 60 */
/* localdecomp:start func_L39_0055CDB0 */
typedef struct NodeTurretResetHead {
    u8 pad0[0x34];
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 w98;
} NodeTurretResetHead;

typedef struct NodeTurretClass {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x44 - 0x14];
    u16 h44;
} NodeTurretClass;

typedef struct NodeTurretTargetSlot {
    s32 w0;
    s32 w4;
    s32 w8;
} NodeTurretTargetSlot;

typedef struct NodeTurretResetVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x200 - 0x36];
    u32 w200;
    s32 w204;
    s32 w208;
    u8 pad20C[0x220 - 0x20C];
    s32 w220;
    s32 w224;
    u8 pad228[0x24C - 0x228];
    s32 w24C;
    u8 pad250[0x258 - 0x250];
    NodeTurretResetHead *p258;
} NodeTurretResetVars;

typedef struct NodeTurretResetMoby {
    u8 pad0[0x24];
    NodeTurretClass *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    NodeTurretResetVars *p68;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;
} NodeTurretResetMoby;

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
void node_turret_reset_us(NodeTurretResetMoby *s) {
    NodeTurretClass *p = s->p24;
    NodeTurretResetVars *q = s->p68;
    s32 t;
    NodeTurretTargetSlot *r = (NodeTurretTargetSlot *)((u8 *)q + 0x200);

    s->h34 &= 0xFFBE;
    s->h34 |= p->h44 & 0x1000;
    s->w98 = p->w10;
    q->p258->h34 |= 0x41;
    q->p258->h34 &= 0xEFFF;
    q->p258->w98 = 0;
    moby_sounds_stop_mp(q->p258, 1);
    s->bA8 = 0xFF;
    r->w4 = 0;
    t = frame_count_mp_us + 0x3C;
    r->w8 = net_time_us[0];
    q->w200 = 0xFFFFFFFF;
    q->w224 = t;
    q->w220 = 0;
    q->f30 = q->h34;
    if (q->w24C >= 0) {
        if (turret_link_is_base_light(mp_moby_instances_us + (q->w24C << 8)) == 0) {
            turret_link_is_siege_node(mp_moby_instances_us + (q->w24C << 8));
        }
    }
}
/* localdecomp:end func_L39_0055CDB0 */
