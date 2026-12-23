#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L40_003ED980.c, which this file was cut from */
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EDBC0 */
#include "vu0.h"

extern f32 vec_length(void *);
extern f32 arithmetic_series_sum(s32, f32, f32);
extern void vec_set_length(void *, void *, f32);

/* squad_bot_hop_target: Computes the point a squad bot would hop to next: its velocity direction (pVar +0x110), turned by angle, with the length chosen by `arithmetic_series_sum`, on the ground plane, offset by the body height.
 * @param a0 the bot moby.
 * @param out receives the point.
 * @param angle the turn in radians (0 for straight on).
 */
void squad_bot_hop_target(u8 *moby, vu0_v4 *out, f32 angle) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 *velocity = (vu0_v4 *)(pvar + 0x110);

    *(f32 *)(pvar + 0x118) = 0.0f;
    vec_set_length(out, velocity, arithmetic_series_sum(*(s32 *)(pvar + 0x250), vec_length(velocity), angle));
    out->z = 0.0f;
    vec_add_ba(out, out, moby + 0x10);
    out->z += *(f32 *)(pvar + 0x70) + *(f32 *)(pvar + 0x74);
}
/* localdecomp:end func_L40_003EDBC0 */

/* localdecomp:start func_L40_003EDC68 */
/* log: u8* offsets, if/else-if/else: 105 diff (default as: gp-lit floats; ps2as inline). struct views
   of moby/vars: no change. Copy order 2D0, 370, 380 (retail's alias-forced schedule) -> 6 diff and the
   cross-jumped i258 = 0. Last block: out = state->v2D0 after the 370 copy -> MATCH with --as ps2as.
   qzero() for retail's bare sq $zero. */
#include "vu0.h"

typedef struct {
    u8 b[16];
} HopMessageQuadword;
typedef struct {
    u8 pad0[0x128];
    s32 time;
} HopNetworkState;
typedef struct {
    u8 pad0[0x70];
    f32 f70;
    f32 f74;
    u8 pad78[0x110 - 0x78];
    vu0_v4 v110;
    u8 pad120[0x250 - 0x120];
    s32 i250;
    u8 pad254[4];
    s32 i258;
    u8 pad25C[0x2B4 - 0x25C];
    s32 i2B4;
    u8 pad2B8[0x2D0 - 0x2B8];
    vu0_v4 v2D0;
    vu0_v4 v2E0;
    u8 pad2F0[0x370 - 0x2F0];
    vu0_v4 v370;
    vu0_v4 v380;
} HopBotVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    HopBotVars *vars;
    u8 pad6C[0xF0 - 0x6C];
    vu0_v4 vF0;
} HopBotMoby;

__asm__(".extern D_L40_00246D94, 4");
extern f32 squad_bot_hop_duration;
extern HopNetworkState mp_network_state;
extern f32 vec_length(void *);
extern void squad_hide_overlapping_members(void *);
extern void squad_bot_hop_target(u8 *, vu0_v4 *, f32);
extern f32 line_clear_fraction(vu0_v4 *, vu0_v4 *, s32, void *, f32);
extern s32 segment_clear_of_walls_mp(vu0_v4 *, vu0_v4 *, s32);
extern f32 arithmetic_series_step(f32, s32);
extern void vec4_copy_discard(vu0_v4 *);
extern void squad_restore_members(void *);
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, void *, void *);

/* squad_bot_plan_hop: Plans a squad bot's next hop. It tries the straight-on point, then a straight retry, then a turned point (`arithmetic_series_step`) and keeps the first that
 * passes the line test (`line_clear_fraction`) and the ground test (`segment_clear_of_walls_mp`). When none fits, the bot goes to state 0x17 once and is stood still on the second failure.
 * The result goes to pVar +0x2D0 (destination), +0x370 and +0x380. When send is 1 and the bot is in state 0x18, it queues a type-1 message (channel 2) holding
 * the destination, the direction, the velocity and the frame, so the other consoles follow the same hop.
 * @param a0 the bot moby.
 * @param uid the bot's guber UID.
 * @param send 1 on the owning console (moby_guber_kind), else 0.
 */
