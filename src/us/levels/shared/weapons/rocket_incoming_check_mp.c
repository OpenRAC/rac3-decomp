#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0054BED0 */
#include "vu0.h"
extern struct MpNetworkState mp_network_state_us;
extern s32 rocket_status_message_id_mp_us;
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Tests whether a moving sphere in front of the moby can reach the given point (distance within 2.9
 * radii, clear line of sight twice), and if so sends a message (byte 2 set, with the moby's two
 * ids) through `dme_send_app_us` unless a global flag blocks it. */
void rocket_incoming_check_mp_us(struct Moby *m, vu0_v4 *p1, vu0_v4 *p2, f32 dist) {
    RocketIncomingVars *v = m->pvar;
    vu0_v4 tmp;
    vu0_v4 a;
    vu0_v4 b;
    RocketStatusMessage msg;
    f32 d;
    s32 hit;

    if (v->unk_6D == 0 || v->unk_6C != 0) {
        return;
    }
    if (!(dist <= v->scale * 2.9f)) {
        return;
    }
    vec_scale_us(&tmp, &v->unk_30, v->scale * 2.0f);
    vec_add_ba(&a, &m->position, &tmp);
    vec_scale_us(&tmp, p2, 2.0f);
    vec_add_ba(&b, p1, &tmp);
    vec_add_ab(&b, &b, &v->unk_40);
    if (!(vec_distance_us(&b, &a) <= v->scale)) {
        return;
    }
    if (coll_line_us(&a, &b, 0x12, v->unk_58->unk_2524, 0) != 0) {
        return;
    }
    d = vec_distance_us(p1, &a);
    if (coll_line_us(&a, p1, 0x12, v->unk_58->unk_2524, 0) != 0) {
        return;
    }
    hit = 0;
    if (d <= v->scale) {
        hit = 1;
    } else {
        vec_scale_us(&tmp, &v->unk_30, v->scale);
        vec_add_ab(&a, &m->position, &tmp);
        if (vec_distance_us(p1, &a) <= v->scale) {
            hit = 1;
        }
    }
    if (hit) {
        msg.unk_00 = v->unk_64;
        msg.unk_02 = v->unk_68;
        msg.unk_01 = 2;
        if (mp_network_state_us.offline == 0) {
            dme_send_app_us(mp_network_state_us.reliable | 0xC0, mp_network_state_us.connection, -1, rocket_status_message_id_mp_us, 3, &msg);
        }
    }
}
/* localdecomp:end func_L39_0054BED0 */
