#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */
extern void libc_sprintf(s32, u8 *, s32);

/* localdecomp:start func_L01_004BEC88 */
extern s32 number_separators_off[];
extern char number_format_millions[];
extern char number_format_thousands[];
extern char number_format_plain[];

/*
 * Writes a number into buf as text, with thousands separators when the menu word is 0 (probably
 * the English language setting), otherwise as plain digits.
 */
void format_number_grouped(char *buf, s32 value) {
    if (number_separators_off[0] == 0) {
        if (value > 999999) {
            ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_millions, value / 1000000, (value / 1000) % 1000, value % 1000);
        } else if (value >= 1000) {
            ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_thousands, value / 1000, value % 1000);
        } else {
            ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_plain, value);
        }
    } else {
        ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_plain, value);
    }
}
/* localdecomp:end func_L01_004BEC88 */
