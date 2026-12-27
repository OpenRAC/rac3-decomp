#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_network_records.h"
#include "vu0.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L40_003EBBF8 */
extern struct MpNetworkState mp_network_state_us;
extern void net_msg_send_destroy_us(void *);
extern s32 target_resolve(s32 uid, void *pos, s32 a2, s32 a3);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ball_bot_explode_effects(void *);
extern void moby_guber_destroy_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern struct MsgRecord2 *net_msg_recv_free(struct MsgRecord2 *, void *);
extern f32 vec_distance_xy_us(void *, void *);

/* Per-frame event handling for a networked moby: on death state resets it, otherwise walks its
 * message list and reacts to type 1 (start a sound, store a target) or type 2 (spawn an effect and
 * reset), then tracks the target distance. */
void ball_bot_net_messages_us(void *a, void *b) {
    struct Moby *m = b;
    struct BallBotNetVars *v = m->pvar;
    struct GuberRecord *net = m->guber;
    struct MsgRecord2 *n;
    struct BallBotNetHeader *e;
    s32 r;
    s32 t;
    vu0_v4 pos;

    if (v->unk_3E == 2) {
        net_msg_send_destroy_us(a);
        moby_guber_destroy_us(m);
        moby_set_state(m, 0x25, -1);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(m, 1);
        return;
    }
    for (n = net->msg; n != 0; ) {
        e = &n->state;
        if (mp_network_state_us.time < e->unk_08) {
            n = n->msg;
            continue;
        }
        switch (e->state) {
        case 1:
            r = target_resolve(e->uid, &pos, -1, 0);
            if (r != 0) {
                class_sound_play_mp(3, 0, m, 0x109A);
                v->target_moby = r;
                v->uid = e->uid;
            }
            break;
        case 2:
            if (moby_guber_kind(m) == 0) {
                explosion_spawn_us(&m->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                  0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            ball_bot_explode_effects(m);
        moby_guber_destroy_us(m);
        moby_set_state(m, 0x25, -1);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(m, 1);
            return;
        }
        n = net_msg_recv_free(n, &net->msg);
    }
    if (v->uid != 0) {
        v->unk_234 = 0;
        t = target_resolve(v->uid, &v->unk_220, v->team_2AC, 0);
        v->target_moby = t;
        if (t != 0 && vec_distance_xy_us(&m->position, &v->unk_220) <= v->unk_244 + 5.0f &&
            vec_distance_xy_us(&m->position, &v->unk_2C0) < v->unk_244 * 3.0f) {
            v->unk_234 = 1;
        }
    }
}
/* localdecomp:end func_L40_003EBBF8 */
