#include "common.h"

/* localdecomp:start func_L41_003ED748 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003ED748;
typedef struct {
    f32 x, y, z, w;
    s32 a2;
    s32 uid;
    s32 x18;
    s32 x1C;
    s32 a5;
    s32 a6;
    s32 index;
} Msg_003ED748;
typedef struct { u8 pad[0x100]; } M_003ED748;

extern s16 *D_L41_0028EB60[];
extern s32 D_L41_00248698;
extern M_003ED748 *D_L41_0024865C;
typedef struct { u8 pad[0x128]; s32 time; } G_003ED748;
extern G_003ED748 D_1A5CD0;
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_00197498(s32 n);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L41_0053FB18(s32, s32, s32 *);

/* ranger_bot_squad_send_create: asks every console to create a squad of five computer-controlled units (class 0x109D): one at the centre and four on a circle of radius 2 around it (30 degrees apart), each with its own UID
 * (net_next_object_id(2)), 500 ticks ahead, the shared group UID, the code 0x539, the two extra arguments and the index of one of the spawn mobys of the spawn group (the list in D_L41_0028EB60). Then sends the group list (guber_group_send).
 * @param centre where the squad appears
 * @param spawn_group index of the spawn moby list
 * @param team_arg team word
 * @param out_uids receives the five UIDs */
void func_L41_003ED748(V_003ED748 *centre, s32 spawn_group, s32 team_arg, s32 *out_uids, s32 unused, s32 arg5, s32 arg6) {
    V_003ED748 centre_copy;
    s32 uids[5];
    s32 spawn_mobys[8];
    V_003ED748 position;
    u8 *message;
    s16 *group_entry;
    M_003ED748 *spawn_moby;
    s32 spawn_count;
    s32 i;
    s32 uid;
    s32 group_uid;
    s32 header_size;
    f32 angle;
    Msg_003ED748 *first_body;
    V_003ED748 *centre_ptr;
    s32 *first_words;

    centre_copy = *centre;
    centre_ptr = &centre_copy;
    message = func_L39_0066C2B8();
    spawn_count = 0;
    group_entry = D_L41_0028EB60[spawn_group];
    while ((spawn_group & 0xFF) != 0xFF && spawn_group <= D_L41_00248698 && group_entry != 0
           && (group_entry[-1] >= 0 || group_entry == D_L41_0028EB60[spawn_group])) {
        spawn_moby = &D_L41_0024865C[*group_entry & 0x7FFF];
        if (spawn_moby == 0) break;
        spawn_mobys[spawn_count++] = spawn_moby - D_L41_0024865C;
        group_entry++;
    }
    if (message == 0) return;
    angle = 3.1415927f;
    uid = func_00197498(2);
    group_uid = func_00197498(2);
    uids[0] = uid;
    header_size = func_L39_0066C280(0, uid, D_1A5CD0.time + 0x1F4, 0x109D, message);
    first_body = (Msg_003ED748 *)(message + header_size);
    first_body->x = centre_ptr->x;
    first_body->y = centre_ptr->y;
    first_body->z = centre_ptr->z;
    first_body->w = centre_ptr->w;
    first_words = (s32 *)&first_body->a2;
    first_words[0] = team_arg;
    first_words[1] = group_uid;
    first_words[2] = 0x539;
    first_words[3] = 0;
    first_words[4] = arg5;
    first_words[5] = arg6;
    first_words[6] = spawn_mobys[0];
    *(s32 *)message = header_size + 0x2C;
    out_uids[0] = uid;
    for (i = 1; i < 5; i++) {
        s32 body_offset;
        Msg_003ED748 *body;

        position.x = func_0038D098(angle) * 2.0f;
        position.y = func_0038D0B0(angle) * 2.0f;
        position.z = 0.0f;
        angle = func_0038DAB8(angle, 0.5235988f);
        vec_add_ab(&position, &position, centre_ptr);
        message = func_L39_0066C2B8();
        if (message == 0) return;
        uid = func_00197498(2);
        body_offset = func_L39_0066C280(0, uid, D_1A5CD0.time + 0x1F4, 0x109D, message);
        body = (Msg_003ED748 *)(message + body_offset);
        body->x = position.x;
        body->y = position.y;
        body->z = position.z;
        body->w = position.w;
        body->a2 = team_arg;
        body->uid = group_uid;
        body->x18 = 0;
        body->x1C = 0;
        body->a5 = arg5;
        body->a6 = arg6;
        body->index = spawn_mobys[i];
        uids[i] = uid;
        out_uids[i] = uid;
        *(s32 *)message = body_offset + 0x2C;
    }
    func_L41_0053FB18(group_uid, i, uids);
}
/* localdecomp:end func_L41_003ED748 */
