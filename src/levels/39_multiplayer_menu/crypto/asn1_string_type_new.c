#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004FA480 */
typedef struct Asn1String {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 str_type;
    /* 0x08 */ s32 data;
    /* 0x0C */ s32 padC;
    /* 0x10 */ s64 flags;
} Asn1String;
extern void *CRYPTO_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
/*
 * Allocates an empty ASN1_STRING of the given type (0x18 bytes). Parameter type is the ASN.1 tag.
 * Returns the string, or 0 after ERR_put_error 0x21 (out of memory).
 */
Asn1String *ASN1_STRING_type_new(s32 type) {
    Asn1String *str = CRYPTO_malloc(0x18);
    if (str == 0) {
        ERR_put_error(0xD, 0x74, 0x21, 0, 0);
        return 0;
    }
    str->str_type = type;
    str->length = 0;
    str->data = 0;
    str->flags = 0;
    return str;
}
/* localdecomp:end func_L39_004FA480 */
