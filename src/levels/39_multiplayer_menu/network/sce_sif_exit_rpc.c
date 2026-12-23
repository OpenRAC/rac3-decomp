#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00672800 */
/*
 * sceSifExitRpc: Stores the result of `mp_tuning_checksum` in `sif_rpc_exit_result`[0].
 */
s32 mp_tuning_checksum();
extern s32 sif_rpc_exit_result[];

void func_L39_00672800(void) {
    sif_rpc_exit_result[0] = mp_tuning_checksum();
}
/* localdecomp:end func_L39_00672800 */
