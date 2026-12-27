#include "common.h"
#include "structs/mp_gs_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sce_gs_put_disp_env */

typedef struct {
    s16 interlace;
    s16 outputMode;
    s16 frameMode;
    s16 version;
} GsPutDispEnvGsParameters;

extern void *gs_parameters(void);

/*
 * Write the display environment to the GS. Select the display register addresses according to the
 * saved hardware revision.
 */
void mp_sce_gs_put_disp_env(GsDisplayEnv *display)
{
    GsPutDispEnvGsParameters *graphics = gs_parameters();

    if (graphics->version == 1) {
        *(volatile u64 *)0x12000000 = display->pmode;
        *(volatile u64 *)0x12000070 = display->dispfb;
        *(volatile u64 *)0x12000080 = display->display;
        *(volatile u64 *)0x120000C0 = display->backgroundColor;
    } else {
        *(volatile u64 *)0x12000000 = display->pmode;
        *(volatile u64 *)0x12000020 = display->smode2;
        *(volatile u64 *)0x12000090 = display->dispfb;
        *(volatile u64 *)0x120000A0 = display->display;
        *(volatile u64 *)0x120000E0 = display->backgroundColor;
    }
}
/* localdecomp:end mp_sce_gs_put_disp_env */
TEXT_FILL(1);
