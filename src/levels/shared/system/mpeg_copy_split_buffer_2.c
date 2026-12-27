#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D5AE8 */
extern void *mem_copy(void *destination, const void *source, u32 count);

/* Copies two input spans into two output spans, as into a ring buffer that may wrap. Returns the
   number of bytes copied, or 0 without copying if the outputs together are too small. */
s32 mpeg_copy_split_buffer_l01(u8 *first_output, s32 first_size, u8 *second_output, s32 second_size, u8 *first_input, s32 first_length, u8 *second_input, s32 second_length) {
    s32 difference;
    if (first_size + second_size < first_length + second_length) return 0;
    if (first_length >= first_size) {
        difference = first_size - first_length;
        mem_copy(first_output, first_input, first_size);
        mem_copy(second_output, first_input + first_size, first_length - first_size);
        mem_copy(second_output + first_length - first_size, second_input, second_length);
    } else {
        difference = first_size - first_length;
        if (second_length >= difference) {
            mem_copy(first_output, first_input, first_length);
            mem_copy(first_output + first_length, second_input, difference);
            mem_copy(second_output, second_input + first_size - first_length, second_length - difference);
        } else {
            mem_copy(first_output, first_input, first_length);
            mem_copy(first_output + first_length, second_input, second_length);
        }
    }
    return first_length + second_length;
}
/* localdecomp:end func_L01_004D5AE8 */
