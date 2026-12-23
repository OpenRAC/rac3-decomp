#include "common.h"

/* declared by functions of L40_003ED980.c, which this file was cut from */
extern void *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EDBC0 */
#include "vu0.h"

extern f32 func_0038CEA8(void *);
extern f32 func_L40_003F2158(s32, f32, f32);
extern void func_0038CF68(void *, void *, f32);

/* squad_bot_hop_target: Computes the point a squad bot would hop to next: its velocity direction (pVar +0x110), turned by angle, with the length chosen by func_L40_003F2158, on the ground plane, offset by the body height.
 * @param a0 the bot moby.
 * @param out receives the point.
 * @param angle the turn in radians (0 for straight on).
 */
void func_L40_003EDBC0(u8 *moby, vu0_v4 *out, f32 angle) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 *velocity = (vu0_v4 *)(pvar + 0x110);

    *(f32 *)(pvar + 0x118) = 0.0f;
    func_0038CF68(out, velocity, func_L40_003F2158(*(s32 *)(pvar + 0x250), func_0038CEA8(velocity), angle));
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
} B16_003EDC68;
typedef struct {
    u8 pad0[0x128];
    s32 time;
} G_003EDC68;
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
} St_003EDC68;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    St_003EDC68 *vars;
    u8 pad6C[0xF0 - 0x6C];
    vu0_v4 vF0;
} Mo_003EDC68;

__asm__(".extern D_L40_00246D94, 4");
extern f32 D_L40_00246D94;
extern G_003EDC68 D_001A5CD0;
extern f32 func_0038CEA8(void *);
extern void func_L40_003F16A8(void *);
extern void func_L40_003EDBC0(u8 *, vu0_v4 *, f32);
extern f32 func_L40_003F21B8(vu0_v4 *, vu0_v4 *, s32, void *, f32);
extern s32 func_L39_005BEAF8(vu0_v4 *, vu0_v4 *, s32);
extern f32 func_L40_003F2198(f32, s32);
extern void func_L40_003F19E0(vu0_v4 *);
extern void func_L40_003F1758(void *);
extern void *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, void *, s32, void *, void *);

/* squad_bot_plan_hop: Plans a squad bot's next hop. It tries the straight-on point, then a straight retry, then a turned point (func_L40_003F2198) and keeps the first that
 * passes the line test (func_L40_003F21B8) and the ground test (func_L39_005BEAF8). When none fits, the bot goes to state 0x17 once and is stood still on the second failure.
 * The result goes to pVar +0x2D0 (destination), +0x370 and +0x380. When send is 1 and the bot is in state 0x18, it queues a type-1 message (channel 2) holding
 * the destination, the direction, the velocity and the frame, so the other consoles follow the same hop.
 * @param a0 the bot moby.
 * @param uid the bot's guber UID.
 * @param send 1 on the owning console (moby_guber_kind), else 0.
 */
void func_L40_003EDC68(Mo_003EDC68 *moby, s32 uid, s32 send) {
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 tmp;
    St_003EDC68 *pvar = moby->vars;
    s32 frames_left;
    f32 dist;
    f32 t;
    s32 hit;
    u8 *msg;
    u8 *wp;

    frames_left = (f32)(pvar->i2B4 + (s32)D_L40_00246D94 - D_001A5CD0.time) * 0.06f;
    pvar->i250 = frames_left;
    dist = func_0038CEA8(&pvar->v110);
    if (frames_left <= 0) {
        return;
    }
    func_L40_003F16A8(moby);
    pos = moby->pos;
    pos.z += pvar->f70 + pvar->f74;
    func_L40_003EDBC0((u8 *)moby, &out, 0.0f);
    t = func_L40_003F21B8(&pos, &out, 0, moby, pvar->f70);
    hit = func_L39_005BEAF8(&pos, &out, 0);
    if (t != 1.0f || hit == 0) {
        func_L40_003EDBC0((u8 *)moby, &out, 0.0f);
        t = func_L40_003F21B8(&pos, &out, 0, moby, pvar->f70);
        hit = func_L39_005BEAF8(&pos, &out, 0);
        if ((t != 1.0f || hit == 0) && pvar->i258 == 1) {
            func_L40_003EDBC0((u8 *)moby, &out, func_L40_003F2198(dist, frames_left));
            t = func_L40_003F21B8(&pos, &out, 0, moby, pvar->f70);
            hit = func_L39_005BEAF8(&pos, &out, 0);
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
        func_L40_003F19E0(&tmp);
        pvar->i258 = 0;
    }
    func_L40_003F1758(moby);
    if (send == 1 && moby->state == 0x18) {
        msg = func_L39_0066C2B8();
        if (msg != 0) {
            wp = msg + ((s32 (*)(s32, s32, s32, s32, void *))func_L39_0066C280)(1, uid, D_001A5CD0.time + 100, 2, msg);
            *(B16_003EDC68 *)wp = *(B16_003EDC68 *)&out;
            wp += 16;
            *(B16_003EDC68 *)wp = *(B16_003EDC68 *)&moby->vF0;
            wp += 16;
            *(B16_003EDC68 *)wp = *(B16_003EDC68 *)&pvar->v110;
            wp += 16;
            *(s32 *)wp = D_001A5CD0.time;
            wp += 4;
            *(s32 *)msg = wp - msg;
        }
    }
}
/* localdecomp:end func_L40_003EDC68 */

/* localdecomp:start func_L40_003EE008 */
#include "vu0.h"

extern void func_L01_00443B88(f32 *, f32, f32);
extern f32 func_003C3D30(void *, s32, f32, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_L40_003F21B8(vu0_v4 *, vu0_v4 *, s32, void *, f32);

/* squad_bot_pick_aim_point: Picks a random aim point around the bot's target (pVar +0x360) and checks it.
 * @param a0 the bot moby.
 * @return 1 when the point is close (7 or less) and the line to it is clear, else 0.
 */
s32 func_L40_003EE008(u8 *moby) {
    vu0_v4 jitter;
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 *pos = (vu0_v4 *)(moby + 0x10);
    vu0_v4 *aim_point = (vu0_v4 *)(pvar + 0x390);

    func_L01_00443B88(&jitter.x, 1.5f, 2.5f);
    jitter.z = 0.0f;
    vec_add_ab(aim_point, &jitter, pvar + 0x360);
    *(f32 *)(pvar + 0x398) += 1.0f;
    *(f32 *)(pvar + 0x398) = func_003C3D30(aim_point, 0, 0.5f, 0) + 0.5f;
    if (func_0038CF00(aim_point, pos) > 7.0f) {
        *(s32 *)(pvar + 0x2B0) = 0;
        return 0;
    }
    if (func_L40_003F21B8(pos, aim_point, 0, moby, *(f32 *)(pvar + 0x70)) > 0.9f) {
        *(s32 *)(pvar + 0x2B0) = 1;
        return 1;
    }
    *(s32 *)(pvar + 0x2B0) = 0;
    return 0;
}
/* localdecomp:end func_L40_003EE008 */
