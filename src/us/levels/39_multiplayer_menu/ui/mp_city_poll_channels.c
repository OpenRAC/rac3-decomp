#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006BD988 (src/levels/39_multiplayer_menu/L39_006BBB38.c) */
extern u8 *mp_lobby_context_us;

/* localdecomp:start func_L39_006BAE70 */
__asm__(".extern D_L39_0024D860, 16");
extern u8 *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
s32 mp_channel_filter_city(void *, s32);
void mp_channel_request_list_us(void *);
s32 mp_channel_neighbors(void *, s32, void *, void *);
void func_L04_0051FB50(void *);

/* When a global timer is in a window of 0x3C ticks, and `mp_city_is_active` passes, starts or
 * finishes a request in the object at +0x318 depending on elapsed time and several flags, calling
 * `mp_channel_request_list_us` or `mp_channel_neighbors`. */
void mp_city_poll_channels_us(u8 *arg0) {
    u8 *g = mp_network_state_us;
    u8 *s1 = *(u8 **)(mp_lobby_context_us + 0x4C);
    u8 *s2 = *(u8 **)(mp_lobby_context_us + 0x70);

    if ((u32)(*(s32 *)(g + 0x7C) - 0x28) < 0x3C) {
        if (mp_city_is_active(arg0)) {
            if (*(s32 *)(arg0 + 0x318) == 0
                && (s32)func_00130760(func_0012DCB0(), 0x24000) - *(s32 *)(s1 + 0x1A0) >= 0x3A99
                && s1[0x199] == 0 && s2[0x1C] == 0 && s1[0x15D] == 0) {
                *(s32 *)(arg0 + 0x318) = 1;
                if (mp_channel_filter_city(s1, *(s32 *)(g + 0x7C))) {
                    mp_channel_request_list_us(s1);
                } else {
                    *(s32 *)(arg0 + 0x318) = 0;
                }
            } else if (s1[0x199] == 0 && *(s32 *)(arg0 + 0x318) != 0) {
                *(s32 *)(arg0 + 0x2F8) = mp_channel_neighbors(s1, *(s32 *)(arg0 + 0x2A8), arg0 + 0x2FC, arg0 + 0x300);
                func_L04_0051FB50(s1);
                *(s32 *)(arg0 + 0x318) = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_006BAE70 */
