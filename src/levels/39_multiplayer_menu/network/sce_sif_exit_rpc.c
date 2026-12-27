#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00672800 */
s32 mp_tuning_checksum();
extern s32 sif_rpc_exit_result[];

/*
 * Ends the RPC layer and keeps the result. SceSifExitRpc: Stores the result of
 * `mp_tuning_checksum` in `sif_rpc_exit_result`[0].
 */
void sce_sif_exit_rpc(void) {
    sif_rpc_exit_result[0] = mp_tuning_checksum();
}
/* localdecomp:end func_L39_00672800 */
