#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D35D8 */
extern u16 mp_ignore_message_id_us[];
extern u8 net_forward_ignore_list_callback_us[];
extern s32 func_0012DCB0(void);
extern long func_00130760(s32, long);
extern s32 func_0017EEA0(void *, void *, s32);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);

/* If the object's first byte is nonzero, sets up a request (copies a 16-bit pattern, marks it used,
 * allocates a buffer) and starts it; returns 0 when the request fails, else 1. */
s32 mp_ignore_request_us(void *object) {
    u16 buffer[24];
    s32 result = 1;
    s32 value;

    if (*(u8 *)object != 0) {
        buffer[0] = mp_ignore_message_id_us[0];
        *(u8 *)((u8 *)object + 8) = result;
        value = func_0012DCB0();
        *(s32 *)((u8 *)object + 0xC) = (s32)func_00130760(value, 0x24000);
        func_001962D8(func_0017EEA0(buffer, net_forward_ignore_list_callback_us, 0));
        if (func_001962E8() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D35D8 */
