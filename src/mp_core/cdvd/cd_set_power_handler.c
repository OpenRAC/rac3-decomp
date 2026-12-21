#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 mp_cd_power_registered;
extern void *mp_cd_power_handler;
extern void *mp_cd_power_gp;
extern s32 mp_cd_power_argument;
extern s32 cd_install_power_handler(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* localdecomp:start cd_set_power_handler */
/* cd_set_power_handler: Register handler and argument for console power events and return the
 * previous handler. Install the SIF event hook on first use. */
void *cd_set_power_handler(void *handler, s32 argument) {
    void *previous;
    s32 restoreInterrupts;

    if (mp_cd_power_registered < 0)
        cd_install_power_handler();
    restoreInterrupts = func_0012CD60();
    previous = mp_cd_power_handler;
    mp_cd_power_argument = argument;
    mp_cd_power_handler = handler;
    CpuStoreGp(&mp_cd_power_gp);
    if (restoreInterrupts)
        func_0012CDB0();
    return previous;
}
/* localdecomp:end cd_set_power_handler */
