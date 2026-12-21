#include "common.h"

/* localdecomp:start func_L39_004FA480 */
typedef struct Node_004FA480 { s32 length; s32 str_type; s32 data; s32 padC; s64 flags; } Node_004FA480;
extern void *func_L39_004BEED8(s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
/* ASN1_STRING_type_new: Allocates an empty ASN1_STRING of the given type (0x18 bytes). Parameter type is the ASN.1 tag. Returns the string, or 0 after ERR_put_error 0x21 (out of memory). */
Node_004FA480 *func_L39_004FA480(s32 type) {
    Node_004FA480 *str = func_L39_004BEED8(0x18);
    if (str == 0) {
        func_L39_004BC6C8(0xD, 0x74, 0x21, 0, 0);
        return 0;
    }
    str->str_type = type;
    str->length = 0;
    str->data = 0;
    *(long *)&str->flags = 0;
    return str;
}
/* localdecomp:end func_L39_004FA480 */
