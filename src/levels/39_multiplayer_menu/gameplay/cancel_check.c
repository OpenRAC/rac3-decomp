#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00515F90 */
typedef struct CancelCheck {
    s32 stop;
    s32 arg;
} CancelCheck;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 tag;
} CancelCheckString;


/* Calls the cancel callback of a record with its argument and returns 1 when it asks to stop, 0
   otherwise (also for a null record). Parameter check is the record (callback, argument). */
s32 cancel_check(CancelCheck *check) {
    s32 stop = 0;

    if (check) {
        stop = check->stop;
        stop = ((s32 (*)(s32))stop)(check->arg) != 0;
    }
    return stop;
}
/* localdecomp:end func_L39_00515F90 */

/* localdecomp:start func_L39_00515FC0 */
s32 i2d_ASN1_bytes(s32, s32, s32, s32);
/*
 * Encodes an ASN.1 string with its own type as the tag and class 0, through i2d_ASN1_bytes.
 * Parameters: string the string, write_ptr the write pointer.
 */
void i2d_ASN1_bytes_default(CancelCheckString *string, s32 write_ptr) {
    i2d_ASN1_bytes((s32) string, write_ptr, (string->tag), 0);
}
/* localdecomp:end func_L39_00515FC0 */

/* localdecomp:start func_L39_00515FE0 */
s32 d2i_ASN1_type_bytes(s32, s32, s32, s32);

/*
 * Decodes a DER string of one of the text types (mask 0x1D16) with d2i_ASN1_type_bytes.
 * Parameters: string_out the optional string to fill, read_ptr the read pointer, length the bytes
 * available.
 */
void d2i_ASN1_text_string(s32 string_out, s32 read_ptr, s32 length) {
    d2i_ASN1_type_bytes(string_out, read_ptr, length, 0x1D16);
}
/* localdecomp:end func_L39_00515FE0 */
