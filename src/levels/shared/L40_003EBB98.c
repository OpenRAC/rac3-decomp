#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct { f32 x, y, z, w; } V4_003EBCD8;
typedef struct { u8 pad[0x88]; s32 arr[1]; } T_003EBCD8;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003EBEA0;

typedef struct {
    u8 pad00[0x30];
    f32 health;
    u8 pad34[0x114];
    s32 w148;
    u8 pad14C[0x14];
    u8 hit_block[0xC0];
    V_003EBEA0 target_position;
    u8 *target_moby;
    s16 has_target;
    u8 pad236[0x1A];
    s32 w250;
    u8 pad254[2];
    u8 b256[2];
    s32 w258;
    u8 pad25C[4];
    V_003EBEA0 waypoint;
    V_003EBEA0 goal;
    V_003EBEA0 v280;
    u8 pad290[0x14];
    s32 w2A4;
    u8 pad2A8[4];
    s32 team_code;
    u8 pad2B0[8];
    s32 team_index;
    f32 bob_phase;
    V_003EBEA0 home_pos;
    f32 bob_height;
    f32 grow_step;
    f32 full_scale;
    s32 chase_frames;
} Vars_003EC320;

/* localdecomp:start func_L40_003EBB98 */
typedef struct {
    s32 f0;
    u8 pad4[24];
    s32 f28;
    u8 pad32[17];
    u8 f49;
    u8 pad50[18];
} S_003EB740;
extern S_003EB740 D_L40_0033F2E0[];
/* guber_unit_uid_of_moby: searches the 50-entry unit table (D_L40_0033F2E0, struct GuberUnit) for an active entry (+0x31 is 1) attached to the moby (+0x1C).
 * @param moby a moby address
 * @return the unit's UID, or -1 */
