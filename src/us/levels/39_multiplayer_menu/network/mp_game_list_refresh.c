#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D5AB8 (src/levels/39_multiplayer_menu/L39_006D5208.c) */
extern u16 mp_browser_message_id_us[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);
extern u16 mp_browser_message_id_us[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 mp_game_list_refresh_us(u8 *);

/* localdecomp:start func_L39_006D3328 */
typedef struct {
    u16 f0;
    u8 pad2[0x16 - 2];
    u16 f16;
    u16 f18;
} RefreshRequest;
extern u16 mp_browser_message_id_us[];
extern u8 net_forward_game_list_callback_us[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F9C0(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8(void);

/* Starts a request through func_0017F9C0 with a record holding a value from the object, sets its
 * busy flag and a timeout from func_00130760, and returns 1 when func_001962E8 then reports no
 * error. */
s32 mp_game_list_refresh_us(u8 *arg0) {
    RefreshRequest buf;
    s32 ret;

    buf.f0 = mp_browser_message_id_us[0];
    buf.f18 = *(u16 *)(arg0 + 0x28);
    buf.f16 = 1;
    arg0[0x1C] = 1;
    *(s32 *)(arg0 + 0x20) = (s32) func_00130760(func_0012DCB0(), 0x24000);
    ret = func_0017F9C0(&buf, net_forward_game_list_callback_us, 0);
    func_001962D8(ret);
    return func_001962E8() == 0;
}
/* localdecomp:end func_L39_006D3328 */
