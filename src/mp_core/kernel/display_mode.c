#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_get_display_mode */
extern s32 console_has_t_version(void);
extern void func_00126310(u32 *);
extern u8 console_fallback_display_mode[];
/* console_get_display_mode: Return the two display mode bits used by level 39 or the fallback
 * mode on T versions. */
s32 console_get_display_mode(void) {
    u32 settings[4];
    if (console_has_t_version() == 0) {
        func_00126310(settings);
        return (settings[0] >> 1) & 3;
    }
    return console_fallback_display_mode[0];
}
/* localdecomp:end console_get_display_mode */

LINKER_REMNANT("asm/mp_core/remnants", func_00191FE8);

/* localdecomp:start console_get_timezone_minutes */
extern s16 console_fallback_timezone[];
extern s32 console_has_t_version(void);
extern void func_00126310(u32 *);
/* console_get_timezone_minutes: Return the signed time zone offset in minutes. Older
 * configurations default to 540 minutes and T versions use a saved value. */
s32 console_get_timezone_minutes(void) {
 u32 settings[4];
s32 offsetMinutes; if (console_has_t_version() != 0) { offsetMinutes = console_fallback_timezone[0]; } else { func_00126310(settings); offsetMinutes = (s32)settings[0] >> 21; if (((settings[0] >> 13) & 7) == 0) { offsetMinutes = 0x21C; } } return offsetMinutes;
}
/* localdecomp:end console_get_timezone_minutes */

LINKER_REMNANT("asm/mp_core/remnants", func_00192040);