s32 func_L40_003EBB98(s32 moby) {
    s32 i;
    for (i = 0; i < 50; i++) {
        if (D_L40_0033F2E0[i].f49 == 1 && D_L40_0033F2E0[i].f28 == moby) {
            return D_L40_0033F2E0[i].f0;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_003EBB98 */

/* localdecomp:start func_L40_003EBBE0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003EBBE0;
typedef struct {
    f32 x, y, z, w;
    s32 team;
    s32 team_code;
    s32 index;
} Msg_003EBBE0;
extern u8 *D_L40_0024845C[] __attribute__((section(".sdata")));
extern s32 D_001A5DF8[];
extern s32 func_L40_003EBB98(s32 id);
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_00197498(s32 n);

/* ball_bot_net_send_create: asks every console to create a Ball Bot (class 0x109A): returns the existing UID when the moby slot index already has a unit, else builds a create message
 * (UID from net_next_object_id(2), 500 ticks ahead) with the position, two team words and the slot index. The class's create callback reads them back.
 * @param position where it appears
 * @param team the team word (pVar +0x2B8)
 * @param index moby slot
 * @param team_code the second team word (pVar +0x2AC)
 * @return the UID, -2 when no message buffer is free */
s32 func_L40_003EBBE0(V_003EBBE0 *position, s32 team, s32 index, s32 team_code) {
    V_003EBBE0 position_copy = *position;
    s32 existing_uid;
    u8 *msg;
    s32 uid;
    s32 header_size;
    Msg_003EBBE0 *body;

    existing_uid = func_L40_003EBB98((s32)(D_L40_0024845C[0] + (index << 8)));
    if (existing_uid != -1) {
        return existing_uid;
    }
    msg = func_L39_0066C2B8();
    if (msg == 0) {
        return -2;
    }
    uid = func_00197498(2);
    header_size = func_L39_0066C280(0, uid, D_001A5DF8[0] + 500, 0x109A, msg);
    body = (Msg_003EBBE0 *)(msg + header_size);
    body->x = position_copy.x;
    body->y = position_copy.y;
    body->z = position_copy.z;
    body->w = position_copy.w;
    body->team = team;
    body->team_code = team_code;
    body->index = index;
    *(s32 *)msg = header_size + 0x1C;
    return uid;
}
/* localdecomp:end func_L40_003EBBE0 */

/* localdecomp:start func_L40_003EBCD8 */
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;

extern T_003EBCD8 *D_L40_0035746C[];
extern s32 func_L40_0053F2D8(u8 *msg);
extern u8 *func_L40_0053F570(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void func_0038CB78(void *, s32, s32);
extern void func_003C7C38(u8 *m);
extern void func_L40_003D3D80(u8 *m, s32 cls);
extern void func_L40_00413158(u8 *m, s32 cls);

/* ball_bot_net_create: the Ball Bot class's (0x109A) network create callback: attaches the moby (moby_guber_attach, slot index from the message), clears its pVar (0x2E0 bytes), takes the position (+0x18), team (+0x28) and the second team word (+0x2C) from the message,
 * points the pVar's table entries at their blocks, sets health 1 and range 35, colours it by team (the +0xBE bits) and calls the shared set-up (func_L40_003D3D80, unit_hit_linked_moby).
 * @return the moby, or 0 */
u8 *func_L40_003EBCD8(s32 unused0, s32 unused1, u8 *create_msg) {
    s32 *header = (s32 *)(create_msg + 8);
    f32 *msg_pos = (f32 *)(create_msg + 0x18);
    u8 *moby;
    u8 *pvars;
    s32 team;
    s32 *local_player_count;

    moby = func_L40_0053F570(0x109A, header[1], *(s32 *)(create_msg + 4), func_L40_0053F2D8(create_msg), *(s32 *)(create_msg + 0x30));
    if (moby != 0) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        func_0038CB78(*(u8 **)(moby + 0x68), 0, 0x2E0);
        *(u8 *)(moby + 0x30) = 0x7F;
        *(u16 *)(moby + 0x32) = 0x7F;
        pvars = *(u8 **)(moby + 0x68);
        *(f32 *)(moby + 0x10) = *(f32 *)(create_msg + 0x18);
        *(f32 *)(moby + 0x14) = msg_pos[1];
        *(f32 *)(moby + 0x18) = msg_pos[2];
        *(f32 *)(moby + 0x1C) = msg_pos[3];
        team = *(s32 *)(create_msg + 0x28);
        *(s32 *)(pvars + 0x2B8) = team;
        *(s32 *)(pvars + 0x2AC) = *(s32 *)(create_msg + 0x2C);
        *(u8 **)(pvars + 0x1C) = pvars + 0x70;
        *(u8 **)(pvars + 0xC) = pvars + 0x220;
        *(u8 **)(pvars + 0x0) = pvars + 0x30;
        *(u8 **)(pvars + 0x10) = pvars + 0x160;
        *(f32 *)(pvars + 0x244) = 35.0f;
        *(f32 *)(pvars + 0x24C) = 32.0f;
        *(s32 *)(pvars + 0xA8) |= 0x100;
        *(u8 *)(pvars + 0x3E) = 1;
        *(s32 *)(pvars + 0x240) = -1;
        *(s32 *)(pvars + 0x248) = -1;
        if (team != -1) {
            *(s32 *)(pvars + 0x2AC) = D_L40_0035746C[0]->arr[team];
        }
        local_player_count = D_L40_00241120;
        if (*local_player_count >= 2) {
            *(u8 *)(moby + 0x62) = 1;
        }
        if (*(s32 *)(pvars + 0x2AC) == 0) {
            *(u8 *)(moby + 0xBE) = (*(u8 *)(moby + 0xBE) | 0x10) & 0xF7;
        } else if (*(s32 *)(pvars + 0x2AC) == 1) {
            *(u8 *)(moby + 0xBE) = (*(u8 *)(moby + 0xBE) | 0x8) & 0xEF;
        } else {
            *(u8 *)(moby + 0xBE) &= 0xE7;
        }
        func_L40_003D3D80(moby, 0x109A);
        func_L40_00413158(moby, 0x109A);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L40_003EBCD8 */

/* localdecomp:start func_L40_003EBEA0 */
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 D_001A5DF8[];
extern s32 func_L40_0053E760(s32 uid, void *pos, s32 a2, s32 a3);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L40_0053E1A8(u8 *obj, s32 a1, s32 a2, s32 a3, f32 a4, f32 a5, f32 a6);
extern u8 *func_L39_0061D1D8(s32 id);


/* ball_bot_net_think: the Ball Bot's network think (one console in eight each frame, by the moby's slot): keeps its current target (pVar +0x2B0) while it is within 3.5 x its range (+0x244) and, in state 1 after 250 frames, drops it;
 * otherwise finds a new one (target_find), ignores a player riding a class 0x107E vehicle, and when the target changed queues a type-1 message with the UID.
 * @param moby the Ball Bot */
void func_L40_003EBEA0(u8 *moby) {
    u8 *guber_unused;
    u8 *pvars;
    s32 uid;
    s32 target_uid;
    s32 keep_target;
    f32 r;
    s32 a1;
    u8 *target_player;
    u8 *msg;
    V_003EBEA0 target_pos;

    if (moby == 0) {
        return;
    }
    uid = **(s32 **)(moby + 0x90);
    pvars = *(u8 **)(moby + 0x68);
    if ((*(s32 *)0x24112C & 8) != (((s32)moby >> 8) & 8)) {
        return;
    }
    target_uid = -1;
    keep_target = 0;
    if (*(s32 *)(pvars + 0x2B0) != -1) {
        if (func_L40_0053E760(*(s32 *)(pvars + 0x2B0), &target_pos, -1, 0) != 0) {
            if (func_0038CF38(moby + 0x10, &target_pos) < *(f32 *)(pvars + 0x244) * 3.5f) {
                target_uid = *(s32 *)(pvars + 0x2B0);
                keep_target = 1;
            }
            if (moby[0x20] == 1 && *(u16 *)(moby + 0x96) >= 0xFB) {
                keep_target = 0;
            }
        }
        if (keep_target != 0) {
            goto have;
        }
    }
    target_uid = func_L40_0053E1A8(moby, *(s32 *)(pvars + 0x2AC), 0, 0, *(f32 *)(pvars + 0x244) * 3.0f, -1.0f, 3.0f);
have:
    if (target_uid == -1) {
        return;
    }
    target_player = func_L39_0061D1D8(target_uid);
    if (target_player != 0 && (target_player[3] & 0xF) == 0 && *(u8 **)(target_player + 0x2528) != 0) {
        if (*(s16 *)(*(u8 **)(*(u8 **)(target_player + 0x2528) + 0x2D0) + 0xAA) == 0x107E) {
            target_uid = -1;
        }
    }
    if (target_uid == -1) {
        return;
    }
    if (*(s32 *)(pvars + 0x2B0) == target_uid) {
        return;
    }
    msg = func_L39_0066C2B8();
    if (msg != 0) {
        s32 n = func_L39_0066C280(1, uid, D_001A5DF8[0] + 500, target_uid, msg);
        *(s32 *)(pvars + 0x2B0) = target_uid;
        *(s32 *)msg = n;
    }
}
/* localdecomp:end func_L40_003EBEA0 */

/* localdecomp:start func_L40_003EC050 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003EC050;
typedef struct { u8 pad[0x128]; s32 time; } G_003EC050;
extern G_003EC050 D_001A5CD0;
extern void func_L39_0066C470(void *);
extern s32 func_L40_0053E760(s32 uid, void *pos, s32 a2, s32 a3);
extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern s32 func_L40_0053F018(void *);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L40_003ED268(void *);
extern void func_L40_0053F6E0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L39_005F2FF8(void *, s32);
extern u8 *func_L39_0066C3C8(u8 *, void *);
extern f32 func_0038CF38(void *, void *);

/* ball_bot_net_messages: processes the Ball Bot's queued network messages (due when the shared time reaches their time): type 1 sets a new target (target_resolve, pVar +0x2B4 and +0x230),
 * type 2 blows it up (effects, destroy, hidden). Also destroys it at once when its target state (pVar +0x3E) is 2.
 * @param unit the unit's guber
 * @param moby the Ball Bot */
void func_L40_003EC050(void *unit, void *moby) {
    u8 *bot = moby;
    u8 *pvars = *(u8 **)(bot + 0x68);
    u8 *guber = *(u8 **)(bot + 0x90);
    u8 *msg;
    s32 *header;
    s32 target_moby;
    s32 resolved;
    V_003EC050 target_pos;

    if (pvars[0x3E] == 2) {
        func_L39_0066C470(unit);
        func_L40_0053F6E0(bot);
        func_L01_004450F0(bot, 0x25, -1);
        *(s32 *)(bot + 0x98) = 0;
        *(u16 *)(bot + 0x34) = (*(u16 *)(bot + 0x34) | 0x41) & ~0x1000;
        func_L39_005F2FF8(bot, 1);
        return;
    }
    for (msg = *(u8 **)(guber + 0x38); msg != 0; ) {
        header = (s32 *)(msg + 8);
        if (D_001A5CD0.time < header[2]) {
            msg = *(u8 **)(msg + 0x84);
            continue;
        }
        switch (header[0]) {
        case 1:
            target_moby = func_L40_0053E760(header[3], &target_pos, -1, 0);
            if (target_moby != 0) {
                func_L39_005F3488(3, 0, bot, 0x109A);
                *(s32 *)(pvars + 0x230) = target_moby;
                *(s32 *)(pvars + 0x2B4) = header[3];
            }
            break;
        case 2:
            if (func_L40_0053F018(bot) == 0) {
                func_L01_003303B8(bot + 0x10, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                  0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            func_L40_003ED268(bot);
        func_L40_0053F6E0(bot);
        func_L01_004450F0(bot, 0x25, -1);
        *(s32 *)(bot + 0x98) = 0;
        *(u16 *)(bot + 0x34) = (*(u16 *)(bot + 0x34) | 0x41) & ~0x1000;
        func_L39_005F2FF8(bot, 1);
            return;
        }
        msg = func_L39_0066C3C8(msg, guber + 0x38);
    }
    if (*(s32 *)(pvars + 0x2B4) != 0) {
        *(s16 *)(pvars + 0x234) = 0;
        resolved = func_L40_0053E760(*(s32 *)(pvars + 0x2B4), pvars + 0x220, *(s32 *)(pvars + 0x2AC), 0);
        *(s32 *)(pvars + 0x230) = resolved;
        if (resolved != 0 && func_0038CF38(bot + 0x10, pvars + 0x220) <= *(f32 *)(pvars + 0x244) + 5.0f &&
            func_0038CF38(bot + 0x10, pvars + 0x2C0) < *(f32 *)(pvars + 0x244) * 3.0f) {
            *(s16 *)(pvars + 0x234) = 1;
        }
    }
}
/* localdecomp:end func_L40_003EC050 */

/* localdecomp:start func_L40_003EC320 */
/* PAL port of the NTSC-U match src/us/levels/func_L40_003EBEC8.c; PAL scales its frame counts by (n * 5 + 2) / 6 */


extern u8 D_L40_00242930;
__asm__(".extern D_L40_00242930, 16");
extern f32 D_L40_00246D30;
__asm__(".extern D_L40_00246D30, 4");
extern s32 D_L40_00246D34;
__asm__(".extern D_L40_00246D34, 4");

extern s32 func_L40_003ECFA0(void *, u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L40_003ED360(void *);
extern void func_L40_003ED820(void *);
extern s32 func_L01_0045A748(void *, void *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L40_003ED308();
extern void func_L39_0061C258(void *);
extern void func_0038CB00(void *);

#define SPAWN_3303B8(p) ((u8 *(*)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, \
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))func_L01_003303B8)( \
    p, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f, \
    0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0)

/* ball_bot_net_update: the Ball Bot's guber update (the class's update callback): takes its team colour, runs ball_bot_update_prelude, then its AI state (moby +0x95): 4 rises, 0 waits (goes to chase on a target in range),
 * 1 and 2 walk and hit, 3 chases the target with waypoints (ball_bot_pick_waypoint) and explodes when it is close, has run for its time limit or has hit a vehicle (classes 0x107C / 0x107E); a dead one explodes.
 * It also destroys itself outside the 2..1021 map box and calls ball_bot_tick_timers every frame.
 * @param moby the Ball Bot */
void func_L40_003EC320(u8 *moby) {
    Vars_003EC320 *pvars;
    s32 *guber;
    s32 bot_uid;
    s32 knockback;
    u8 *target_point;
    s32 state;
    s32 team;
    u8 *explosion;
    f32 f;
    V_003EBEA0 target_pos;
    V_003EBEA0 bot_pos;

    if (moby == 0) {
        return;
    }
    pvars = *(Vars_003EC320 **)(moby + 0x68);
    guber = *(s32 **)(moby + 0x90);
    bot_uid = *guber;
    if (pvars->team_index != -1) {
        pvars->team_code = D_L40_0035746C[0]->arr[pvars->team_index];
        guber[6] = pvars->team_code;
    }
    team = pvars->team_code;
    if ((u32)team >= 2) {
        team = 0;
    }
    moby[0x7E] = ((moby[0x7E] | 0x80) & 0x8F) | (team << 4);
    if (func_L40_003ECFA0((void *)bot_uid, moby) != 0) {
        goto range;
    }
    if ((u8)(moby[0x20] + 3) < 2) {
        goto range;
    }
    switch (moby[0x95]) {
    case 4:
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) + pvars->grow_step;
        if (pvars->full_scale <= *(f32 *)(moby + 0x2C)) {
            func_L01_004450F0(moby, 1, 0);
            *(V_003EBEA0 *)&pvars->home_pos = *(V_003EBEA0 *)(moby + 0x10);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.030000001f;
        break;
    case 0:
        if (pvars->has_target == 1) {
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            func_L01_004450F0(moby, 3, 2);
            goto sw2;
        }
        if (pvars->w258 != 0 && ((s32 (*)(void *))func_0038CB00)(pvars->b256) != 0) {
            func_L01_004450F0(moby, 2, 1);
            pvars->w258 = 0;
            if (pvars->w250 < 250) {
                pvars->w250 = (func_L39_005B43C8(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->has_target == 1) {
            func_L01_004450F0(moby, 3, 2);
            goto sw2;
        }
        if (pvars->w250 == 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        goto sw2;
    case 2:
        break;
    case 3:
        knockback = func_L01_00454370(moby, pvars->hit_block);
        if (pvars->health <= 0.0f && func_L40_0053F018(moby) != 0) {
            func_L40_003ED268(moby);
            if (func_L40_0053F018(moby) != 0) {
                explosion = SPAWN_3303B8(moby + 0x10);
            } else {
                explosion = SPAWN_3303B8(moby + 0x10);
            }
            if (explosion != 0) {
                *(s32 *)(explosion + 0xB8) = (s32)moby;
            }
            func_L40_0053F6E0(moby);
            func_L01_004450F0(moby, 0x25, -1);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L39_005F2FF8(moby, 1);
            return;
        }
        if ((knockback & 2) != 0) {
            if (pvars->has_target == 1) {
                func_L01_004450F0(moby, 3, 2);
                goto sw2;
            }
            func_L01_004450F0(moby, 2, 1);
            pvars->w250 = (func_L39_005B43C8(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    }
sw2:
    state = moby[0x20];
    switch (state) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            f = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
            pvars->bob_height = *(f32 *)(moby + 0x18) - f - 0.5f;
        }
        pvars->bob_phase = func_0038DAB8(pvars->bob_phase, 0.008726646f);
        *(f32 *)(moby + 0x18) = pvars->home_pos.z + pvars->bob_height * func_0038D0B0(pvars->bob_phase);
        goto post;
    case 2:
        goto post;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.018000001f, 0.38000003f, 0.010053097f, 0.25132743f);
            pvars->goal = pvars->target_position;
            pvars->waypoint = pvars->target_position;
            pvars->v280 = pvars->target_position;
            func_L40_003ED360(moby);
        }
        func_L40_003ED820(moby);
        target_point = (u8 *)&pvars->target_position;
        target_pos = *(V_003EBEA0 *)target_point;
        if (func_0038CF38(&pvars->v280, &target_pos) > 1.0f) {
            pvars->waypoint = pvars->target_position;
            pvars->v280 = pvars->target_position;
            func_L40_003ED360(moby);
            pvars->w2A4 = 0;
        }
        pvars->goal = pvars->target_position;
        if (pvars->w2A4 >= 5) {
            pvars->waypoint = pvars->target_position;
            pvars->v280 = pvars->target_position;
            func_L40_003ED360(moby);
            pvars->w2A4 = 0;
        }
        func_L01_0045A748(moby, &pvars->waypoint);
        pvars->chase_frames = pvars->chase_frames + 1;
        if (func_L40_0053F018(moby) != 0) {
            f = func_0038CF38(moby + 0x10, target_point);
            if (f <= 1.4f || pvars->home_pos.z + 6.0f <= *(f32 *)(moby + 0x18) || (D_L40_00246D34 * 5 + 2) / 6 < pvars->chase_frames || pvars->w148 == 0) {
                explosion = SPAWN_3303B8(moby + 0x10);
                if (explosion != 0) {
                    *(s32 *)(explosion + 0xB8) = (s32)moby;
                }
                func_L39_005F3488(4, 0, moby, 0x109A);
                func_L01_00451FE0(moby, 0x3F, &D_L40_00242930, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                func_L40_0053F6E0(moby);
                func_L01_004450F0(moby, 0x25, -1);
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L39_005F2FF8(moby, 1);
                return;
            } else {
                bot_pos = *(V_003EBEA0 *)(moby + 0x10);
                bot_pos.z = bot_pos.z + 0.5f;
                if (pvars->target_moby == 0) {
                    goto post;
                }
                if (*(s16 *)(pvars->target_moby + 0xAA) != 0x107C && *(s16 *)(pvars->target_moby + 0xAA) != 0x107E) {
                    goto post;
                }
                if (!(func_L01_0040E570(moby + 0x10, pvars->target_moby + 0x10) < D_L40_00246D30)) {
                    goto post;
                }
                explosion = SPAWN_3303B8(moby + 0x10);
                if (explosion != 0) {
                    *(s32 *)(explosion + 0xB8) = (s32)moby;
                }
                func_L39_005F3488(4, 0, moby, 0x109A);
                func_L01_00451FE0(moby, 0x3F, &D_L40_00242930, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                func_L39_0061C258(moby);
                func_L40_0053F6E0(moby);
                func_L01_004450F0(moby, 0x25, -1);
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L39_005F2FF8(moby, 1);
                return;
            }
        } else {
            f = func_0038CF38(moby + 0x10, target_point);
            if (f <= 1.1f || pvars->home_pos.z + 6.0f <= *(f32 *)(moby + 0x18) || ((f32)D_L40_00246D34 * 1.5f * 5.0f + 2.0f) / 6.0f < (f32)pvars->chase_frames) {
                explosion = SPAWN_3303B8(moby + 0x10);
                if (explosion != 0) {
                    *(s32 *)(explosion + 0xB8) = (s32)moby;
                }
                func_L39_005F3488(4, 0, moby, 0x109A);
                func_L01_00451FE0(moby, 0x3F, &D_L40_00242930, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                func_L40_0053F6E0(moby);
                func_L39_0066C470((void *)bot_uid);
                func_L01_004450F0(moby, 0x25, -1);
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L39_005F2FF8(moby, 1);
                return;
            }
        }
        goto post;
    }
post:
    func_L40_003ED308(moby);
range:
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14) ||
        *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        func_L40_0053F6E0(moby);
        func_L39_0066C470((void *)bot_uid);
        func_L01_004450F0(moby, 0x25, -1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
    }
    return;
}
/* localdecomp:end func_L40_003EC320 */

/* localdecomp:start func_L40_003ECFA0 */
extern u8 D_L40_00249FC0[];
extern s32 func_L40_003ED0C8(void *obj);
extern f32 func_L01_0040E548(void *a, void *b);
extern void func_L01_004472C0(void *obj);
extern u8 *func_L01_00447490(void *obj, s32 a, s32 b);
extern u8 *func_L39_0061CEA0(void *a);
extern void func_L40_0048C560(void *obj, void *p, s32 a, s32 b, s32 c);
extern void func_L40_003EC050(void *a, void *b);

/* ball_bot_update_prelude: the Ball Bot update's common first half: state 0 sets it up (ball_bot_init_state), a near player makes it probe the ground, damage is applied unless the
 * hit comes from the same team, then the network messages run.
 * @return 1 when the update must stop this frame */
s32 func_L40_003ECFA0(void *unit, u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    s32 take_damage;
    if (moby[0x20] == 0) {
        if (func_L40_003ED0C8(moby) != 0) {
            return 1;
        }
        *(u128_t *)(pvars + 0x2C0) = *(u128_t *)(moby + 0x10);
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L40_00249FC0, moby + 0x10) < 256.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0xF;
        }
    }
    take_damage = 1;
    hit = func_L01_00447490(moby, 0x10000, 1);
    if (hit != 0 && *(s32 *)(hit + 0x20) != 0) {
        attacker = func_L39_0061CEA0(*(void **)(hit + 0x20));
        if (attacker != 0) {
            if ((*(s32 (**)(void *, s32))(*(u8 **)(attacker + 0x14) + 0x1C))(attacker, *(s32 *)(pvars + 0x2AC)) != 0) {
                take_damage = 0;
                moby[0xA8] = 0xFF;
            }
        }
    }
    if (take_damage != 0) {
        func_L40_0048C560(moby, pvars + 0x160, 0, 0, 0);
    }
    func_L40_003EC050(unit, moby);
    return 0;
}
/* localdecomp:end func_L40_003ECFA0 */

/* localdecomp:start func_L40_003ED0C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L40_003ECC28.c */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* ball_bot_init_state: sets a new Ball Bot's walker parameters (acceleration, speeds, turn rates), health (1), step timers and starts state 5/4.
 * @return 0 */
s32 func_L40_003ED0C8(void * moby_arg) {
    u8 * moby = moby_arg;

    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(s32 *)(pvars + 0x1DC) = -1;
    *(f32 *)(pvars + 0x74) = 0.5f;
    pvars[0x170] = 4;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x80) = 1.4835298f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.01192f;
    *(s32 *)(pvars + 0xAC) = -1;
    func_L01_0045BD78(moby, 0.018000001f, 0.38000003f, 0.010053097f, 0.25132743f);
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = 0.2f;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0xFF;
    func_L01_004450F0(moby, 5, 4);
    *(f32 *)(pvars + 0x2D4) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) / 60.0f;
    *(f32 *)(pvars + 0x2D8) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) / 60.0f;
    if (moby[0x43] != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L40_003ED0C8 */

/* localdecomp:start func_L40_003ED268 */
extern u8 D_L40_00242930;
__asm__(".extern D_L40_00242930, 16");
extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);

/* ball_bot_explode_effects: plays the Ball Bot's destruction sound (class sound 4) and throws its debris (crate_debris_spawn). */
void func_L40_003ED268(void *obj) {
    func_L39_005F3488(4, 0, obj, 0x109A);
    func_L01_00451FE0(obj, 0x3F, &D_L40_00242930, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
}
/* localdecomp:end func_L40_003ED268 */

/* localdecomp:start func_L40_003ED308 */
typedef struct {
    u8 pad0[104];
    u8 *vars;
    u8 pad6C[42];
    u16 timer;
} Obj3ECE68;

extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);

/* ball_bot_tick_timers: counts down the two timers at pVar +0x250/+0x254 and increments the 16-bit frame counter at moby +0x96 until it saturates. */
void func_L40_003ED308(Obj3ECE68 *obj) {
    u8 *vars = obj->vars;
    func_0038CAD0(vars + 592);
    func_0038CB00(vars + 596);
    if (obj->timer < 0xFFFF) {
        obj->timer++;
    }
}
/* localdecomp:end func_L40_003ED308 */
