#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start debug_buffer_character */
extern int mp_debug_line_length;
extern char mp_debug_line[];
extern s32 deci2_print_line();

/* debug_buffer_character: Append character to the debug line. Submit a terminated line on
 * newline or when the buffer approaches capacity. */
void debug_buffer_character(int character)
{
    int index;

    if (mp_debug_line_length >= 0x7E) {
        mp_debug_line_length = 0;
        mp_debug_line[0x7F] = 0;
        deci2_print_line(mp_debug_line);
    }
    index = mp_debug_line_length;
    if (character == '\n') {
        mp_debug_line_length = 0;
        mp_debug_line[index] = character;
        mp_debug_line[index + 1] = 0;
        deci2_print_line(mp_debug_line);
        return;
    }
    mp_debug_line_length = index + 1;
    mp_debug_line[index] = character;
}
/* localdecomp:end debug_buffer_character */
