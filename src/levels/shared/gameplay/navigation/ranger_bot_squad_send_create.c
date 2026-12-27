#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/navigation/ranger_bot_squad_send_create.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L41_003ED748 */
#include "vu0.h"

extern s16 *moby_groups[];
extern s32 moby_group_total;
extern struct Moby *moby_array;
extern struct MpNetworkState mp_network_state;
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);
extern s32 net_next_object_id(s32 n);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void guber_group_send(s32, s32, s32 *);

/*
 * Asks every console to create a squad of five computer-controlled units (class 0x109D): one at
 * the centre and four on a circle of radius 2 around it (30 degrees apart), each with its own UID
 * (net_next_object_id(2)), 500 ticks ahead, the shared group UID, the code 0x539, the two extra
 * arguments and the index of one of the spawn mobys of the spawn group (the list in
 * `moby_groups`). Then sends the group list (guber_group_send).
 * @param centre where the squad appears
 * @param spawn_group index of the spawn moby list
 * @param team_arg team word
 * @param out_uids receives the five UIDs.
 */
void ranger_bot_squad_send_create(vu0_v4 *centre, s32 spawn_group, s32 team_arg, s32 *out_uids, s32 unused, s32 arg5, s32 arg6) {
    vu0_v4 centre_copy;
    s32 uids[5];
    s32 spawn_mobys[8];
    vu0_v4 position;
    struct MsgRecord *message;
    s16 *group_entry;
    struct Moby *spawn_moby;
    s32 spawn_count;
    s32 i;
    s32 uid;
    s32 group_uid;
    s32 header_size;
    f32 angle;
    SquadCreateMessageBody *first_body;
    vu0_v4 *centre_ptr;
    struct RangerBotSquadFirstWords *first_words;

    centre_copy = *centre;
    centre_ptr = &centre_copy;
    message = net_msg_alloc();
    spawn_count = 0;
    group_entry = moby_groups[spawn_group];
    while ((spawn_group & 0xFF) != 0xFF && spawn_group <= moby_group_total && group_entry != 0
           && (group_entry[-1] >= 0 || group_entry == moby_groups[spawn_group])) {
        spawn_moby = &moby_array[*group_entry & 0x7FFF];
        if (spawn_moby == 0) break;
        spawn_mobys[spawn_count++] = spawn_moby - moby_array;
        group_entry++;
    }
    if (message == 0) return;
    angle = 3.1415927f;
    uid = net_next_object_id(2);
    group_uid = net_next_object_id(2);
    uids[0] = uid;
    header_size = net_msg_header(0, uid, mp_network_state.time + 0x1F4, 0x109D, message);
    first_body = (SquadCreateMessageBody *)((u8 *)message + header_size);
    first_body->x = centre_ptr->x;
    first_body->y = centre_ptr->y;
    first_body->z = centre_ptr->z;
    first_body->w = centre_ptr->w;
    first_words = (struct RangerBotSquadFirstWords *)&first_body->a2;
    first_words->team_arg = team_arg;
    first_words->group_uid = group_uid;
    first_words->unk_08 = 0x539;
    first_words->unk_0C = 0;
    first_words->unk_10 = arg5;
    first_words->unk_14 = arg6;
    first_words->unk_18 = spawn_mobys[0];
    message->msg = header_size + 0x2C;
    out_uids[0] = uid;
    for (i = 1; i < 5; i++) {
        s32 body_offset;
        SquadCreateMessageBody *body;

        position.x = fast_cos(angle) * 2.0f;
        position.y = fast_sin(angle) * 2.0f;
        position.z = 0.0f;
        angle = angle_add(angle, 0.5235988f);
        vec_add_ab(&position, &position, centre_ptr);
        message = net_msg_alloc();
        if (message == 0) return;
        uid = net_next_object_id(2);
        body_offset = net_msg_header(0, uid, mp_network_state.time + 0x1F4, 0x109D, message);
        body = (SquadCreateMessageBody *)((u8 *)message + body_offset);
        body->x = position.x;
        body->y = position.y;
        body->z = position.z;
        body->w = position.w;
        body->a2 = team_arg;
        body->uid = group_uid;
        body->unk_18 = 0;
        body->unk_1C = 0;
        body->a5 = arg5;
        body->a6 = arg6;
        body->index = spawn_mobys[i];
        uids[i] = uid;
        out_uids[i] = uid;
        message->msg = body_offset + 0x2C;
    }
    guber_group_send(group_uid, i, uids);
}
/* localdecomp:end func_L41_003ED748 */
