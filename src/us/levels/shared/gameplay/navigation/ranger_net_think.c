#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/spline.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "structs/moby.h"
extern f32 vec_distance_xy_us(void *a, void *b);

/* localdecomp:start func_L40_0040A500 */
__asm__(".extern D_L40_0024145C_b, 4");
extern s32 D_L40_0024145C_b;
extern s32 mp_map_id_us[] __attribute__((section(".sdata")));
extern s32 *D_L40_0028FF00[]; /* the map's paths: a count, then 16-byte points from +0x10 */
extern s32 net_time_us[];
extern s32 target_find(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);
extern s32 target_resolve(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern s32 rand_below_mp_us(s32 n);
extern s32 rand_int_mp_us(s32 lo, s32 hi);

/* The Ranger class's network think callback: find a target (state 1) or keep it (state 2), and
   step along the path, telling the other consoles. */
void ranger_net_think_us(struct Moby *m) {
    struct RangerNetThinkRecord *v;
    s32 uid;
    vu0_v4 pos;

    if (m == 0) {
        return;
    }
    v = m->pvar;
    uid = *(s32 *)m->guber;
    if (v->state == 0) {
        v->state = 1;
    }
    switch (v->state) {
    case 1:
    {
        s32 t;
        s32 n;
        s32 i;
        s32 old;
        s32 *path;
        struct MsgRecord *msg;
        u8 *p;
        f32 r;

        if (v->team == -1) {
            return;
        }
        r = -1.0f;
        if (D_L40_0024145C_b == 0x2D || D_L40_0024145C_b == 0x37) {
            r = 10.0f;
        }
        t = target_find(m, v->team, 0, v->current_target, -1.0f, r, v->height_limit);
        if (t != -1) {
            struct MsgRecord *msg1;
            u8 *p1;

            msg1 = net_msg_alloc();
            if (msg1 == 0) {
                return;
            }
            p1 = (u8 *)msg1 + net_msg_header_us(1, uid, net_time_us[0] + 500, 0, msg1);
            *(s32 *)p1 = t;
            p1 += 4;
            msg1->msg = p1 - (u8 *)msg1;
            v->uid = t;
            v->state = 2;
            return;
        }
        if (v->map_path_index == -1) {
            return;
        }
        path = D_L40_0028FF00[v->map_path_index];
        if (v->old2 != -1 && !(vec_distance_xy_us(&m->position, &((SplinePath *) path)->points[v->old2]) < 1.0f)) {
            return;
        }
        if (rand_below_mp_us(0x63)) {
            return;
        }
        if (v->unk_3DC == 0) {
            v->unk_3DC = 1;
        }
        n = path[0];
        i = v->old2 + v->unk_3DC;
        if (n - 1 < i) {
            v->unk_3DC = -1;
            i = n - 2;
        }
        if (i < 0) {
            i = 0;
            v->unk_3DC = 1;
        }
        old = v->old2;
        if (i == old) {
            return;
        }
        v->old2 = i;
        v->old = i;
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        p = (u8 *)msg + net_msg_header_us(1, uid, net_time_us[0] + 500, 3, msg);
        *(s32 *)p = i;
        p += 4;
        *(s32 *)p = old;
        p += 4;
        msg->msg = p - (u8 *)msg;
        return;
    }
    case 2:
    {
        s32 t;
        s32 i;
        s32 old;
        s32 idx;
        s32 *path;
        struct MsgRecord *msg;
        u8 *p;
        f32 r;
        f32 best;
        f32 d;
        s32 delay;

        path = 0;
        if (v->map_path_index != -1) {
            path = D_L40_0028FF00[v->map_path_index];
        }
        r = -1.0f;
        if (mp_map_id_us[0] == 0x2D || mp_map_id_us[0] == 0x37) {
            r = 10.0f;
        }
        t = target_find(m, v->team, 0, v->current_target + 7.0f, -1.0f, r, v->height_limit);
        if (v->uid != t) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            p = (u8 *)msg + net_msg_header_us(1, uid, net_time_us[0] + 500, 0, msg);
            *(s32 *)p = t;
            p += 4;
            msg->msg = p - (u8 *)msg;
            v->state = 2;
            v->uid = t;
        }
        if (t == -1) {
            v->state = 1;
            return;
        }
        idx = v->old;
        if (v->map_path_index != -1 && path != 0 && vec_distance_xy_us(&m->position, &((SplinePath *) path)->points[idx]) < 0.5f && !rand_below_mp_us(0x63)) {
            best = 99999.0f;
            if (!target_resolve(v->uid, &pos, -1, 1)) {
                return;
            }
            for (i = 0; i < path[0]; i++) {
                d = vec_distance_xy_us(&pos, &((SplinePath *) path)->points[i]);
                if (d < best) {
                    best = d;
                    idx = i;
                }
            }
        }
        if (v->map_path_index == -1) {
            return;
        }
        old = v->old;
        if (idx == old) {
            return;
        }
        if (idx < old) {
            idx = old - 1;
        } else {
            idx = old + 1;
        }
        v->old = idx;
        v->old2 = idx;
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        delay = rand_int_mp_us(0, 300) + 500;
        p = (u8 *)msg + net_msg_header_us(1, uid, net_time_us[0] + delay, 2, msg);
        *(s32 *)p = idx;
        p += 4;
        msg->msg = p - (u8 *)msg;
        return;
    }
    }
}
/* localdecomp:end func_L40_0040A500 */
