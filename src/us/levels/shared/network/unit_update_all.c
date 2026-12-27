#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/network_types.h"

/*
 * NTSC-U version of `unit_update_all` in src/levels/shared/network/net_msg_cancel_create.c: the
 * timer global is `net_time_us`, level data moved.
 */
/* localdecomp:start func_L39_00669538 */
extern NetUnit net_units_us[50];
extern s32 net_messages_received_us;
extern s32 net_unit_update_time_us __attribute__((section(".sdata")));
extern s32 net_time_us[];
extern s32 frame_count_mp_us;
extern void func_L39_00669B18_00669538(void);
extern void net_msg_process_pending_us(void);
extern void net_msg_send_destroy_us(s32);
extern void moby_anim_advance_us(void *);
extern void moby_update_bounds_us(struct Moby *);
extern void net_msg_send_flush_us(s32);

/* Per-frame update of the units: processes received messages, flushes up to five outgoing ones
   every 15 frames, runs each active unit's think (when owned) and update callbacks, and sends
   destroy for units outside 2 to 1021 on any axis. */
void unit_update_all_us(void) {
    s32 i;
    struct Moby *o;

    func_L39_00669B18_00669538();
    net_messages_received_us = 0;
    net_unit_update_time_us = net_time_us[0];
    net_msg_process_pending_us();
    if (frame_count_mp_us % 15 == 0) {
        net_msg_send_flush_us(5);
    }
    for (i = 0; i < 50; i++) {
        if (net_units_us[i].unk_31 == 1 && (o = net_units_us[i].obj) != 0 && o->guber != 0 && o->pvar != 0) {
            if (net_units_us[i].unk_30 != 0 && net_units_us[i].unk_2C != 0) {
                net_units_us[i].unk_2C();
            }
            if (net_units_us[i].unk_28 != 0) {
                net_units_us[i].unk_28(net_units_us[i].obj);
            }
            if ((o = net_units_us[i].obj) != 0 && o->oclass == 0x109D) {
                moby_anim_advance_us(o);
                moby_update_bounds_us(net_units_us[i].obj);
            }
            if (net_units_us[i].obj->position.x < 2.0f || net_units_us[i].obj->position.x > 1021.0f || net_units_us[i].obj->position.y < 2.0f ||
                net_units_us[i].obj->position.y > 1021.0f || net_units_us[i].obj->position.z < 2.0f || net_units_us[i].obj->position.z > 1021.0f) {
                net_msg_send_destroy_us(net_units_us[i].uid);
            }
        }
    }
    func_L39_00669B18_00669538();
}
/* localdecomp:end func_L39_00669538 */
