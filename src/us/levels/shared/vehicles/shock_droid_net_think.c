#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "structs/vehicles_types.h"
extern s32 frame_counter_l40_us;
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L40_003F37A0 */
#include "vu0.h"


extern s32 net_time_us[];
extern WaterPlaneDrawTeamCodeTable *team_code_table_us __attribute__((section(".data")));
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, struct MsgRecord *);
extern f32 func_L39_005B25C8_003F37A0(void);
extern f32 rand_range_mp_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 target_find(void *, s32, s32, s32, f32, f32, f32);
extern u8 *target_resolve(s32, void *, s32, s32);

/* Multiplayer net-sync state machine for a moby (states 1, 4, 10): picks a random point near its
 * anchor every 201 ticks, requests a target via `target_find`, and sends the choices as network
 * messages, dropping the target when it is too far. */
void shock_droid_net_think_us(struct Moby *m) {
    struct ShockDroidNetThinkVars *v = m->pvar;
    s32 uid = *(s32 *)m->guber;
    s32 st;
    struct MsgRecord *p;
    u8 *q;
    s32 tg;
    vu0_v4 buf;

    if (v->step == 0) {
        v->step = 1;
    }
    st = v->step;
    switch (st) {
    case 1: {
        if (++v->counter >= 0xC9) {
            f32 zero = 0.0f;
            f32 ang;
            f32 r;
            v->counter = 0;
            ang = func_L39_005B25C8_003F37A0();
            r = rand_range_mp_us(zero, 3.0f);
            buf.x = fast_cos_us(ang) * r;
            buf.y = fast_sin_us(ang) * r;
            buf.z = zero;
            vec_add_ab(&v->unk_220, &v->unk_1F0, &buf);
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            q = (u8 *)p + net_msg_header_us(1, uid, net_time_us[0] + 0x1F4, 0, p);
            *(WaterPlaneDrawView *)q = *(WaterPlaneDrawView *)&v->unk_220;
            q += 0x10;
            p->msg = q - (u8 *)p;
        }
        v->target = target_find(m, team_code_table_us->tbl[v->unk_2AC], 0, 0, 28.0f, -1.0f, 3.0f);
        if (v->target == -1) {
            return;
        }
        p = net_msg_alloc();
        if (p == 0) {
            return;
        }
        q = (u8 *)p + net_msg_header_us(1, uid, net_time_us[0] + 0x1F4, 1, p);
        *(s32 *)q = v->target;
        q += 4;
        p->msg = q - (u8 *)p;
        v->step = 4;
        break;
    }
    case 4:
        if (target_resolve(v->target, &buf, -1, 0) == 0 &&
            (frame_counter_l40_us & 0x3F) == (((s32)m >> 8) & 0x3F)) {
            tg = target_find(m, team_code_table_us->tbl[v->unk_2AC], 0, 0, 28.0f, -1.0f, 3.0f);
            v->target = tg;
            if (tg != -1) {
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                q = (u8 *)p + net_msg_header_us(1, uid, net_time_us[0] + 0x1F4, 1, p);
                *(s32 *)q = v->target;
                q += 4;
                p->msg = q - (u8 *)p;
                v->step = st;
            } else {
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                p->msg = net_msg_header_us(1, uid, net_time_us[0] + 0x1F4, 2, p);
                v->step = 1;
            }
            return;
        }
        if (m->state == 4 && anim_frame_reached_us(m, 14.0f) != 0) {
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            p->msg = net_msg_header_us(1, uid, net_time_us[0] + 0x1F4, 2, p);
            v->step = 10;
            return;
        }
        if (vec_distance_xy_us(&buf, &v->unk_1F0) > 35.0f) {
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            tg = net_msg_header_us(1, uid, net_time_us[0] + 0x1F4, 2, p);
            v->step = 10;
            p->msg = tg;
        }
        break;
    case 10:
        if (v->unk_2C4 >= 0xC9) {
            v->unk_2C4 = 0;
            v->step = 1;
        } else {
            v->unk_2C4 = v->unk_2C4 + 1;
        }
        break;
    }
}
/* localdecomp:end func_L40_003F37A0 */
