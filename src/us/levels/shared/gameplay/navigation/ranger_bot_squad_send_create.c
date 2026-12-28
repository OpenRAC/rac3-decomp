#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L41_003ED228 */
#include "vu0.h"

extern s16 *moby_groups_l41_us[];
extern s32 moby_group_total_l41_us;
extern struct Moby *moby_array_base_l41_us;
extern struct MpNetworkState mp_network_state_us;
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);
extern s32 net_next_object_id_us(s32 n);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern void guber_group_send_us(s32, s32, s32 *);

/* Asks every console to create a squad of five computer-controlled units (class 0x109D): one at
   the centre and four on a circle of radius 2 around it (30 degrees apart), each with its own UID
   (net_next_object_id(2)), 500 ticks ahead, the shared group UID, the code 0x539, the two extra
   arguments and the index of one of the spawn mobys of the spawn group (the list in
   `moby_groups`). Then sends the group list (guber_group_send). @param centre where the squad
   appears @param spawn_group index of the spawn moby list @param team_arg team word @param
   out_uids receives the five UIDs */
void ranger_bot_squad_send_create_us(vu0_v4 *pos, s32 idx, s32 a2, s32 *out, s32 a4, s32 a5, s32 a6) {
    vu0_v4 tmp;
    s32 ids[5];
    s32 list[8];
    vu0_v4 v;
    struct MsgRecord *msg;
    s16 *s;
    struct Moby *m;
    s32 n;
    s32 i;
    s32 uid;
    s32 second;
    s32 off;
    f32 ang;
    SquadCreateMessageBody *q;
    vu0_v4 *p;
    struct RangerBotSquadFirstWords *w;

    tmp = *pos;
    p = &tmp;
    msg = net_msg_alloc();
    n = 0;
    s = moby_groups_l41_us[idx];
    while ((idx & 0xFF) != 0xFF && idx <= moby_group_total_l41_us && s != 0
           && (s[-1] >= 0 || s == moby_groups_l41_us[idx])) {
        m = &moby_array_base_l41_us[*s & 0x7FFF];
        if (m == 0) break;
        list[n++] = m - moby_array_base_l41_us;
        s++;
    }
    if (msg == 0) return;
    ang = DEG_TO_RAD(180.0f);
    uid = net_next_object_id_us(2);
    second = net_next_object_id_us(2);
    ids[0] = uid;
    off = net_msg_header_us(0, uid, mp_network_state_us.time + 0x1F4, 0x109D, msg);
    q = (SquadCreateMessageBody *)((u8 *)msg + off);
    q->x = p->x;
    q->y = p->y;
    q->z = p->z;
    q->w = p->w;
    w = (struct RangerBotSquadFirstWords *)&q->a2;
    w->team_arg = a2;
    w->group_uid = second;
    w->unk_08 = 0x539;
    w->unk_0C = 0;
    w->unk_10 = a5;
    w->unk_14 = a6;
    w->unk_18 = list[0];
    msg->msg = off + 0x2C;
    out[0] = uid;
    for (i = 1; i < 5; i++) {
        s32 noff;
        SquadCreateMessageBody *r;

        v.x = fast_cos_us(ang) * 2.0f;
        v.y = fast_sin_us(ang) * 2.0f;
        v.z = 0.0f;
        ang = angle_add_us(ang, DEG_TO_RAD(30.0f));
        vec_add_ab(&v, &v, p);
        msg = net_msg_alloc();
        if (msg == 0) return;
        uid = net_next_object_id_us(2);
        noff = net_msg_header_us(0, uid, mp_network_state_us.time + 0x1F4, 0x109D, msg);
        r = (SquadCreateMessageBody *)((u8 *)msg + noff);
        r->x = v.x;
        r->y = v.y;
        r->z = v.z;
        r->w = v.w;
        r->a2 = a2;
        r->uid = second;
        r->unk_18 = 0;
        r->unk_1C = 0;
        r->a5 = a5;
        r->a6 = a6;
        r->index = list[i];
        ids[i] = uid;
        out[i] = uid;
        msg->msg = noff + 0x2C;
    }
    guber_group_send_us(second, i, ids);
}
/* localdecomp:end func_L41_003ED228 */
