#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006B22B0 (src/levels/39_multiplayer_menu/L39_006B2120.c) */
/* localdecomp:start func_L39_006AF948 */
typedef struct {
    u8 pad0[0x199];
    u8 f199;
} OnlinePendingData;
typedef struct {
    u8 pad0[0x4C];
    OnlinePendingData *f4C;
} OnlineChannelsData;

__asm__(".extern D_L39_0024D860, 16");
extern OnlineChannelsData *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_00195500(void);
void mp_channel_filter_city(s32, s32);
s32 mp_channel_request_list_us(OnlinePendingData *);
s32 mp_channel_auto_pick_us(OnlinePendingData *, s32, s32, s32, s32);
void func_L04_0051FB50(OnlinePendingData *);

/* Waits (up to a timeout) for a device to be idle, then runs a sequence of calls on it twice, with
 * its own helper functions, retrying up to twice. Returns 1 when everything succeeds, else 0. */
s32 mp_online_choose_channel_us(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ok = 1;
    OnlinePendingData *p = mp_lobby_context_us->f4C;
    s32 i;

    {
        s32 start = (s32)func_00130760(func_0012DCB0(), 0x24000);
        while (p->f199 != 0) {
            func_00195500();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 15000) {
                ok = 0;
                break;
            }
        }
    }
    if (ok) {
        ok = ((s32 (*)(OnlinePendingData *, s32))mp_channel_filter_city)(p, arg3);
    }
    for (i = 2; i != 0; i--) {
        if (ok) {
            ok = mp_channel_request_list_us(p);
            if (ok) {
                s32 start = (s32)func_00130760(func_0012DCB0(), 0x24000);
                while (p->f199 != 0) {
                    func_00195500();
                    if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 15000) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    ok = mp_channel_auto_pick_us(p, arg3, arg2, -1, 0);
                    if (ok) {
                        break;
                    }
                }
            }
        }
    }
    func_L04_0051FB50(p);
    return ok;
}
/* localdecomp:end func_L39_006AF948 */