void squad_bot_plan_hop(HopBotMoby *moby, s32 uid, s32 send) {
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 tmp;
    HopBotVars *pvar = moby->vars;
    s32 frames_left;
    f32 dist;
    f32 t;
    s32 hit;
    u8 *msg;
    u8 *wp;

    frames_left = (f32)(pvar->i2B4 + (s32)squad_bot_hop_duration - mp_network_state.time) * 0.06f;
    pvar->i250 = frames_left;
    dist = vec_length(&pvar->v110);
    if (frames_left <= 0) {
        return;
    }
    squad_hide_overlapping_members(moby);
    pos = moby->pos;
    pos.z += pvar->f70 + pvar->f74;
    squad_bot_hop_target((u8 *)moby, &out, 0.0f);
    t = line_clear_fraction(&pos, &out, 0, moby, pvar->f70);
    hit = segment_clear_of_walls_mp(&pos, &out, 0);
    if (t != 1.0f || hit == 0) {
        squad_bot_hop_target((u8 *)moby, &out, 0.0f);
        t = line_clear_fraction(&pos, &out, 0, moby, pvar->f70);
        hit = segment_clear_of_walls_mp(&pos, &out, 0);
        if ((t != 1.0f || hit == 0) && pvar->i258 == 1) {
            squad_bot_hop_target((u8 *)moby, &out, arithmetic_series_step(dist, frames_left));
            t = line_clear_fraction(&pos, &out, 0, moby, pvar->f70);
            hit = segment_clear_of_walls_mp(&pos, &out, 0);
        }
    }
    if (t == 1.0f && hit == 1) {
        out.z = moby->pos.z;
        pvar->v2D0 = out;
        pvar->v370 = moby->vF0;
        pvar->v380 = pvar->v110;
        pvar->i258 = 0;
    } else if (pvar->i258 <= 0) {
        moby->state = 0x17;
        pvar->v2D0 = pvar->v2E0;
        pvar->v370 = moby->vF0;
        pvar->v380 = pvar->v110;
        pvar->i258++;
    } else {
        pvar->v2D0 = moby->pos;
        pvar->v370 = moby->vF0;
        out = pvar->v2D0;
        qzero(&pvar->v110);
        qzero(&pvar->v380);
        tmp = moby->pos;
        vec4_copy_discard(&tmp);
        pvar->i258 = 0;
    }
    squad_restore_members(moby);
    if (send == 1 && moby->state == 0x18) {
        msg = net_msg_alloc();
        if (msg != 0) {
            wp = msg + ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header)(1, uid, mp_network_state.time + 100, 2, msg);
            *(HopMessageQuadword *)wp = *(HopMessageQuadword *)&out;
            wp += 16;
            *(HopMessageQuadword *)wp = *(HopMessageQuadword *)&moby->vF0;
            wp += 16;
            *(HopMessageQuadword *)wp = *(HopMessageQuadword *)&pvar->v110;
            wp += 16;
            *(s32 *)wp = mp_network_state.time;
            wp += 4;
            *(s32 *)msg = wp - msg;
        }
    }
}
/* localdecomp:end func_L40_003EDC68 */

/* localdecomp:start func_L40_003EE008 */
#include "vu0.h"

extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern f32 vec_distance(void *, void *);
extern f32 line_clear_fraction(vu0_v4 *, vu0_v4 *, s32, void *, f32);

/* squad_bot_pick_aim_point: Picks a random aim point around the bot's target (pVar +0x360) and checks it.
 * @param a0 the bot moby.
 * @return 1 when the point is close (7 or less) and the line to it is clear, else 0.
 */
s32 squad_bot_pick_aim_point(u8 *moby) {
    vu0_v4 jitter;
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 *pos = (vu0_v4 *)(moby + 0x10);
    vu0_v4 *aim_point = (vu0_v4 *)(pvar + 0x390);

    vec_random_direction_length(&jitter.x, 1.5f, 2.5f);
    jitter.z = 0.0f;
    vec_add_ab(aim_point, &jitter, pvar + 0x360);
    *(f32 *)(pvar + 0x398) += 1.0f;
    *(f32 *)(pvar + 0x398) = raycast_down_height_front(aim_point, 0, 0.5f, 0) + 0.5f;
    if (vec_distance(aim_point, pos) > 7.0f) {
        *(s32 *)(pvar + 0x2B0) = 0;
        return 0;
    }
    if (line_clear_fraction(pos, aim_point, 0, moby, *(f32 *)(pvar + 0x70)) > 0.9f) {
        *(s32 *)(pvar + 0x2B0) = 1;
        return 1;
    }
    *(s32 *)(pvar + 0x2B0) = 0;
    return 0;
}
/* localdecomp:end func_L40_003EE008 */
