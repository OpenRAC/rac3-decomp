#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start cd_dispatch_power_event */
extern void (*mp_cd_power_handler)(s32);
extern void *mp_cd_power_gp;
extern s32 mp_cd_power_argument;
extern s32 mp_cd_power_inhibit;

/* cd_dispatch_power_event: Invoke the power handler with its argument and saved global
 * pointer unless registration is in progress. */
void cd_dispatch_power_event(void) {
    void (*handler)(s32) = mp_cd_power_handler;

    if (handler != 0 && mp_cd_power_inhibit == 0) {
        void *savedGp = CpuLoadGp(&mp_cd_power_gp);
        handler(mp_cd_power_argument);
        CpuSetGp(savedGp);
    }
}
/* localdecomp:end cd_dispatch_power_event */
