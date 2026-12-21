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
    V_003ED748 tmp;
    s32 ids[5];
    s32 list[8];
    V_003ED748 v;
    u8 *message;
    s16 *s;
    M_003ED748 *m;
    s32 n;
    s32 i;
    s32 uid;
    s32 group_uid;
    s32 off;
    f32 ang;
    Msg_003ED748 *q;
    V_003ED748 *centre_ptr;
    s32 *w;

    tmp = *centre;
    centre_ptr = &tmp;
    message = func_L39_0066C2B8();
    n = 0;
    s = D_L41_0028EB60[spawn_group];
    while ((spawn_group & 0xFF) != 0xFF && spawn_group <= D_L41_00248698 && s != 0
           && (s[-1] >= 0 || s == D_L41_0028EB60[spawn_group])) {
        m = &D_L41_0024865C[*s & 0x7FFF];
        if (m == 0) break;
        list[n++] = m - D_L41_0024865C;
        s++;
    }
    if (message == 0) return;
    ang = 3.1415927f;
    uid = func_00197498(2);
    group_uid = func_00197498(2);
    ids[0] = uid;
    off = func_L39_0066C280(0, uid, D_1A5CD0.time + 0x1F4, 0x109D, message);
    q = (Msg_003ED748 *)(message + off);
    q->x = centre_ptr->x;
    q->y = centre_ptr->y;
    q->z = centre_ptr->z;
    q->w = centre_ptr->w;
    w = (s32 *)&q->a2;
    w[0] = team_arg;
    w[1] = group_uid;
    w[2] = 0x539;
    w[3] = 0;
    w[4] = arg5;
    w[5] = arg6;
    w[6] = list[0];
    *(s32 *)message = off + 0x2C;
    out_uids[0] = uid;
    for (i = 1; i < 5; i++) {
        s32 noff;
        Msg_003ED748 *r;

        v.x = func_0038D098(ang) * 2.0f;
        v.y = func_0038D0B0(ang) * 2.0f;
        v.z = 0.0f;
        ang = func_0038DAB8(ang, 0.5235988f);
        vec_add_ab(&v, &v, centre_ptr);
        message = func_L39_0066C2B8();
        if (message == 0) return;
        uid = func_00197498(2);
        noff = func_L39_0066C280(0, uid, D_1A5CD0.time + 0x1F4, 0x109D, message);
        r = (Msg_003ED748 *)(message + noff);
        r->x = v.x;
        r->y = v.y;
        r->z = v.z;
        r->w = v.w;
        r->a2 = team_arg;
        r->uid = group_uid;
        r->x18 = 0;
        r->x1C = 0;
        r->a5 = arg5;
        r->a6 = arg6;
        r->index = list[i];
        ids[i] = uid;
        out_uids[i] = uid;
        *(s32 *)message = noff + 0x2C;
    }
    func_L41_0053FB18(group_uid, i, ids);
}
/* localdecomp:end func_L41_003ED748 */
