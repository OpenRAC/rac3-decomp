#include "common.h"

/* localdecomp:start func_L39_00508B48 */
typedef struct {
    s32 pad;
    void *out;
    void *extra;
} S_00508B48_Req;

extern u8 D_L39_0046F0A8[];
extern u8 D_L39_0046F0A0[];
extern u8 D_L39_0046F038[];
extern s32 func_L39_00508F08(void *, void *, s32 *, s32 *);
extern s32 func_L39_00509078(char *, void *);
extern void func_L39_004F74E8(void *, s32, s32);
extern s32 func_L39_0050F538(void *, s32, s32, s32, s32, void *);
extern s32 func_L39_0050D890(s32);
extern s32 func_L39_00508D40(void *, void *);

/* alg_load_named_key: Reads a key description (name, info and a key id) from the context's source, accepts it only when the name is one of two known names (error 0x21E otherwise), asks the key store for it with func_L39_0050F538 and registers the result as an entry of the context. Returns 0 or an error code.
 * Parameters: arg0 the context, arg1 the source. */
s32 func_L39_00508B48(void *ctx, s32 *src) {
    s32 out[3];
    s32 key[2];
    char name[16];
    s32 info[4];
    S_00508B48_Req request;
    s32 status;

    status = func_L39_00508F08(name, info, key, src);
    if (status != 0) {
        return status;
    }
    if (!func_L39_00509078(name, D_L39_0046F0A8) && !func_L39_00509078(name, D_L39_0046F0A0)) {
        return 0x21E;
    }
    func_L39_004F74E8(&request, 0, sizeof(request));
    request.out = &out[0];
    request.extra = &out[2];
    status = func_L39_0050D890(func_L39_0050F538(D_L39_0046F038, 0, key[0], key[1], 0, &request));
    if (status != 0) {
        return status;
    }
    return func_L39_00508D40(ctx, out);
}
/* localdecomp:end func_L39_00508B48 */

/* localdecomp:start func_L39_00508C28 */
typedef struct S_00508C28 { s32 a; u8 *b; u8 *c; } S_00508C28;
typedef struct S_00508C28_Buf { u8 *p; s32 n; } S_00508C28_Buf;
extern u8 D_L39_0046F0B0[];
extern u8 D_L39_0046F038[];
extern u8 D_L39_0046F0A8[];
extern u8 D_L39_0046F3F8[];
extern s32 func_L39_005084A8(void *, s32 **, char *);
extern void *func_L39_0050DA38(void *, s32, S_00508C28 *, void **);
extern s32 func_L39_00508FD0(void *, void *, void *, void **);
extern s32 func_L39_004F6130(void *, void *, s32);
extern void func_L39_004F7620(void *);

/* alg_make_key_entry: Builds a key entry from the cached entry D_L39_0046F0B0: allocates a pool record, runs the key store query for it (func_L39_0050DA38), formats the result through func_L39_00508FD0 and stores its size with func_L39_004F6130. Returns 0 or an error code; the temporary buffer is freed.
 * Parameters: arg0 receives the record, arg1 the context. */
s32 func_L39_00508C28(void **out_rec, void *ctx) {
    void *result[2];
    S_00508C28 d;
    S_00508C28_Buf buf;
    s32 status;
    void *rec;

    status = func_L39_005084A8(ctx, (s32 **)&buf.p, (char *)D_L39_0046F0B0);
    if (status != 0) {
        return status;
    }
    status = func_L39_004F6060(ctx, out_rec, 8);
    if (status != 0) {
        return status;
    }
    do {
        rec = *out_rec;
        result[0] = 0;
        func_L39_004F74E8(&d, 0, sizeof(d));
        d.b = buf.p;
        d.c = buf.p + 8;
        status = func_L39_0050D890((s32)func_L39_0050DA38(D_L39_0046F038, 0, &d, result));
        if (status != 0) break;
        status = func_L39_00508FD0(rec, D_L39_0046F0A8, D_L39_0046F3F8, result);
        if (status != 0) break;
        status = func_L39_004F6130(ctx, rec, ((s32 *)rec)[1]);
    } while (0);
    func_L39_004F7620(result[0]);
    return status;
}
/* localdecomp:end func_L39_00508C28 */

LINKER_REMNANT("asm/levels", func_L39_00508D38);

/* localdecomp:start func_L39_00508D40 */
extern s32 func_L39_004F6060(void *, void *, s32);
extern s32 func_L39_005155E8(s32, void *, void *, void *, s32, void *);
extern s32 func_L39_004F5EA0(void *, void *, s32);
extern u8 D_L39_0046F0B0[];

/* alg_make_key_digest: Allocates a 16-byte pool record, fills it from a block of data by func_L39_005155E8 (two output words) and adds it as the entry D_L39_0046F0B0 of the context. Returns 0 or an error code.
 * Parameters: a0 the context, a1 the data block. */
s32 func_L39_00508D40(void *ctx, void *data) {
    s32 s[4];
    void *t[2];
    s32 rec[4];
    s32 status;
    status = func_L39_004F6060(ctx, rec, 16);
    if (status == 0) {
        t[0] = &s[0];
        t[1] = &s[2];
        status = func_L39_005155E8(rec[0], data, s, t, 2, ctx);
        if (status == 0) {
            status = func_L39_004F5EA0(ctx, D_L39_0046F0B0, rec[0]);
        }
    }
    return status;
}
/* localdecomp:end func_L39_00508D40 */

/* localdecomp:start func_L39_00508DC0 */
extern char D_L39_0046F468[];
extern s32 func_L39_005084A8(void *, s32 **, char *);
extern s32 func_L39_004F6060(void *, void *, s32);
/* alg_copy_key_entry: Copies a 16-byte entry (four words) from the cached entry D_L39_0046F468 of the context into a new pool record.
 * Parameters: arg0 receives the new record, arg1 the context. Returns 0 or an error code. */
s32 func_L39_00508DC0(s32 **out, void *ctx) {
    s32 *from;
    s32 *to;
    s32 status;
    status = func_L39_005084A8(ctx, &from, D_L39_0046F468);
    if (status != 0) return status;
    status = func_L39_004F6060(ctx, out, 0x10);
    if (status != 0) return status;
    to = *out;
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    return status;
}
/* localdecomp:end func_L39_00508DC0 */
