#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void serial_printf(const char *, ...);
typedef s32 (*Out_127BC0)(s32, s32 *, s32);
extern s32 debug_format_part(Out_127BC0, s32, s32 *, char *, ...);
/* --- end of declarations from other files --- */

/* localdecomp:start debug_buffer_emit */
/* debug_buffer_emit: Append character through cursor and decrement remaining. Reserve the
 * final byte for NUL. Return one even when full, or zero for the wide terminator. */
s32 debug_buffer_emit(char **cursor, s32 *remaining, s32 character) {
    char *output;
    if (*remaining == 0) {
        return 1;
    }
    if (character < 0x100) {
        if (*remaining == 1) {
            character = 0;
        }
        output = *cursor;
        *output = character;
        output++;
        *cursor = output;
        *remaining = *remaining - 1;
        return 1;
    }
    *(*cursor) = 0;
    return 0;
}
/* localdecomp:end debug_buffer_emit */

/* localdecomp:start debug_line_emit */
extern void debug_buffer_character(s32);
/* debug_line_emit: Route a nonzero character to the debug line buffer. Ignore cookie and
 * limit and return one. */
s32 debug_line_emit(s32 unusedCookie, s32 unusedLimit, s32 character) {
    if (character != 0) {
        debug_buffer_character(character);
    }
    return 1;
}
/* localdecomp:end debug_line_emit */

/* localdecomp:start debug_serial_emit */
extern void serial_put_char(s32);
/* debug_serial_emit: Send a nonzero character to the serial port. Ignore cookie and limit and
 * return one. */
s32 debug_serial_emit(s32 unusedCookie, s32 unusedLimit, s32 character) {
    if (character != 0) {
        serial_put_char(character);
    }
    return 1;
}
/* localdecomp:end debug_serial_emit */

/* localdecomp:start debug_format_part */
typedef s32 (*Out_00120730)(s32, s32 *, s32);
typedef char *va_list_1216C8;
/* debug_format_part: Print one part of a floating value with format and trailing arguments
 * through emit and cookie. Subtract its length from remaining and return that length. */
s32 debug_format_part(Out_00120730 emit, s32 cookie, s32 *remaining, char *format, ...) {
    extern s32 debug_vformat();
    va_list_1216C8 arguments;
    s32 count;
    arguments = (char *)__builtin_next_arg(format)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    count = debug_vformat(emit, cookie, *remaining, format, arguments);
    *remaining -= count;
    return count;
}
/* localdecomp:end debug_format_part */

/* localdecomp:start debug_snprintf */
extern s32 debug_vformat_00128BA8(void *, void *, s32, s32, void *);
extern s32 debug_buffer_emit(char **, s32 *, s32);

/* debug_snprintf: Print format and trailing arguments into destination within capacity.
 * Return the formatter's output count including truncated characters. */
s32 debug_snprintf(s32 destination, s32 capacity, s32 format, ...) {
    return debug_vformat_00128BA8(debug_buffer_emit, &destination, capacity, format, (char *)__builtin_next_arg(format) - 0x28);
}
/* localdecomp:end debug_snprintf */

/* localdecomp:start func_00128BF0 */
extern s32 debug_line_emit();
extern s32 debug_vformat();
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
/* debug_printf: Format the trailing arguments using format and the debug line callback.
 * Restore interrupts if they were enabled on entry. */
void func_00128BF0(char *format, ...) {
    s32 cookie;
    s32 restoreInterrupts;
    char *arguments;
    cookie = 0;
    restoreInterrupts = func_0012CD60();
    arguments = (char *)__builtin_next_arg(format) - 0x38;
    debug_vformat(debug_line_emit, &cookie, 0xFFFFFFFF, format, arguments);
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_00128BF0 */

/* localdecomp:start serial_printf */
extern s32 debug_serial_emit();
extern s32 debug_vformat();
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
/* serial_printf: Print format and trailing arguments directly to the serial port while
 * interrupts are disabled. Used for errors in the debug channel itself. */
void serial_printf(const char *format, ...) {
    s32 cookie;
    s32 restoreInterrupts;
    char *arguments;
    cookie = 0;
    restoreInterrupts = func_0012CD60();
    arguments = (char *)__builtin_next_arg(format) - 0x38;
    debug_vformat(debug_serial_emit, &cookie, 0xFFFFFFFF, format, arguments);
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end serial_printf */
