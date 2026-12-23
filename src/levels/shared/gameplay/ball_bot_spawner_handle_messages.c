#include "common.h"

/* declared by functions of L40_003D88A8.c, which this file was cut from */
extern s32 D_L40_00242930;
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L39_005F2FF8(void *, s32);
extern void func_L39_005F33E0(s32, s32, void *);
extern s32 func_L39_0066C280(s32, void *, s32, void *, void *);
extern s32 *func_L39_0066C2B8(void);
extern void func_L40_003D9530(u8 *);
extern void func_L40_003D9160(u8 *);

/* localdecomp:start func_L40_003D8FB0 */
typedef struct N_003D8FB0 N_003D8FB0;
extern u8 D_1A5CD0[];
extern s32 D_L40_00242930;
__asm__(".extern D_L40_00242930, 16");
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L39_005F33E0(s32, s32, void *);
extern void func_L40_0053F6E0(void *);
extern s32 func_L40_0053DC18(s32 id);
extern void func_L39_005F2FF8(void *, s32);
extern s32 *func_L39_0066C3C8(s32 *n, s32 **head);

/* ball_bot_spawner_handle_messages: Handles the network messages that have arrived for a Ball Bot spawner.
 * It walks the guber's message list (+0x38) and skips messages that are not due yet (the frame in word 2 is later than the frame counter).
 * Message type 1 sets the moby to state 2 (unless word 3 is set). Type 2 destroys the spawner: debris, a sound, moby_guber_destroy,
 * removal from the target registry and state 0x25. Each handled message is freed.
 * @param uid the spawner guber's UID, as given to the target registry.
 * @param moby the spawner moby.
 */
