#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_has_daylight_saving */
extern s32 console_has_t_version(void);
extern void func_00126310(u32 *);
extern s32 func_00126570(u8 *, s32, s32);
extern u8 console_fallback_daylight[];
/* console_has_daylight_saving: Return the hour adjustment flag for local time. Use the T version
 * fallback or zero on older configurations. */
s32 console_has_daylight_saving(void) {
    u32 settings[4];
    s32 daylight;
    if (console_has_t_version() != 0) {
        daylight = console_fallback_daylight[0];
    } else {
        func_00126310(settings);
        if (((settings[0] >> 13) & 7) == 0) {
            daylight = 0;
        } else {
            func_00126570((u8 *)settings + 4, 1, 1);
            daylight = (((u8 *)settings)[4] >> 4) & 1;
        }
    }
    return daylight;
}
/* localdecomp:end console_has_daylight_saving */
