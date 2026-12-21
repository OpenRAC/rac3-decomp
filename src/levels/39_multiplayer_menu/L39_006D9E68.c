#include "common.h"

typedef struct Loc_006DA090 {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 f30[0x40];
} Loc_006DA090;
typedef struct Obj_006DA090 {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} Obj_006DA090;

/* declared by functions of L39_006D8E90.c, which this file was cut from */
extern Obj_006DA090 *D_L39_0024D760;
s32 func_001206F4(void *, s32);
void func_001961E8(void *);
s32 func_001961F8(void);
extern u16 D_L39_00249EE8[];
void func_L39_005958A0(void *, void *, s32);
extern Obj_006DA090 *D_L39_0024D760 __attribute__((section(".data")));

/* localdecomp:start func_L39_006D9E68 */
/* best: 75 diff with file flags (float 0.6f goes via $gp lit; --mode N --as ps2as builds it inline).
   Remaining: retail schedules lw 0x54 before the a3 branch and puts s0=0 / s2=0 in the jal / beqz delay
   slots; ours puts lw 0x54 in the bnez slot and leaves a nop. Tried: init placement, function-scope inits, switch. */
s32 func_L39_006DD608(s32, void *, s32);
s32 func_001206F4(void *, s32);
void func_L39_005958A0(void *, void *, s32);
void *func_0017EC38(void *);
void func_001961E8(void *);
s32 func_001961F8(void);
extern s32 func_L39_006D9328(void *, void *);
s32 func_00381FF0(s32);
void func_L39_006872E8(void *, s32, s32, s32, s32, f32);
extern void *D_001DC204_sda;
__asm__(".extern D_L39_0024D760, 16");
extern u16 D_L39_00249EE8[];

/* mp_player_lookup_send_private: (service, accountId, message, skipPresence) Optionally check
 * the recipient's presence, validate the text and send a direct line. Return 0 if blocked or
 * failed, otherwise 1. */
s32 func_L39_006D9E68(s32 service, s32 accountId, void *message, s32 skipPresence) {
    Loc_006DA090 request;
    Obj_006DA090 *lobby;
    s32 success;
    s32 connection;
    s32 news;
    void *players;

    lobby = D_L39_0024D760;
    connection = lobby->f50;
    news = lobby->f54;
    players = *(void **)((u8 *)lobby + 0x48);
    if (!skipPresence) {
        u8 *record = (u8 *)func_L39_006D9328(players, (void *)accountId);
        s32 title = 0;
        s32 detail = 0;
        if (record != 0) {
            s32 presence = *(s32 *)(record + 0x40);
            if (presence == 0) {
                title = func_00381FF0(0x1855);
            } else if (presence == 3) {
                title = func_00381FF0(0x184F);
                detail = func_00381FF0(0x1854);
            }
        }
        if (title != 0) {
            func_L39_006872E8(D_001DC204_sda, title, detail, 4, 0, 0.6f);
            return 0;
        }
    }
    success = func_L39_006DD608(news, message, 0);
    if (success != 0) {
        request.f00 = D_L39_00249EE8[0];
        func_001206F4((u8 *)&request + 0x15, connection);
        request.f28 = 1;
        request.f2C = accountId;
        func_L39_005958A0(request.f30, message, 0x40);
        func_001961E8(func_0017EC38(&request));
        if (func_001961F8() != 0) {
            lobby->f10 = 0x3F;
            if (lobby->f14 == 0) {
                lobby->f14 = 0x3F;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D9E68 */
