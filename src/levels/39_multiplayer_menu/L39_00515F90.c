#include "common.h"

/* localdecomp:start func_L39_00515F90 */
typedef struct S_00515F90 {
    s32 fn;
    s32 arg;
} S_00515F90;

/* Calls the cancel callback of a record with its argument and returns 1 when it asks to stop, 0
   otherwise (also for a null record). Parameter check is the record (callback, argument). */
s32 func_L39_00515F90(S_00515F90 *check) {
    s32 stop = 0;

    if (check) {
        stop = check->fn;
        stop = ((s32 (*)(s32))stop)(check->arg) != 0;
    }
    return stop;
}
/* localdecomp:end func_L39_00515F90 */

/* localdecomp:start func_L39_00515FC0 */
s32 func_L39_0050A098(s32, s32, s32, s32);
/* i2d_ASN1_bytes_default: Encodes an ASN.1 string with its own type as the tag and class 0,
   through i2d_ASN1_bytes. Parameters: string the string, write_ptr the write pointer. */
void func_L39_00515FC0(void *string, s32 write_ptr) {
    func_L39_0050A098((s32) string, write_ptr, (*(s32 *)((u8 *)string + 4)), 0);
}
/* localdecomp:end func_L39_00515FC0 */

/* localdecomp:start func_L39_00515FE0 */
s32 func_L39_00509EA0(s32, s32, s32, s32);

/* d2i_ASN1_text_string: Decodes a DER string of one of the text types (mask 0x1D16) with
   d2i_ASN1_type_bytes. Parameters: string_out the optional string to fill, read_ptr the read
   pointer, length the bytes available. */
void func_L39_00515FE0(s32 string_out, s32 read_ptr, s32 length) {
    func_L39_00509EA0(string_out, read_ptr, length, 0x1D16);
}
/* localdecomp:end func_L39_00515FE0 */
