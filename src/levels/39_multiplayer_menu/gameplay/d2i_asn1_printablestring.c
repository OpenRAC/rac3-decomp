#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050A580 */
extern s32 d2i_ASN1_type_bytes(s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1];
    /* 0x01 */ u8 unk_01;
} D2iAsn1PrintablestringData;


/* d2i_ASN1_PRINTABLESTRING: Decodes a DER PrintableString: d2i_ASN1_type_bytes with the printable-string mask (2).
 * Parameters: a0 an optional in/out string, a1 the in/out read pointer, a2 the bytes available. */
s32 d2i_asn1_printablestring(s32 a, s32 pp, s32 length) {
    return d2i_ASN1_type_bytes(a, pp, length, 2);
}
/* localdecomp:end func_L39_0050A580 */

/* localdecomp:start func_L39_0050A5A0 */
/*
 * Checks for the two zero bytes that end an indefinite length encoding: returns 1 (and moves past
 * them) at the end marker, or when no bytes are left; returns 0 otherwise. Parameters: arg0 the
 * in/out pointer, arg1 the bytes left.
 */
s32 asn1_check_infinite_end(void **pp, s32 len) {
    void *temp_v1;

    if (len <= 0) {
        return 1;
    }
    if (len >= 2) {
        temp_v1 = *pp;
        if (((*(u8 *)temp_v1) == 0) && ((((D2iAsn1PrintablestringData *)temp_v1)->unk_01) == 0)) {
            *pp = temp_v1 + 2;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0050A5A0 */
