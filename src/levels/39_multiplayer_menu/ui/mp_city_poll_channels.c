#include "common.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void func_L39_006CC158(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern u8 *D_L39_0024D760;

/* localdecomp:start func_L39_006BD988 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 *D_L39_0024D760;
extern u8 D_001A5CD0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
s32 func_L39_006DC148(void *, s32);
void func_L39_006DAFC8(void *);
s32 func_L39_006DBD58(void *, s32, void *, void *);
void func_L04_00523E58(void *);

/* mp_city_poll_channels: (screen) Refresh channel choices for the saved city and update the
 * previous and next links when the list arrives. */
void func_L39_006BD988(u8 *screen) {
    u8 *network = D_001A5CD0;
    u8 *channels = *(u8 **)(D_L39_0024D760 + 0x4C);
    u8 *games = *(u8 **)(D_L39_0024D760 + 0x70);

    if ((u32)(*(s32 *)(network + 0x7C) - 0x28) < 0x3C) {
        if (func_L39_006BBBE0(screen)) {
            if (*(s32 *)(screen + 0x318) == 0
                && (s32)func_00130760(func_0012DCB0(), 0x24000) - *(s32 *)(channels + 0x1A0) >= 0x3A99
                && channels[0x199] == 0 && games[0x1C] == 0 && channels[0x15D] == 0) {
                *(s32 *)(screen + 0x318) = 1;
                if (func_L39_006DC148(channels, *(s32 *)(network + 0x7C))) {
                    func_L39_006DAFC8(channels);
                } else {
                    *(s32 *)(screen + 0x318) = 0;
                }
            } else if (channels[0x199] == 0 && *(s32 *)(screen + 0x318) != 0) {
                *(s32 *)(screen + 0x2F8) = func_L39_006DBD58(channels, *(s32 *)(screen + 0x2A8), screen + 0x2FC, screen + 0x300);
                func_L04_00523E58(channels);
                *(s32 *)(screen + 0x318) = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_006BD988 */

/* localdecomp:start func_L39_006BDAB8 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long arg0, long arg1);
extern void func_00195410(void);
s32 func_L39_006DB948(void *, s32, s32, s32, s32);

/* mp_city_choose_channel: (screen, unused, channelOut, cityId) Wait for channel requests and
 * retry selection once. Return success and restore periodic updates on success. */
s32 func_L39_006BDAB8(u8 *screen, s32 unused, s32 channelOut, s32 cityId) {
    u8 *channels = *(u8 **)(D_L39_0024D760 + 0x4C);
    u8 *games = *(u8 **)(D_L39_0024D760 + 0x70);
    s32 ok = 1;
    s32 start;
    s32 tries;

    channels[0x168] = 0;
    games[0x10] = 0;
    start = func_00130760(func_0012DCB0(), 0x24000);
    (void)&start;
    while (channels[0x199] && games[0x1C] && channels[0x15D]) {
        func_00195410();
        if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start > 15000) {
            ok = 0;
            goto end;
        }
    }
    end:;
    if (ok) {
        if (*(s32 *)(screen + 0x318)) {
            func_L04_00523E58(channels);
            *(s32 *)(screen + 0x318) = 0;
        }
        ok = func_L39_006DC148(channels, cityId);
    }
    for (tries = 2; tries != 0; tries--) {
        if (!ok) {
            continue;
        }
        ok = ((s32 (*)(void *))func_L39_006DAFC8)(channels);
        if (!ok) {
            continue;
        }
        start = func_00130760(func_0012DCB0(), 0x24000);
        while (channels[0x199]) {
            func_00195410();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - start >= 15001) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            ok = func_L39_006DB948(channels, cityId, channelOut, -1, 0);
            if (ok) {
                break;
            }
        }
    }
    func_L04_00523E58(channels);
{
    s32 interval = 10000;
    u8 enabled = 1;
    channels[0x168] = enabled;
    *(s32 *)(channels + 0x16C) = interval;
    games[0x10] = enabled;
    *(s32 *)(games + 0x14) = interval;
}
    return ok;
}
/* localdecomp:end func_L39_006BDAB8 */

/* localdecomp:start func_L39_006BDCC8 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *D_L39_00247914;
extern void func_L39_006BD408(s32);

/* from rac4-decomp's func_01EEFA5C */
/* mp_city_reload_channel: Refresh the city page from the current channel and return 1. */
s32 func_L39_006BDCC8(void) {
    func_L39_006BD408(D_L39_00247914[0xE0 / 4]);
    return 1;
}
/* localdecomp:end func_L39_006BDCC8 */
