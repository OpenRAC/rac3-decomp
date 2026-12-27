#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"
extern f32 vec_length_us(void *);

/* localdecomp:start func_L40_003ED7C8 */
#include "vu0.h"


__asm__(".extern D_L40_00246F14_003ED7C8, 4");
extern f32 D_L40_00246F14_003ED7C8;
extern struct MpNetworkState mp_network_state_us;
extern void squad_hide_overlapping_members(void *);
extern void squad_bot_hop_target(u8 *, vu0_v4 *, f32);
extern f32 line_clear_fraction(vu0_v4 *, vu0_v4 *, s32, void *, f32);
extern s32 segment_clear_of_walls_mp(vu0_v4 *, vu0_v4 *, s32);
extern f32 arithmetic_series_step(f32, s32);
extern void vec4_copy_discard(vu0_v4 *);
extern void squad_restore_members(void *);

/*
 * Probably repositions an actor: computes ticks left from a timestamp, then tries up to three
 * candidate positions with trace and ground checks. On success stores the chosen point and
 * heading, else sets state 0x17.
 */
void squad_bot_plan_hop_us(struct Moby *a0, s32 uid, s32 send) {
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 tmp;
    HopBotVars *state = a0->pvar;
    s32 n;
    f32 dist;
    f32 t;
    s32 hit;
    struct MsgRecord *msg;
    u8 *p;

    n = (f32)(state->unk_2B4 + (s32)D_L40_00246F14_003ED7C8 - mp_network_state_us.time) * 0.06f;
    state->frames_left = n;
    dist = vec_length_us(&state->unk_110);
    if (n <= 0) {
        return;
    }
    squad_hide_overlapping_members(a0);
    pos = a0->position;
    pos.z += state->half_width + state->unk_74;
    squad_bot_hop_target((u8 *)a0, &out, 0.0f);
    t = line_clear_fraction(&pos, &out, 0, a0, state->half_width);
    hit = segment_clear_of_walls_mp(&pos, &out, 0);
    if (t != 1.0f || hit == 0) {
        squad_bot_hop_target((u8 *)a0, &out, 0.0f);
        t = line_clear_fraction(&pos, &out, 0, a0, state->half_width);
        hit = segment_clear_of_walls_mp(&pos, &out, 0);
        if ((t != 1.0f || hit == 0) && state->counter == 1) {
            squad_bot_hop_target((u8 *)a0, &out, arithmetic_series_step(dist, n));
            t = line_clear_fraction(&pos, &out, 0, a0, state->half_width);
            hit = segment_clear_of_walls_mp(&pos, &out, 0);
        }
    }
    if (t == 1.0f && hit == 1) {
        out.z = a0->position.z;
        state->position = out;
        state->rotation = a0->rotation;
        state->unk_380 = state->unk_110;
        state->counter = 0;
    } else if (state->counter <= 0) {
        a0->state = 0x17;
        state->position = state->position2;
        state->rotation = a0->rotation;
        state->unk_380 = state->unk_110;
        state->counter++;
    } else {
        state->position = a0->position;
        state->rotation = a0->rotation;
        out = state->position;
        qzero(&state->unk_110);
        qzero(&state->unk_380);
        tmp = a0->position;
        vec4_copy_discard(&tmp);
        state->counter = 0;
    }
    squad_restore_members(a0);
    if (send == 1 && a0->state == 0x18) {
        msg = net_msg_alloc();
        if (msg != 0) {
            p = (u8 *)msg + ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header_us)(1, uid, mp_network_state_us.time + 100, 2, msg);
            *(HopMessageQuadword *)p = *(HopMessageQuadword *)&out;
            p += 16;
            *(HopMessageQuadword *)p = *(HopMessageQuadword *)&a0->rotation;
            p += 16;
            *(HopMessageQuadword *)p = *(HopMessageQuadword *)&state->unk_110;
            p += 16;
            *(s32 *)p = mp_network_state_us.time;
            p += 4;
            msg->msg = p - (u8 *)msg;
        }
    }
}
/* localdecomp:end func_L40_003ED7C8 */
