#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start serial_write_byte */
/* serial_write_byte: Poll the serial transmitter until it has room. Write character and
 * return it. */
s32 serial_write_byte(s32 character) {
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    *(volatile u8 *)0x1000F180 = character;
    return character;
}
/* localdecomp:end serial_write_byte */