void func_L40_003D8FB0(s32 uid, u8 *moby) {
    u8 *guber;
    s32 *msg;
    s32 *body;

    guber = *(u8 **)(moby + 0x90);
    msg = *(s32 **)(guber + 0x38);
    while (msg != 0) {
        u8 *g = D_1A5CD0;
        body = msg + 2;
        if (*(s32 *)(g + 0x128) < body[2]) {
            msg = (s32 *)msg[0x21];
            continue;
        }
        switch (body[0]) {
        case 1:
            if (body[3] != 0) {
                continue;
            }
            func_L01_004450F0(moby, 2, -1);
            break;
        case 2:
            func_L01_00451FE0(moby, 0xF, (u8 *)&D_L40_00242930, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            func_L39_005F33E0(2, 0, moby);
            func_L40_0053F6E0(moby);
            func_L40_0053DC18(uid);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L39_005F2FF8(moby, 1);
            func_L01_004450F0(moby, 0x25, -1);
            return;
        }
        msg = func_L39_0066C3C8(msg, (s32 **)(guber + 0x38));
    }
}
/* localdecomp:end func_L40_003D8FB0 */

/* localdecomp:start func_L40_003D9160 */
typedef struct { u8 pad[0x88]; s32 a[1]; } S_003D9160;
extern void *D_L40_0035746C[];
extern u8 D_1A5CD0[];
extern s32 func_L40_0053E1A8(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *func_L39_0061D1D8(s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L40_003EBBE0(void *, s32, s32, s32);
extern s32 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, void *, s32, void *, void *);
extern s32 func_L39_0066C1F0(s32);

/* Think callback of the Ball Bot spawner (class 0x19F6). State 1 looks for a target
   (target_find, skipping players in the vehicle class 0x107E) and, when it has one, asks for a
   Ball Bot (func_L40_003EBBE0) and sends a type-1 message; state 2 counts the frames until the
   next try (5/6 of the delay in pvar +0x1CC). */
void func_L40_003D9160(u8 *moby) {
    u8 *pvar;
    s32 guber_uid;
    s32 target_id;
    u8 *bot;
    u8 *target_hero;
    u8 *vehicle;
    s32 *msg;
    s32 bot_uid;
    f32 buf[4] __attribute__((aligned(16)));

    pvar = *(u8 **)(moby + 0x68);
    guber_uid = **(s32 **)(moby + 0x90);
    switch (*(s32 *)(pvar + 0x1B4)) {
    case 0:
        *(s32 *)(pvar + 0x1B4) = 1;
        break;
    case 1:
        bot = *(u8 **)(pvar + 0x1A8);
        target_id = -1;
        if (bot == 0 || bot[0x31] == 0 || *(s16 *)(*(u8 **)(bot + 0x1C) + 0xAA) != 0x109A) {
            target_id = -1;
            if (++*(s32 *)(pvar + 0x1D4) >= 9) {
                target_id = func_L40_0053E1A8(moby, ((S_003D9160 *)D_L40_0035746C[0])->a[*(s32 *)(pvar + 0x1A0)], 0,
                                       *(f32 *)(pvar + 0x1C8), -1.0f, 10.0f, 0);
                if (target_id == -1) {
                    return;
                }
                target_hero = func_L39_0061D1D8(target_id);
                if (target_hero != 0 && (target_hero[3] & 0xF) == 0 && (vehicle = *(u8 **)(target_hero + 0x2528)) != 0 &&
                    *(s16 *)(*(u8 **)(vehicle + 0x2D0) + 0xAA) == 0x107E) {
                    target_id = -1;
                }
                if (target_id == -1) {
                    return;
                }
                *(s32 *)(pvar + 0x1D4) = 0;
            }
        }
        if (target_id != -1) {
            func_003C2F58(moby, 0, buf);
            bot_uid = func_L40_003EBBE0(buf, *(s32 *)(pvar + 0x1A0), *(s32 *)(pvar + 0x1D0), -1);
            *(s32 *)(pvar + 0x1B8) = 0;
            *(s32 *)(pvar + 0x1B4) = 2;
            *(s32 *)(pvar + 0x1AC) = bot_uid;
            msg = func_L39_0066C2B8();
            if (msg != 0) {
                *msg = func_L39_0066C280(1, (void *)guber_uid, *(s32 *)(D_1A5CD0 + 0x128) + 500, 0, msg);
            }
        }
        break;
    case 2:
        if ((*(s32 *)(pvar + 0x1CC) * 5 + 2) / 6 < ++*(s32 *)(pvar + 0x1B8)) {
            *(s32 *)(pvar + 0x1B4) = 1;
            *(s32 *)(pvar + 0x1A8) = func_L39_0066C1F0(*(s32 *)(pvar + 0x1AC));
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9160 */

/* localdecomp:start func_L40_003D9370 */
typedef int u128_003D9370 __attribute__((mode(TI)));
typedef struct { u8 pad[0x88]; s32 a[1]; } S_003D9370;
typedef union {
    u128_003D9370 q;
    f32 f[4];
} V_003D9370;
extern void *D_L40_0035746C[];
extern u8 D_L40_00249FC0[];
extern s32 func_L40_0053DAE8(s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L40_0053F850(void *, void *, s32);
extern s32 func_L40_0053F018(void *);
extern void func_L39_0066C470(s32);
extern void func_L40_003D8FB0(s32 a0, u8 *a1);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);

/* One frame of a Ball Bot spawner, called by ball_bot_spawner_net_update. In state 0 it adds the
   spawner to the target registry (with the team of its slot), fills its target variables (health
   from pvar +0x1C4) and starts state 1. Then it takes hits (func_L40_0053F850); when it died
   (result 4 or health at 0) and still has its guber, it sends the destroy message. It then
   handles queued messages. */
void func_L40_003D9370(u8 *moby, u8 *pvar, s32 uid) {
    V_003D9370 pos;
    s32 hit_result;

    if (moby[0x20] == 0) {
        func_L40_0053DAE8(uid, ((S_003D9370 *)D_L40_0035746C[0])->a[*(s32 *)(pvar + 0x1A0)]);
        *(u16 *)(pvar + 0x118) &= 0xFFFC;
        pvar[0xF0] = 3;
        pvar[0xF1] = 3;
        pvar[0x128] = 0xFF;
        pvar[0xF2] = 3;
        *(f32 *)(pvar + 0x13C) = 0.0005f;
        *(f32 *)(pvar + 0x138) = 0.0001f;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x1C4);
        pvar[0x3E] = 1;
        *(s32 *)(pvar + 0x1A8) = 0;
        pos.q = *(u128_003D9370 *)(moby + 0x10);
        pos.f[2] += 1.0f;
        *(f32 *)(moby + 0x18) = func_003C3D30(&pos, 0, 0, 0.5f);
        func_L01_004450F0(moby, 1, -1);
    }
    hit_result = func_L40_0053F850(moby, pvar + 0xE0, 0);
    if (((hit_result == 4 || *(f32 *)(pvar + 0x30) <= 0.0f) && func_L40_0053F018(moby) != 0) || *(f32 *)(pvar + 0x30) < 0.0f) {
        func_L39_0066C470(uid);
    }
    func_L40_003D8FB0(uid, moby);
    if (moby[0x31] != 0 && func_L01_0040E548(D_L40_00249FC0, moby + 0x10) < 256.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 0xF;
    }
}
/* localdecomp:end func_L40_003D9370 */

/* localdecomp:start func_L40_003D9530 */
typedef struct { u8 pad[0x88]; s32 a[1]; } S_003D9530;
extern void *D_L40_0035746C[];
extern void func_L40_003D9370(u8 *, u8 *, s32);
extern void func_L40_0053F6E0(void *);
extern void func_L39_0066C470(s32);
extern void func_L39_005F2FF8(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00454370(void *, void *);

/* Guber update of the Ball Bot spawner: copies the team, runs ball_bot_spawner_tick, shuts the
   spawner down when its target state is 2 (dead), and plays the animation of its moby state (1
   idle, 2 spawn, 3 hit). */
void func_L40_003D9530(u8 *moby) {
    u8 *pvar;
    u8 *guber;
    s32 guber_uid;

    pvar = *(u8 **)(moby + 0x68);
    guber = *(u8 **)(moby + 0x90);
    guber_uid = *(s32 *)guber;
    *(s32 *)(guber + 0x18) = ((S_003D9530 *)D_L40_0035746C[0])->a[*(s32 *)(pvar + 0x1A0)];
    func_L40_003D9370(moby, pvar, guber_uid);
    if (pvar[0x3E] == 2) {
        func_L40_0053F6E0(moby);
        func_L39_0066C470(guber_uid);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        func_L01_004450F0(moby, 0x25, -1);
    }
    switch (moby[0x20]) {
    case 2:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 8);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 8);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0 && moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, 8);
        }
        if (func_L01_00454370(moby, pvar + 0xE0) & 2) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9530 */
