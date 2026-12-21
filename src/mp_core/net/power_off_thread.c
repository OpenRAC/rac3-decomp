#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 net_main_thread;
extern char net_adaptor_device[];
extern char net_power_message[];
extern s32 func_001262A0(void);
extern s32 func_001261D0(s32);
extern void ez_net_ctl_down_interface(void);
extern void mp_sce_gs_sync_v(s32);
extern void mp_shutdown_devices(void);
extern s32 sce_devctl(char *, s32, s32, s32, s32, s32);
extern s32 func_0011E718(const char *, ...);
extern s32 cd_power_off(s32 *);

/* localdecomp:start net_power_off_thread */
/* net_power_off_thread: Wait for a power request and suspend the main thread. Bring down the
 * network, wait 30 vertical blanks and retry adaptor shutdown. Wait for power off indefinitely. */
void net_power_off_thread(void)
{
    s32 status;
    s32 frames;
    char *message;

    func_001262A0();
    func_001261D0(net_main_thread);
    ez_net_ctl_down_interface();
    for (frames = 30; frames > 0; frames--) {
        mp_sce_gs_sync_v(0);
    }
    mp_shutdown_devices();
    for (;;) {
        message = net_power_message;
        /* The DEV9 power-off request can fail while the adaptor is busy. */
        if (sce_devctl(net_adaptor_device, 0x4402, 0, 0, 0, 0) < 0) {
            continue;
        }
        func_0011E718(message);
        while (!cd_power_off(&status) || status != 0) {
        }
        break;
    }
    /* The PAL shutdown thread stops here and never returns. */
    for (;;) {
    }
}
/* localdecomp:end net_power_off_thread */

/* localdecomp:start net_signal_power_off */
extern s32 * func_00126290();
/* net_signal_power_off: Signal the shutdown semaphore from the registered power callback. */
void net_signal_power_off(void) {
    func_00126290();
}
/* localdecomp:end net_signal_power_off */
