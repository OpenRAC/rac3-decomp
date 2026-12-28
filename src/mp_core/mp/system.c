#include "common.h"
#include "version.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00195008 */
extern s32 D_002412D8;
/* Store value for the menu transition. Level 39 passes 8 and the startup menu passes 1. */
void func_00195008(s32 value) {
    D_002412D8 = value;
}
/* localdecomp:end func_00195008 */


extern struct MpPlayerProfiles mp_player_profiles[8];
extern void *func_0011D534(void *, s32, s32);

/* localdecomp:start mp_reset_profiles */
/*
 * Clear all eight player profiles and enable the default mode. Start each camera with both axes
 * inverted and speed 50.
 */
void mp_reset_profiles(void)
{
    s32 profileIndex;

    for (profileIndex = 0; profileIndex < 8; profileIndex++) {
        struct MpPlayerProfiles *options = &mp_player_profiles[profileIndex];

        func_0011D534(options, 0, sizeof(*options));
        options->invert_y = 1;
        options->invert_x = 1;
        options->unk_08 = 50;
        options->invert_y_C = 1;
        options->invert_x_D = 1;
        options->unk_10 = 50;
        options->invert_y_14 = 1;
        options->invert_x_15 = 1;
        options->unk_18 = 50;
#ifdef VERSION_JP
        ((u8 *)options->bits)[0x81] = 0;
        options->unk_1C = 0;
#else
        options->unk_1C = 1;
#endif
#ifdef VERSION_ASIA
        options->name[48] = 2;
#endif
        options->unlocks = 1;
    }
}
/* localdecomp:end mp_reset_profiles */

/* localdecomp:start mp_shutdown_devices */
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void sound_stop_all(void);
extern s32 net_control_shutdown(s32);
extern s32 net_config_shutdown(void);
extern s32 sce_gs_sync_path(s32, s32);
extern s32 sce_gs_sync_v_callback(s32 a0);
extern void func_00126D00(int n);
extern s32 pad_port_close(s32 port, s32 slot);
extern s32 multitap_close_port(s32 request);
extern s32 pad_end(void);
extern void multitap_end(void);
extern s32 sce_mc_sync(s32 mode, s32 *cmd, s32 *result);
extern s32 sce_mc_end(void);

/*
 * Stop sound and clear interrupt and input resources before the power thread shuts down the
 * adaptor. Reset the display registers.
 */
void mp_shutdown_devices(void) {
    s32 slot;

    sound_before_pump_stub();
    sound_pump();
    sound_stop_all();
    net_control_shutdown(0);
    net_config_shutdown();
    sce_gs_sync_path(0, 0);
    sce_gs_sync_v_callback(0);
    func_00126D00(2);
    for (slot = 0; slot < 8; slot++) {
        /* Address four slots on each of the two controller ports. */
        pad_port_close(slot >= 4, slot % 4);
    }
    multitap_close_port(0);
    multitap_close_port(1);
    pad_end();
    multitap_end();
    sce_mc_sync(0, 0, 0);
    sce_mc_end();
    *(volatile unsigned long *)0x12000000 = 4;
    *(volatile unsigned long *)0x120000E0 = 0;
}
/* localdecomp:end mp_shutdown_devices */
