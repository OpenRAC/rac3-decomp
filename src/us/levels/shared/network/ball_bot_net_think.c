#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_network_records.h"

extern s32 net_time_us[];
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);

/* localdecomp:start func_L40_003EBA48 */
extern s32 frame_counter_l40_us;
extern s32 target_resolve(s32, void *, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 target_find(void *, s32, s32, s32, f32, f32, f32);
extern u8 *guber_find(s32);
extern s32 net_msg_header_us(s32,s32,s32,s32,struct MsgRecord *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ u8 *unk_2D0;
} BallBotNetThinkData;


/* Picks a target for a networked moby: keeps the previous one if it is still within 3.5 times a
 * radius, else searches for a new one, skips targets whose class is 0x107E, and sends a message
 * with the new choice. */
void ball_bot_net_think_us(struct Moby *m) {
    struct BallBotNetVars *v;
    struct GuberRecord *net;
    struct BallBotNetThinkTargetPlayer *p;
    BallBotNetThinkData *q;
    struct MsgRecord *msg;
    s32 uid, selected, valid;
    f32 pos[4];
    if (!m) return;
    net = m->guber;
    uid = net->guber_uid;
    v = m->pvar;
    if ((frame_counter_l40_us & 8) != (((s32)m >> 8) & 8)) return;
    selected = -1;
    valid = 0;
    if (v->target_uid == -1) goto choose;
    {
        if (target_resolve(v->target_uid, pos, -1, 0)) {
            if (vec_distance_xy_us(&m->position, pos) < v->unk_244 * 3.5f) {
                selected = v->target_uid;
                valid = 1;
            }
            if (m->state == 1 && m->state_time > 300) valid = 0;
        }
    }
    if (!valid) {
choose:
        selected = target_find(m, v->team_2AC, 0, 0, v->unk_244 * 3.0f, -1.0f, 3.0f);
    }
    if (selected == -1) return;
    p = guber_find(selected);
    if (p && (p->unk_03 & 15) == 0) {
        q = p->unk_2528;
        if (q && ((struct Moby *)q->unk_2D0)->oclass == 0x107E) selected = -1;
    }
    if (selected != -1 && v->target_uid != selected) {
        msg = net_msg_alloc();
        if (msg) {
            s32 n = net_msg_header_us(1, uid, net_time_us[0] + 500, selected, msg);
            v->target_uid = selected;
            msg->msg = n;
        }
    }
}
/* localdecomp:end func_L40_003EBA48 */
