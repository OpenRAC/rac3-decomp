#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0050F538 */
extern s32 asn1_decode_item(s32, s32, s32, s32, s32, void *, s32, void *);
extern void lib_free(void *);
/*
 * Runs asn1_decode_item on one template item without an input stream, frees the error name it may
 * have produced and, on success, stores the number of bytes used in used_len_out when that is
 * given. Parameters: item, user, input, input_len and slots are passed on to the decoder. Returns
 * 0 or the decoder error.
 */
s32 asn1_decode_value_simple(s32 item, s32 user, s32 input, s32 input_len, s32 *used_len_out, s32 slots) {
    s32 used_len;
    struct CryptoRecord *err_name;
    s32 status;
    err_name = 0;
    status = asn1_decode_item(item, user, input, input_len, 0, &used_len, slots, &err_name);
    if (err_name != 0) {
        lib_free(err_name);
    }
    if (status != 0) {
        return status;
    }
    if (used_len_out != 0) {
        *used_len_out = used_len;
    }
    return 0;
}
/* localdecomp:end func_L39_0050F538 */
