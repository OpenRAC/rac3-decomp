#include "common.h"
#include "structs/globals_network.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern struct MpNetworkState mp_network_state;
extern char net_adaptor_module_path[];
extern char net_adaptor_module_name[];
extern s32 sce_sif_load_module(char *, s32, void *);
extern s32 sce_sif_search_module(char *);
extern void net_install_power_handler(void);

/* localdecomp:start net_load_adaptor */
/*
 * Retry loading DEV9, then look up the adaptor module. Set the ready byte and install power
 * handling when present. Return 0 on success or 1 if missing.
 */
s32 net_load_adaptor(void)
{
    while (sce_sif_load_module(net_adaptor_module_path, 0, 0) < 0) {
    }
    if (sce_sif_search_module(net_adaptor_module_name) >= 0) {
        mp_network_state.network_flag = 1;
        net_install_power_handler();
    } else {
        mp_network_state.network_flag = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end net_load_adaptor */
