#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C7B40 (src/levels/39_multiplayer_menu/L39_006C69C0.c) */
/* localdecomp:start func_L39_006C5050 */
typedef struct { s32 a, b, c, type; } StatsStatIdData19;
extern StatsStatIdData19 mp_stats_definitions_us[][25];
extern f32 mp_stats_value_divisor_us __attribute__((section(".data")));
extern char mp_stats_integer_format_us[];
extern char mp_stats_decimal_format_us[];
extern char mp_stats_thousands_format_us[];
s32 func_001321C8(f32);
s32 func_00120048(char *, const char *, ...);

/* Formats a value into buf as text depending on the entry type: type 1 divides by a scale and
 * prints it, type 2 prints arg3, larger values above 99999 are rounded to thousands, else it prints
 * the value as is. */
void mp_stats_format_value_us(u8 *arg0, char *buf, s32 value, s32 arg3) {
    s32 type = mp_stats_definitions_us[*(s32 *)(arg0 + 0xD4C)][*(s32 *)(arg0 + 0xB64)].type;

    if (type == 1) {
        func_00120048(buf, mp_stats_decimal_format_us, func_001321C8(value / mp_stats_value_divisor_us));
    } else if (type == 2) {
        func_00120048(buf, mp_stats_integer_format_us, arg3);
    } else if (value > 99999) {
        value = (value + 500) / 1000;
        func_00120048(buf, mp_stats_thousands_format_us, value);
    } else {
        func_00120048(buf, mp_stats_integer_format_us, value);
    }
}
/* localdecomp:end func_L39_006C5050 */
