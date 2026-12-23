#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00508B48 */
typedef struct {
    s32 pad;
    void *out;
    void *extra;
} S_00508B48_Req;

extern u8 rsa_encryption_oid[];
extern u8 rsa_x500_oid[];
extern u8 rsa_public_key_template[];
extern s32 key_store_query_pair(void *, void *, s32 *, s32 *);
extern s32 bytes_equal_len_prefixed(char *, void *);
extern void mem_set_checked(void *, s32, s32);
extern s32 asn1_decode_value_simple(void *, s32, s32, s32, s32, void *);
extern s32 codec_error_to_public(s32);
extern s32 alg_make_key_digest(void *, void *);

/* alg_load_named_key: Reads a key description (name, info and a key id) from the context's source, accepts it only when the name is one of two known names (error 0x21E otherwise), asks the key store for it with `asn1_decode_value_simple` and registers the result as an entry of the context. Returns 0 or an error code.
 * Parameters: arg0 the context, arg1 the source. */
s32 alg_load_named_key(void *ctx, s32 *src) {
    s32 out[3];
    s32 key[2];
    char name[16];
    s32 info[4];
    S_00508B48_Req request;
    s32 status;

    status = key_store_query_pair(name, info, key, src);
    if (status != 0) {
        return status;
    }
    if (!bytes_equal_len_prefixed(name, rsa_encryption_oid) && !bytes_equal_len_prefixed(name, rsa_x500_oid)) {
        return 0x21E;
    }
    mem_set_checked(&request, 0, sizeof(request));
    request.out = &out[0];
    request.extra = &out[2];
    status = codec_error_to_public(asn1_decode_value_simple(rsa_public_key_template, 0, key[0], key[1], 0, &request));
    if (status != 0) {
        return status;
    }
    return alg_make_key_digest(ctx, out);
}
/* localdecomp:end func_L39_00508B48 */

/* localdecomp:start func_L39_00508C28 */
typedef struct RsaPublicKeySlots { s32 a; u8 *b; u8 *c; } RsaPublicKeySlots;
typedef struct S_00508C28_Buf { u8 *p; s32 n; } S_00508C28_Buf;
extern u8 rsa_public_key_id[];
extern u8 rsa_public_key_template[];
extern u8 rsa_encryption_oid[];
extern u8 asn1_null_parameters[];
extern s32 alg_fetch_or_make_entry(void *, s32 **, char *);
extern void *codec_run_with_output_sink(void *, s32, RsaPublicKeySlots *, void **);
extern s32 key_store_update(void *, void *, void *, void **);
extern s32 pool_track_or_free(void *, void *, s32);
extern void lib_free(void *);

/* alg_make_key_entry: Builds a key entry from the cached entry `rsa_public_key_id`: allocates a pool record, runs the key store query for it (`codec_run_with_output_sink`), formats the result through `key_store_update` and stores its size with `pool_track_or_free`. Returns 0 or an error code; the temporary buffer is freed.
 * Parameters: arg0 receives the record, arg1 the context. */
s32 alg_make_key_entry(void **out_rec, void *ctx) {
    void *result[2];
    RsaPublicKeySlots d;
    S_00508C28_Buf buf;
    s32 status;
    void *rec;

    status = alg_fetch_or_make_entry(ctx, (s32 **)&buf.p, (char *)rsa_public_key_id);
    if (status != 0) {
        return status;
    }
    status = pool_alloc(ctx, out_rec, 8);
    if (status != 0) {
        return status;
    }
    do {
        rec = *out_rec;
        result[0] = 0;
        mem_set_checked(&d, 0, sizeof(d));
        d.b = buf.p;
        d.c = buf.p + 8;
        status = codec_error_to_public((s32)codec_run_with_output_sink(rsa_public_key_template, 0, &d, result));
        if (status != 0) break;
        status = key_store_update(rec, rsa_encryption_oid, asn1_null_parameters, result);
        if (status != 0) break;
        status = pool_track_or_free(ctx, rec, ((s32 *)rec)[1]);
    } while (0);
    lib_free(result[0]);
    return status;
}
/* localdecomp:end func_L39_00508C28 */

LINKER_REMNANT("asm/levels", func_L39_00508D38);

/* localdecomp:start func_L39_00508D40 */
extern s32 pool_alloc(void *, void *, s32);
extern s32 key_fields_copy_trimmed(s32, void *, void *, void *, s32, void *);
extern s32 entry_list_append(void *, void *, s32);
extern u8 rsa_public_key_id[];

/* alg_make_key_digest: Allocates a 16-byte pool record, fills it from a block of data by `key_fields_copy_trimmed` (two output words) and adds it as the entry `rsa_public_key_id` of the context. Returns 0 or an error code.
 * Parameters: a0 the context, a1 the data block. */
s32 alg_make_key_digest(void *ctx, void *data) {
    s32 s[4];
    void *t[2];
    s32 rec[4];
    s32 status;
    status = pool_alloc(ctx, rec, 16);
    if (status == 0) {
        t[0] = &s[0];
        t[1] = &s[2];
        status = key_fields_copy_trimmed(rec[0], data, s, t, 2, ctx);
        if (status == 0) {
            status = entry_list_append(ctx, rsa_public_key_id, rec[0]);
        }
    }
    return status;
}
/* localdecomp:end func_L39_00508D40 */

/* localdecomp:start func_L39_00508DC0 */
extern char rsa_private_key_id[];
extern s32 alg_fetch_or_make_entry(void *, s32 **, char *);
extern s32 pool_alloc(void *, void *, s32);
/* alg_copy_key_entry: Copies a 16-byte entry (four words) from the cached entry `rsa_private_key_id` of the context into a new pool record.
 * Parameters: arg0 receives the new record, arg1 the context. Returns 0 or an error code. */
s32 alg_copy_key_entry(s32 **out, void *ctx) {
    s32 *from;
    s32 *to;
    s32 status;
    status = alg_fetch_or_make_entry(ctx, &from, rsa_private_key_id);
    if (status != 0) return status;
    status = pool_alloc(ctx, out, 0x10);
    if (status != 0) return status;
    to = *out;
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    return status;
}
/* localdecomp:end func_L39_00508DC0 */
