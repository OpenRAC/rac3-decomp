#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D0DD0 (src/levels/39_multiplayer_menu/L39_006D08E8.c) */
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
void *func_001206F4(void *, void *);
long func_0012DCB0(void);
long func_00130760(long, long);
void func_001962D8(s32);
s32 func_001962E8(void);
extern u16 mp_clan_message_id_us[];
extern void *func_001206F4(void *, void *);
extern u16 mp_clan_message_id_us[];
void func_0014B008(void *);
void func_001962D8(s32);
s32 func_001962E8(void);

/* localdecomp:start func_L39_006CE648 */
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    s32 f2C;
} RequestMessagesRequest;
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    s32 f2C;
    s32 f30;
} RequestMessagesRequest10;
typedef struct {
    s32 f0;
    u8 pad4[0x30];
    u8 f34;
    u8 pad35[0x3B7];
    u8 f3EC;
    u8 pad3ED[7];
    u8 f3F4;
    u8 pad3F5[3];
    s32 f3F8;
    u8 pad3FC[4];
    s32 f400;
} RequestMessagesState;
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_clan_message_id_us[];
extern u8 net_clan_all_messages_callback_us[];
extern u8 net_clan_message_list_callback_us[];
extern s32 func_0017D780(void *, u8 *, s32);
extern s32 func_0017D2F8(void *, u8 *, s32);

s32 mp_clan_request_messages_us(u8 *arg0) {
    RequestMessagesState *p = (RequestMessagesState *)arg0;
    s32 r = 1;
    RequestMessagesRequest a;
    RequestMessagesRequest10 b;
    u8 buf[0x10];

    if (p->f3EC != 0) {
        void *n = *(void **)((u8 *)mp_lobby_context_us + 0x50);
        p->f3F4 = 1;
        ((s32 (*)(void *))func_0014B008)(buf);
        if (p->f34 != 0) {
            a.f0 = mp_clan_message_id_us[0];
            func_001206F4(a.f15, n);
            a.f28 = 1;
            a.f2C = p->f400;
            p->f3F8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
            func_001962D8(func_0017D780(&a, net_clan_all_messages_callback_us, 0));
            if (func_001962E8() != 0) {
                r = 0;
            }
        } else {
            b.f0 = mp_clan_message_id_us[0];
            func_001206F4(b.f15, n);
            b.f2C = 1;
            b.f28 = p->f0;
            b.f30 = p->f400;
            p->f3F8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
            func_001962D8(func_0017D2F8(&b, net_clan_message_list_callback_us, 0));
            if (func_001962E8() != 0) {
                r = 0;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CE648 */
