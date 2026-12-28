#include "common.h"
#include "version.h"
#include "structs/globals_network.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 offset;
    s32 size;
} IopModule;

typedef struct {
    u8 pad0[0x48];
    IopModule modules[14];
} IopPackage;


extern struct MpNetworkState mp_network_state;
extern char net_module_1_args[];
extern char net_module_2_args[];
extern char net_module_6_args[];
extern char net_module_9_args[];
extern char net_module_13_args[];
extern s32 net_load_adaptor(void);
extern s32 net_load_iop_module(void *, s32, void *, s32, void *);
extern long net_input_clock(void);
extern void ring_rpc_initialize(s32);
extern void input_initialize(s32, s32, s32, long (*)(void));
extern void input_suspend_polling(void);

/* localdecomp:start mp_net_modules */
/*
 * Load the network and input modules from package using scratch as the IOP destination. Start and
 * suspend keyboard polling. Return 0 at state 2 or 1 on failure.
 */
s32 mp_net_modules(IopPackage *package, void *scratch)
{
    s32 result = net_load_adaptor();

    if (result) {
        return result;
    }
#ifndef VERSION_ASIA /* No network stack: these versions only play on one console. */
    if (net_load_iop_module((void *)(package->modules[1].offset + (u32)package), package->modules[1].size,
                      scratch, 0x3E, net_module_1_args) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[11].offset + (u32)package), package->modules[11].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[0].offset + (u32)package), package->modules[0].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[2].offset + (u32)package), package->modules[2].size,
                      scratch, 0x12, net_module_2_args) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[7].offset + (u32)package), package->modules[7].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[8].offset + (u32)package), package->modules[8].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[3].offset + (u32)package), package->modules[3].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[6].offset + (u32)package), package->modules[6].size,
                      scratch, 0xE, net_module_6_args) < 0) {
        return 1;
    }
    ring_rpc_initialize(0);
    if (net_load_iop_module((void *)(package->modules[5].offset + (u32)package), package->modules[5].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
#endif
    if (net_load_iop_module((void *)(package->modules[9].offset + (u32)package), package->modules[9].size,
                      scratch, 0x2B, net_module_9_args) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[10].offset + (u32)package), package->modules[10].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
    if (net_load_iop_module((void *)(package->modules[13].offset + (u32)package), package->modules[13].size,
                      scratch, 0x1C, net_module_13_args) < 0) {
        return 1;
    }
    /* The lobby wants one keyboard, no mice and a priority 59 polling thread. */
    input_initialize(1, 0, 59, net_input_clock);
    input_suspend_polling();
#ifndef VERSION_ASIA
    if (net_load_iop_module((void *)(package->modules[12].offset + (u32)package), package->modules[12].size,
                      scratch, 0, 0) < 0) {
        return 1;
    }
#endif
    mp_network_state.state = 2;
    return 0;
}
/* localdecomp:end mp_net_modules */
