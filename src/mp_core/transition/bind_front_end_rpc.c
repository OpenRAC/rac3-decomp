#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_bind_front_end_rpc(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_bind_front_end_rpc */
extern s32 mp_front_end_rpc_client[10] __attribute__((section(".sdata")));
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* mp_bind_front_end_rpc: Bind IOP service 0x11, retrying until its server pointer is ready.
   Issue command 2 and collect the sixteen-byte response. */
void mp_bind_front_end_rpc(void) {
    s32 reply[4];
    s32 delay;

    sce_sif_init_rpc(0);
    while (1) {
        if (sce_sif_bind_rpc(mp_front_end_rpc_client, 0x11, 1) < 0) {
            while (1) {
            }
        }
        while (sce_sif_check_stat_rpc(mp_front_end_rpc_client) != 0) {
        }
        if (mp_front_end_rpc_client[9] != 0) {
            break;
        }
        delay = 0xFFFF;
        while (--delay != -1) {
        }
    }
    sce_sif_call_rpc(mp_front_end_rpc_client, 2, 0, 0, 0, reply, 0x10, 0, 0);
}
/* localdecomp:end mp_bind_front_end_rpc */
