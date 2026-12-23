#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003EDC68 (src/levels/shared/L40_003EDBC0.c) */
extern void *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
#include "vu0.h"
extern f32 func_00388770(void *);

/* localdecomp:start func_L40_003ED7C8 */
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

__asm__(".extern D_L40_00246F14_003ED7C8, 4");
extern f32 D_L40_00246F14_003ED7C8;
extern HopNetworkState mp_network_state_us;
extern f32 func_00388770(void *);
extern void squad_hide_overlapping_members(void *);
extern void squad_bot_hop_target(u8 *, vu0_v4 *, f32);
extern f32 line_clear_fraction(vu0_v4 *, vu0_v4 *, s32, void *, f32);
extern s32 segment_clear_of_walls_mp(vu0_v4 *, vu0_v4 *, s32);
extern f32 arithmetic_series_step(f32, s32);
extern void vec4_copy_discard(vu0_v4 *);
extern void squad_restore_members(void *);
extern void *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);

/* Probably repositions an actor: computes ticks left from a timestamp, then tries up to three
 * candidate positions with trace and ground checks. On success stores the chosen point and heading,
 * else sets state 0x17. */
void squad_bot_plan_hop(HopBotMoby *a0, s32 uid, s32 send) {
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 tmp;
    HopBotVars *state = a0->vars;
    s32 n;
    f32 dist;
    f32 t;
    s32 hit;
    u8 *msg;
    u8 *p;

    n = (f32)(state->i2B4 + (s32)D_L40_00246F14_003ED7C8 - mp_network_state_us.time) * 0.06f;
    state->i250 = n;
    dist = func_00388770(&state->v110);
    if (n <= 0) {
        return;
    }
    squad_hide_overlapping_members(a0);
    pos = a0->pos;
    pos.z += state->f70 + state->f74;
    squad_bot_hop_target((u8 *)a0, &out, 0.0f);
    t = line_clear_fraction(&pos, &out, 0, a0, state->f70);
    hit = segment_clear_of_walls_mp(&pos, &out, 0);
    if (t != 1.0f || hit == 0) {
        squad_bot_hop_target((u8 *)a0, &out, 0.0f);
        t = line_clear_fraction(&pos, &out, 0, a0, state->f70);
        hit = segment_clear_of_walls_mp(&pos, &out, 0);
        if ((t != 1.0f || hit == 0) && state->i258 == 1) {
            squad_bot_hop_target((u8 *)a0, &out, arithmetic_series_step(dist, n));
            t = line_clear_fraction(&pos, &out, 0, a0, state->f70);
            hit = segment_clear_of_walls_mp(&pos, &out, 0);
        }
    }
    if (t == 1.0f && hit == 1) {
        out.z = a0->pos.z;
        state->v2D0 = out;
        state->v370 = a0->vF0;
        state->v380 = state->v110;
        state->i258 = 0;
    } else if (state->i258 <= 0) {
        a0->state = 0x17;
        state->v2D0 = state->v2E0;
        state->v370 = a0->vF0;
        state->v380 = state->v110;
        state->i258++;
    } else {
        state->v2D0 = a0->pos;
        state->v370 = a0->vF0;
        out = state->v2D0;
        qzero(&state->v110);
        qzero(&state->v380);
        tmp = a0->pos;
        vec4_copy_discard(&tmp);
        state->i258 = 0;
    }
    squad_restore_members(a0);
    if (send == 1 && a0->state == 0x18) {
        msg = net_msg_alloc();
        if (msg != 0) {
            p = msg + ((s32 (*)(s32, s32, s32, s32, void *))net_msg_header_us)(1, uid, mp_network_state_us.time + 100, 2, msg);
            *(HopMessageQuadword *)p = *(HopMessageQuadword *)&out;
            p += 16;
            *(HopMessageQuadword *)p = *(HopMessageQuadword *)&a0->vF0;
            p += 16;
            *(HopMessageQuadword *)p = *(HopMessageQuadword *)&state->v110;
            p += 16;
            *(s32 *)p = mp_network_state_us.time;
            p += 4;
            *(s32 *)msg = p - msg;
        }
    }
}
/* localdecomp:end func_L40_003ED7C8 */
