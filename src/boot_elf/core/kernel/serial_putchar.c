#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_print_output.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_00120668 */
extern s32 kputchar(s32);
/* Sends a character to the serial port, expanding a newline into CR LF. */
void serialPutchar(s32 ch) {
    if (ch == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(ch);
    }
}
/* localdecomp:end func_00120668 */

/* localdecomp:start func_001206A0 */
/* Converts a double, given as its raw bits, to an integer without floating-point instructions,
   ignoring the sign. Returns 0 for tiny values and 9999 for large ones; a fraction rounds up
   only from three quarters. */
int kprintf_ftoi(long double_bits) {
    unsigned long bits = double_bits;
    long exponent = (long)((bits << 1) >> 53);
    exponent -= 1075;
    if (exponent < -53) return 0;
    if (exponent >= 13) return 9999;
    bits = (bits << 12) >> 12;
    bits |= 1UL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= (int)(exponent - 2);
        if ((bits & 3) == 3) bits = (bits >> 2) + 1;
        else bits >>= 2;
    } else {
        bits <<= exponent;
    }
    { int result = bits; return result; }
}
/* localdecomp:end func_001206A0 */

/* localdecomp:start func_00120730 */
extern char float_mantissa_format[];
extern char float_positive_exponent_format[];
extern char float_negative_exponent_format[];
extern s32 kprintf_ftoi(long);
extern s32 format_to_output(PrintOutput *, s32, s32 *, char *, ...);

/* Prints a double in scientific form through a character callback: a minus sign if needed, the
   value scaled into 0.1 to 1 as six digits, then the decimal exponent. Returns the number of
   characters written, or 0 if there is no room. */
s32 printf_float_exponent(PrintOutput *put_char, s32 cookie, s32 *room, double value) {
    s32 exponent = 0;
    s32 written = 0;
    s32 digits;

    if (*room == 0) {
        return 0;
    }
    if (value < 0.0) {
        value = 0.0 - value;
        put_char(cookie, room, '-');
        *room -= 1;
        written = 1;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = kprintf_ftoi((unsigned long)(value * 1000000.0));
    written += format_to_output(put_char, cookie, room, float_mantissa_format, digits);
    if (exponent >= 0) {
        written += format_to_output(put_char, cookie, room, float_positive_exponent_format, exponent);
    } else {
        written += format_to_output(put_char, cookie, room, float_negative_exponent_format, exponent);
    }
    return written;
}
/* localdecomp:end func_00120730 */
