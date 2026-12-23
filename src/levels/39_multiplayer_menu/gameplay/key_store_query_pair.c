#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00508F08 */
typedef struct {
    s32 a;
    s32 b;
    s32 err;
} KeyStoreQueryResult;

typedef struct {
    s32 pad;
    s32 arg0;
    s32 arg1;
    KeyStoreQueryResult *out;
} KeyStoreQueryRequest;

extern u8 public_key_info_template[];
extern void mem_set_checked(void *, s32, s32);
extern s32 asn1_decode_value_simple(void *, s32, s32, s32, s32, void *);
extern s32 codec_error_to_public(s32);

/* key_store_query_pair: Asks the key store (`asn1_decode_value_simple` with `public_key_info_template`) for a record and returns two of its words. Returns 0, or 0x20C when the record reports an error, or the store's error.
 * Parameters: arg0 and arg1 two request words, arg2 receives two output words, arg3 the two-word key. */
s32 key_store_query_pair(s32 arg0, s32 arg1, s32 *out_pair, s32 *key_pair) {
    KeyStoreQueryResult out;
    KeyStoreQueryRequest req;
    s32 ret;

    mem_set_checked(&req, 0, sizeof(req));
    req.arg0 = arg0;
    req.arg1 = arg1;
    req.out = &out;
    ret = codec_error_to_public(asn1_decode_value_simple(public_key_info_template, 0, key_pair[0], key_pair[1], 0, &req));
    if (ret != 0) {
        return ret;
    }
    if (out.err != 0) {
        return 0x20C;
    }
    out_pair[0] = out.a;
    out_pair[1] = out.b;
    return 0;
}
/* localdecomp:end func_L39_00508F08 */
