#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 attributes;
    s32 option;
} SemaphoreConfig;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    u8 pad18[0x30 - 0x18];
} ThreadConfig;

extern s32 net_main_thread;
extern s32 net_power_semaphore_copy;
extern s32 net_power_semaphore;
extern s32 net_power_thread_id;
extern u8 net_power_stack[];
extern u8 mp_global_pointer[] __attribute__((section(".sdata")));
extern void net_power_off_thread(void);
extern void net_signal_power_off(void);
extern s32 func_00126150(void);
extern s32 func_00126260(SemaphoreConfig *);
extern s32 func_001260F0(s32, s32);
extern s32 func_00126060(ThreadConfig *);
extern s32 thread_start_clean(s32, s32);
extern s32 cd_set_power_handler(void (*)(void), s32);

/* localdecomp:start net_install_power_handler */
/* net_install_power_handler: Record the main thread and start a priority 1 worker with an 8 KiB
 * stack. Register the callback that signals its semaphore. */
void net_install_power_handler(void)
{
    ThreadConfig threadConfig;
    SemaphoreConfig semaphoreConfig;

    net_main_thread = func_00126150();
    semaphoreConfig.maximum = 1;
    semaphoreConfig.initial = 0;
    semaphoreConfig.option = 0;
    net_power_semaphore = func_00126260(&semaphoreConfig);
    func_001260F0(func_00126150(), 2);
    threadConfig.stackSize = 0x2000;
    threadConfig.entry = net_power_off_thread;
    threadConfig.gp = mp_global_pointer;
    threadConfig.stack = net_power_stack;
    threadConfig.priority = 1;
    net_power_thread_id = func_00126060(&threadConfig);
    thread_start_clean(net_power_thread_id, net_power_semaphore);
    net_power_semaphore_copy = net_power_semaphore;
    cd_set_power_handler(net_signal_power_off, net_power_semaphore);
}
/* localdecomp:end net_install_power_handler */

extern s32 net_power_semaphore;
extern s32 net_power_thread_id;
extern char net_adaptor_device[];
extern char net_module_name[];
extern s32 sce_sif_search_module(char *);
extern s32 cd_set_power_handler(void (*)(void), s32);
extern s32 func_001260B0(s32);
extern s32 func_00126070(s32);
extern s32 func_00126270(s32);
extern s32 sce_devctl(char *, s32, s32, s32, s32, s32);

/* localdecomp:start net_shutdown_adaptor */
/* net_shutdown_adaptor: On leaving multiplayer, check for the network module, remove the power
 * handler and its worker, then retry the adaptor off command until accepted. */
void net_shutdown_adaptor(void)
{
    if (sce_sif_search_module(net_module_name) >= 0) {
        cd_set_power_handler(0, 0);
        func_001260B0(net_power_thread_id);
        func_00126070(net_power_thread_id);
        func_00126270(net_power_semaphore);
        while (sce_devctl(net_adaptor_device, 0x4402, 0, 0, 0, 0) < 0) {
        }
    }
}
/* localdecomp:end net_shutdown_adaptor */

typedef void (*SessionCallback)(void);
typedef struct {
    u8 pad0[0x2CC];
    SessionCallback begin;
    SessionCallback update;
} CallbackSession;

extern CallbackSession mp_network_state;

/* localdecomp:start net_set_wait_begin */
/* net_set_wait_begin: Replace the callback run when a network wait starts and return the old
 * callback. */
SessionCallback net_set_wait_begin(SessionCallback callback)
{
    SessionCallback previous = mp_network_state.begin;

    mp_network_state.begin = callback;
    return previous;
}
/* localdecomp:end net_set_wait_begin */

/* localdecomp:start net_set_wait_update */
/* net_set_wait_update: Replace the callback run during each wait iteration and return the old
 * callback. */
SessionCallback net_set_wait_update(SessionCallback callback)
{
    SessionCallback previous = mp_network_state.update;

    mp_network_state.update = callback;
    return previous;
}
/* localdecomp:end net_set_wait_update */

/* localdecomp:start net_begin_wait */
/* net_begin_wait: Run the optional begin hook once before polling a network request. */
void net_begin_wait(void)
{
    if (mp_network_state.begin) {
        mp_network_state.begin();
    }
}
/* localdecomp:end net_begin_wait */

/* localdecomp:start mp_net_pump */
/* mp_net_pump: Run the lobby update hook at network offset 0x2D0 during a blocking network wait. */
void mp_net_pump(void)
{
    if (mp_network_state.update) {
        mp_network_state.update();
    }
}
/* localdecomp:end mp_net_pump */
