#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_service_start.h"

/* localdecomp:start func_L39_0059D8F0 */
extern s32 module_stop(s32, s32, s32, void *);
extern s32 module_unload(s32);

/*
 * Stops a module of the other processor and unloads it. Returns 0, or a negative number on an
 * error. Runs two kernel-service calls on the handle a0 (`module_stop` with 0, 0 and a scratch
 * buffer, then `module_unload`) and returns 0 when both succeed, or the negative error.
 */
s32 mp_service_start(s32 module_id) {
    s32 stop_result[2];
    s32 result = -1;

    if (module_id >= 0) {
        /* These two calls are module_stop and module_unload: the handle is an IOP module id. */
        result = module_stop(module_id, 0, 0, stop_result);
        if (result >= 0) {
            result = module_unload(module_id);
            if (result >= 0) {
                result = 0;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_0059D8F0 */

/* localdecomp:start func_L39_0059D940 */
/* Same code as rac4-decomp's func_0045F460. */
s32 sce_sif_search_module();
s32 mp_service_start(s32);

/*
 * From rac4-decomp's func_0045F460 Gets an id from `sce_sif_search_module` and, if it is not
 * negative, runs `mp_service_start` on it. Returns that result, or 0 when there is no id.
 */
s32 mp_service_start_current(void) {
    s32 module_id;
    module_id = sce_sif_search_module();
    if (module_id >= 0) {
        return mp_service_start(module_id);
    }
    return 0;
}
/* localdecomp:end func_L39_0059D940 */

/* localdecomp:start func_L39_0059D978 */
s32 mp_service_start_current(void);
extern void fade_to_black_mp(s32);
extern void sound_before_pump_stub(void);
extern void sound_pump(void);
extern void sound_stop_all_mp(void);
extern void disc_read_break_pending_mp(void);
extern void stream_reset_mp(void);
extern void net_control_shutdown(s32);
extern void net_config_shutdown(void);
extern void sce_gs_sync_path(s32, s32);
extern void sce_gs_sync_v_callback(s32);
extern void mp_mask_interrupt(s32);
extern void pad_port_close(s32, s32);
extern void multitap_close_port(s32);
extern void pad_end(void);
extern void multitap_end(void);
extern void sce_mc_sync(s32, s32, s32);
extern void sce_mc_end(void);
extern void net_shutdown_adaptor(void);
extern void mp_sce_cd_init(s32);
extern u8 D_L39_00242B88[];
extern void ring_rpc_shutdown(void);
extern void sif_exit_commands(void);
extern void load_exec(void *, s32, void *);

/*
 * Closes sound, disc, network and display, then starts another program with the given arguments.
 * Start-up of the multiplayer program, run from its entry (`mp_entry`) with the program name, an
 * argument count and an argument list. It fades to black (`fade_to_black_mp`, 5), runs a long
 * fixed series of engine initialisers (a loop over 8 slots in two groups of four is among them),
 * calls `mp_service_start_current`, and finally passes the arguments on to `load_exec` (the C
 * runtime's start).
 */
void mp_startup(void *prog_name, s32 argc, void *argv)
{
    s32 i;

    fade_to_black_mp(5);
    sound_before_pump_stub();
    sound_pump();
    sound_stop_all_mp();
    disc_read_break_pending_mp();
    stream_reset_mp();
    net_control_shutdown(0);
    net_config_shutdown();
    sce_gs_sync_path(0, 0);
    sce_gs_sync_v_callback(0);
    mp_mask_interrupt(2);
    for (i = 0; i < 8; i++) {
        pad_port_close(i >= 4, i % 4);
    }
    multitap_close_port(0);
    multitap_close_port(1);
    pad_end();
    multitap_end();
    sce_mc_sync(0, 0, 0);
    sce_mc_end();
    net_shutdown_adaptor();
    mp_sce_cd_init(5);
    ((s32 (*)(void *))mp_service_start_current)(D_L39_00242B88);
    ring_rpc_shutdown();
    sif_exit_commands();
    load_exec(prog_name, argc, argv);
}
/* localdecomp:end func_L39_0059D978 */
