#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"

/* declared by functions of L40_003ED980.c, which this file was cut from */
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EDBC0 */
#include "vu0.h"

extern f32 vec_length(void *);
extern f32 arithmetic_series_sum(s32, f32, f32);
extern void vec_set_length(void *, void *, f32);

/*
 * Computes the point a squad bot would hop to next: its velocity direction (pVar +0x110), turned
 * by angle, with the length chosen by `arithmetic_series_sum`, on the ground plane, offset by the
 * body height.
 * @param a0 the bot moby.
 * @param out receives the point.
 * @param angle the turn in radians (0 for straight on).
 */
void squad_bot_hop_target(struct Moby *moby, vu0_v4 *out, f32 angle) {
    struct SquadBotVars *pvar = moby->pvar;
    vu0_v4 *velocity = (vu0_v4 *)&pvar->unk_78[152];

    pvar->unk_118 = 0.0f;
    vec_set_length(out, velocity, arithmetic_series_sum(pvar->count, vec_length(velocity), angle));
    out->z = 0.0f;
    vec_add_ba(out, out, &moby->position);
    out->z += pvar->half_width + pvar->unk_74;
}
/* localdecomp:end func_L40_003EDBC0 */

/* localdecomp:start func_L40_003EDC68 */
#include "vu0.h"


__asm__(".extern D_L40_00246D94, 4");
extern f32 squad_bot_hop_duration;
extern struct MpNetworkState mp_network_state;
extern void squad_hide_overlapping_members(void *);
extern void squad_bot_hop_target(struct Moby *, vu0_v4 *, f32);
extern f32 line_clear_fraction(vu0_v4 *, vu0_v4 *, s32, void *, f32);
extern s32 segment_clear_of_walls_mp(vu0_v4 *, vu0_v4 *, s32);
extern f32 arithmetic_series_step(f32, s32);
extern void vec4_copy_discard(vu0_v4 *);
extern void squad_restore_members(void *);

/*
 * Plans a squad bot's next hop. It tries the straight-on point, then a straight retry, then a
 * turned point (`arithmetic_series_step`) and keeps the first that passes the line test
 * (`line_clear_fraction`) and the ground test (`segment_clear_of_walls_mp`). When none fits, the
 * bot goes to state 0x17 once and is stood still on the second failure. The result goes to pVar
 * +0x2D0 (destination), +0x370 and +0x380. When send is 1 and the bot is in state 0x18, it queues
 * a type-1 message (channel 2) holding the destination, the direction, the velocity and the frame,
 * so the other consoles follow the same hop.
 * @param a0 the bot moby.
 * @param uid the bot's guber UID.
 * @param send 1 on the owning console (moby_guber_kind), else 0.
 */
void squad_bot_plan_hop(struct Moby *moby, s32 uid, s32 send) {
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 tmp;
    HopBotVars *pvar = moby->pvar;
    s32 frames_left;
    f32 dist;
    f32 t;
    s32 hit;
    struct MsgRecord *msg;
    u8 *wp;

    frames_left = (f32)(pvar->unk_2B4 + (s32)squad_bot_hop_duration - mp_network_state.time) * 0.06f;
    pvar->frames_left = frames_left;
    dist = vec_length(&pvar->unk_110);
    if (frames_left <= 0) {
        return;
    }
    squad_hide_overlapping_members(moby);
    pos = moby->position;
    pos.z += pvar->half_width + pvar->unk_74;
    squad_bot_hop_target(moby, &out, 0.0f);
    t = line_clear_fraction(&pos, &out, 0, moby, pvar->half_width);
    hit = segment_clear_of_walls_mp(&pos, &out, 0);
    if (t != 1.0f || hit == 0) {
        squad_bot_hop_target(moby, &out, 0.0f);
        t = line_clear_fraction(&pos, &out, 0, moby, pvar->half_width);
        hit = segment_clear_of_walls_mp(&pos, &out, 0);
        if ((t != 1.0f || hit == 0) && pvar->counter == 1) {
            squad_bot_hop_target(moby, &out, arithmetic_series_step(dist, frames_left));
            t = line_clear_fraction(&pos, &out, 0, moby, pvar->half_width);
            hit = segment_clear_of_walls_mp(&pos, &out, 0);
        }
    }
    if (t == 1.0f && hit == 1) {
        out.z = moby->position.z;
        pvar->position = out;
        pvar->rotation = moby->rotation;
        pvar->unk_380 = pvar->unk_110;
        pvar->counter = 0;
    } else if (pvar->counter <= 0) {
        moby->state = 0x17;
        pvar->position = pvar->position2;
        pvar->rotation = moby->rotation;
        pvar->unk_380 = pvar->unk_110;
        pvar->counter++;
    } else {
        pvar->position = moby->position;
        pvar->rotation = moby->rotation;
        out = pvar->position;
        qzero(&pvar->unk_110);
        qzero(&pvar->unk_380);
        tmp = moby->position;
        vec4_copy_discard(&tmp);
        pvar->counter = 0;
    }
    squad_restore_members(moby);
    if (send == 1 && moby->state == 0x18) {
        msg = net_msg_alloc();
        if (msg != 0) {
            wp = (u8 *)msg + ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header)(1, uid, mp_network_state.time + 100, 2, msg);
            *(HopMessageQuadword *)wp = *(HopMessageQuadword *)&out;
            wp += 16;
            *(HopMessageQuadword *)wp = *(HopMessageQuadword *)&moby->rotation;
            wp += 16;
            *(HopMessageQuadword *)wp = *(HopMessageQuadword *)&pvar->unk_110;
            wp += 16;
            *(s32 *)wp = mp_network_state.time;
            wp += 4;
            msg->msg = wp - (u8 *)msg;
        }
    }
}
/* localdecomp:end func_L40_003EDC68 */

/* localdecomp:start func_L40_003EE008 */
#include "vu0.h"

extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern f32 vec_distance(void *, void *);

/*
 * Picks a random aim point around the bot's target (pVar +0x360) and checks it.
 * @param a0 the bot moby.
 * @return 1 when the point is close (7 or less) and the line to it is clear, else 0.
 */
s32 squad_bot_pick_aim_point(struct Moby *moby) {
    vu0_v4 jitter;
    struct SquadBotVars *pvar = moby->pvar;
    vu0_v4 *pos = &moby->position;
    vu0_v4 *aim_point = &pvar->scratch_pos;

    vec_random_direction_length(&jitter.x, 1.5f, 2.5f);
    jitter.z = 0.0f;
    vec_add_ab(aim_point, &jitter, &pvar->unk_360);
    pvar->scratch_pos.z += 1.0f;
    pvar->scratch_pos.z = raycast_down_height_front(aim_point, 0, 0.5f, 0) + 0.5f;
    if (vec_distance(aim_point, pos) > 7.0f) {
        pvar->unk_2B0 = 0;
        return 0;
    }
    if (line_clear_fraction(pos, aim_point, 0, moby, pvar->half_width) > 0.9f) {
        pvar->unk_2B0 = 1;
        return 1;
    }
    pvar->unk_2B0 = 0;
    return 0;
}
/* localdecomp:end func_L40_003EE008 */
