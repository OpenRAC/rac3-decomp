#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0059C5E8 */
s32 mp_service_start_current(void);
extern void fade_to_black_mp_us(s32);
extern void sound_before_pump_stub_us(void);
extern void sound_pump_us(void);
extern void sound_stop_all_mp_us(void);
extern void disc_read_break_pending_mp_us(void);
extern void stream_reset_mp_us(void);
extern void net_control_shutdown_us(s32);
extern void net_config_shutdown_us(void);
extern void sce_gs_sync_path_us(s32, s32);
extern void sce_gs_sync_v_callback_us(s32);
extern void mp_mask_interrupt_us(s32);
extern void pad_port_close_us(s32, s32);
extern void multitap_close_port_us(s32);
extern void pad_end_us(void);
extern void multitap_end_us(void);
extern void sce_mc_sync_us(s32, s32, s32);
extern void sce_mc_end_us(void);
extern void net_shutdown_adaptor_us(void);
extern void mp_sce_cd_init_us(s32);
extern u8 D_L39_00242D08[];
extern void ring_rpc_shutdown_us(void);
extern void sif_exit_commands_us(void);
extern void load_exec_us(void *, s32, void *);

/* Runs a long sequence of engine setup calls (fade, graphics, sound and level subsystem init, a
 * loop over 8 slots), then finishes by calling `load_exec_us` with its three arguments. */
void mp_startup_us(void *a0, s32 a1, void *a2)
{
    s32 i;

    fade_to_black_mp_us(5);
    sound_before_pump_stub_us();
    sound_pump_us();
    sound_stop_all_mp_us();
    disc_read_break_pending_mp_us();
    stream_reset_mp_us();
    net_control_shutdown_us(0);
    net_config_shutdown_us();
    sce_gs_sync_path_us(0, 0);
    sce_gs_sync_v_callback_us(0);
    mp_mask_interrupt_us(2);
    for (i = 0; i < 8; i++) {
        pad_port_close_us(i >= 4, i % 4);
    }
    multitap_close_port_us(0);
    multitap_close_port_us(1);
    pad_end_us();
    multitap_end_us();
    sce_mc_sync_us(0, 0, 0);
    sce_mc_end_us();
    net_shutdown_adaptor_us();
    mp_sce_cd_init_us(5);
    ((s32 (*)(void *))mp_service_start_current)(D_L39_00242D08);
    ring_rpc_shutdown_us();
    sif_exit_commands_us();
    load_exec_us(a0, a1, a2);
}
/* localdecomp:end func_L39_0059C5E8 */
