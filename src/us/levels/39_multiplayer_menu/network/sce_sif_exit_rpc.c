#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0066FEB0 */
extern s32 mp_tuning_checksum_us(void);
extern s32 sif_rpc_exit_result_us[];

/* Stores the result of `mp_tuning_checksum_us` into `sif_rpc_exit_result_us`[0]. */
void sce_sif_exit_rpc_us(void) {
    sif_rpc_exit_result_us[0] = mp_tuning_checksum_us();
}
/* localdecomp:end func_L39_0066FEB0 */
