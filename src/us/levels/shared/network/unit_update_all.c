#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of `unit_update_all_us` (src/levels/shared/L39_0066BB58.c): the timer global is `net_time_us`, level data moved */
/* localdecomp:start func_L39_00669538 */
typedef struct NetUnitMoby {
    u8 p0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 p1C[0x4C];
    s32 w68;
    u8 p6C[0x24];
    s32 w90;
    u8 p94[0x16];
    s16 hAA;
} NetUnitMoby;
typedef struct NetUnit {
    s32 w0;
    u8 p4[0x18];
    NetUnitMoby *obj;
    u8 p20[8];
    void (*f28)(NetUnitMoby *);
    void (*f2C)(void);
    u8 b30;
    u8 b31;
    u8 p32[0x12];
} NetUnit;
extern NetUnit net_units_us[50];
extern s32 net_messages_received_us;
extern s32 net_unit_update_time_us __attribute__((section(".sdata")));
extern s32 net_time_us[];
extern s32 frame_count_mp_us;
extern void func_L39_00669B18_00669538(void);
extern void net_msg_process_pending(void);
extern void net_msg_send_destroy_us(s32);
extern void func_003C1A90(void *);
extern void func_003C26C8(NetUnitMoby *);
extern void net_msg_send_flush_us(s32);

void unit_update_all_us(void) {
    s32 i;
    NetUnitMoby *o;

    func_L39_00669B18_00669538();
    net_messages_received_us = 0;
    net_unit_update_time_us = net_time_us[0];
    net_msg_process_pending();
    if (frame_count_mp_us % 15 == 0) {
        net_msg_send_flush_us(5);
    }
    for (i = 0; i < 50; i++) {
        if (net_units_us[i].b31 == 1 && (o = net_units_us[i].obj) != 0 && o->w90 != 0 && o->w68 != 0) {
            if (net_units_us[i].b30 != 0 && net_units_us[i].f2C != 0) {
                net_units_us[i].f2C();
            }
            if (net_units_us[i].f28 != 0) {
                net_units_us[i].f28(net_units_us[i].obj);
            }
            if ((o = net_units_us[i].obj) != 0 && o->hAA == 0x109D) {
                func_003C1A90(o);
                func_003C26C8(net_units_us[i].obj);
            }
            if (net_units_us[i].obj->f10 < 2.0f || net_units_us[i].obj->f10 > 1021.0f || net_units_us[i].obj->f14 < 2.0f ||
                net_units_us[i].obj->f14 > 1021.0f || net_units_us[i].obj->f18 < 2.0f || net_units_us[i].obj->f18 > 1021.0f) {
                net_msg_send_destroy_us(net_units_us[i].w0);
            }
        }
    }
    func_L39_00669B18_00669538();
}
/* localdecomp:end func_L39_00669538 */
