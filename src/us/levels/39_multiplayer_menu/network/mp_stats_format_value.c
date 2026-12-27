#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006C5050 */
extern struct MpStatsDefinitions mp_stats_definitions_us[][25];
extern f32 mp_stats_value_divisor_us __attribute__((section(".data")));
extern char mp_stats_integer_format_us[];
extern char mp_stats_decimal_format_us[];
extern char mp_stats_thousands_format_us[];
s32 func_001321C8(f32);
s32 mp_sprintf_us(char *, const char *, ...);

/* Formats a value into buf as text depending on the entry type: type 1 divides by a scale and
 * prints it, type 2 prints arg3, larger values above 99999 are rounded to thousands, else it prints
 * the value as is. */
void mp_stats_format_value_us(struct MpStatsScreen *screen, char *buf, s32 value, s32 rank) {
    s32 type = mp_stats_definitions_us[screen->unk_D4C][screen->unk_B64].type;

    if (type == 1) {
        mp_sprintf_us(buf, mp_stats_decimal_format_us, func_001321C8(value / mp_stats_value_divisor_us));
    } else if (type == 2) {
        mp_sprintf_us(buf, mp_stats_integer_format_us, rank);
    } else if (value > 99999) {
        value = (value + 500) / 1000;
        mp_sprintf_us(buf, mp_stats_thousands_format_us, value);
    } else {
        mp_sprintf_us(buf, mp_stats_integer_format_us, value);
    }
}
/* localdecomp:end func_L39_006C5050 */
