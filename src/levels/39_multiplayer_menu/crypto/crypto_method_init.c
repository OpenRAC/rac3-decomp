#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E2DD0 */
typedef struct MethodContext_004E2DD0 MethodContext_004E2DD0;
typedef struct CryptoMethodInitTable {
    s32 (*init)(MethodContext_004E2DD0 *arg0, s32 arg1, s32 arg2, s32 arg3);
} CryptoMethodInitTable;
struct MethodContext_004E2DD0 {
    CryptoMethodInitTable *method;
};

/* from rac4-decomp's func_L00_0051EBD0, renamed */
/* crypto_method_init: Bind method to ctx and return the initialization result for params,
 * options and user_data. */
s32 crypto_method_init(MethodContext_004E2DD0 *ctx, CryptoMethodInitTable *method, s32 params, s32 options, s32 user_data) {
    ctx->method = method;
    return method->init(ctx, params, options, user_data);
}
/* localdecomp:end func_L39_004E2DD0 */

/* localdecomp:start func_L39_004E2E00 */
typedef struct MethodContext_004E2E00 MethodContext_004E2E00;
typedef struct KeyMethod_004E2E00 {
    char _p0[0xC];
    s32 (*transform)(MethodContext_004E2E00 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
} KeyMethod_004E2E00;
struct MethodContext_004E2E00 {
    KeyMethod_004E2E00 *method;
};

/* from rac4-decomp's func_L00_0051EC00 */
/* crypto_method_private_encrypt: Invoke mode 1 with length bytes of input and options. Return
 * method status and report the result in out and out_len within capacity. */
s32 crypto_method_private_encrypt(MethodContext_004E2E00 *ctx, s32 out, s32 out_len, s32 capacity, s32 input, s32 length, s32 options) {
    return ctx->method->transform(ctx, 1, out, out_len, capacity, input, length, options);
}
/* localdecomp:end func_L39_004E2E00 */

/* localdecomp:start func_L39_004E2E50 */
typedef struct MethodContext_004E2E50 MethodContext_004E2E50;
typedef struct KeyMethod_004E2E50 {
    char _p0[0xC];
    s32 (*transform)(MethodContext_004E2E50 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
} KeyMethod_004E2E50;
struct MethodContext_004E2E50 {
    KeyMethod_004E2E50 *method;
};

/* from rac4-decomp's func_L00_0051EC00 */
/* crypto_method_public_decrypt: Invoke mode 4 with length bytes of input and options. Return
 * method status and report the result in out and out_len within capacity. */
s32 crypto_method_public_decrypt(MethodContext_004E2E50 *ctx, s32 out, s32 out_len, s32 capacity, s32 input, s32 length, s32 options) {
    return ctx->method->transform(ctx, 4, out, out_len, capacity, input, length, options);
}
/* localdecomp:end func_L39_004E2E50 */

/* localdecomp:start func_L39_004E2EA0 */
typedef struct CryptoKeyMethod {
    void *init;
    void *cleanup;
    void *generate;
    s32 (*transform)(void *, s32, s32, s32, s32, s32, s32, s32);
} CryptoKeyMethod;
typedef struct CryptoMethodContext {
    CryptoKeyMethod *vt;
} CryptoMethodContext;

/* crypto_method_public_encrypt: Invoke mode 3 with length bytes of input and options. Return
 * method status and report the result in out and out_len within capacity. */
s32 crypto_method_public_encrypt(CryptoMethodContext *ctx, s32 out, s32 out_len, s32 capacity, s32 input, s32 length, s32 options) {
    return ctx->vt->transform(ctx, 3, out, out_len, capacity, input, length, options);
}
/* localdecomp:end func_L39_004E2EA0 */

/* localdecomp:start func_L39_004E2EF0 */
typedef struct KeyMethod_004E2EF0 {
    void *init;
    void *cleanup;
    void *generate;
    s32 (*transform)(void *, s32, s32, s32, s32, s32, s32, s32);
} KeyMethod_004E2EF0;
typedef struct MethodContext_004E2EF0 {
    KeyMethod_004E2EF0 *vt;
} MethodContext_004E2EF0;

/* crypto_method_private_decrypt: Invoke mode 2 with length bytes of input and options. Return
 * method status and report the result in out and out_len within capacity. */
s32 crypto_method_private_decrypt(MethodContext_004E2EF0 *ctx, s32 out, s32 out_len, s32 capacity, s32 input, s32 length, s32 options) {
    return ctx->vt->transform(ctx, 2, out, out_len, capacity, input, length, options);
}
/* localdecomp:end func_L39_004E2EF0 */

/* localdecomp:start func_L39_004E2F40 */
typedef struct MethodContext_004E2F40 MethodContext_004E2F40;
typedef struct KeyMethod_004E2F40 {
    char _p0[0x8];
    void (*generate)(MethodContext_004E2F40 *arg0, s32 arg1, s32 arg2, s32 arg3);
} KeyMethod_004E2F40;
struct MethodContext_004E2F40 {
    KeyMethod_004E2F40 *method;
};

/* from rac4-decomp's func_L00_0051ED40 */
/* crypto_method_generate_key: Dispatch key generation command 5 on ctx with the caller's mode
 * flags. */
void crypto_method_generate_key(MethodContext_004E2F40 *ctx, s32 mode) {
    ctx->method->generate(ctx, 5, 0, mode);
}
/* localdecomp:end func_L39_004E2F40 */

/* localdecomp:start func_L39_004E2F70 */
typedef struct KeyMethod_004E2F70 {
    void *init;
    void *cleanup;
    void *generate;
    s32 (*transform)(void *, s32, s32, s32, s32, s32, s32, s32);
} KeyMethod_004E2F70;
typedef struct MethodContext_004E2F70 {
    KeyMethod_004E2F70 *vt;
} MethodContext_004E2F70;

/* crypto_method_agree: Invoke agreement mode 6 with peer_len bytes at peer and options. Return
 * method status with the result in out and out_len within capacity. */
s32 crypto_method_agree(MethodContext_004E2F70 *ctx, s32 out, s32 out_len, s32 capacity, s32 peer, s32 peer_len, s32 options) {
    return ctx->vt->transform(ctx, 6, out, out_len, capacity, peer, peer_len, options);
}
/* localdecomp:end func_L39_004E2F70 */

/* localdecomp:start func_L39_004E2FC0 */
typedef struct MethodContext_004E2FC0 MethodContext_004E2FC0;
typedef struct KeyMethod_004E2FC0 {
    char _p0[0x10];
    s32 (*export_public)(MethodContext_004E2FC0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
} KeyMethod_004E2FC0;
struct MethodContext_004E2FC0 {
    KeyMethod_004E2FC0 *method;
};

/* crypto_method_export_public: Send command 8 to ctx to export its public value to out with
 * capacity and options. Return method status and report out_len. */
s32 crypto_method_export_public(MethodContext_004E2FC0 *ctx, s32 out, s32 out_len, s32 capacity, s32 options) {
    return ctx->method->export_public(ctx, 8, out, out_len, capacity, options);
}
/* localdecomp:end func_L39_004E2FC0 */

/* localdecomp:start func_L39_004E3000 */
/* crypto_method_get_param: Request parameter id from ctx into record with query command 0x101. */
void crypto_method_get_param(void *ctx, s32 record, s32 id) {
    ((void (*)(void *, s32, s32, s32))(*(s32 *)(*(s32 *)ctx + 0x18)))(ctx, 0x101, id, record);
}
/* localdecomp:end func_L39_004E3000 */

/* localdecomp:start func_L39_004E3028 */
typedef struct MethodContext_004E3028 MethodContext_004E3028;
typedef struct KeyMethod_004E3028 {
    char _p0[0x18];
    void (*query)(MethodContext_004E3028 *arg0);
} KeyMethod_004E3028;
struct MethodContext_004E3028 {
    KeyMethod_004E3028 *method;
};

/* from rac4-decomp's func_L00_0051EE28 */
/* crypto_method_query: Call the query slot of ctx. Callers supply additional arguments for
 * requests such as size query 0x103. */
void crypto_method_query(MethodContext_004E3028 *ctx) {
    ctx->method->query(ctx);
}
/* localdecomp:end func_L39_004E3028 */

/* localdecomp:start func_L39_004E3050 */
extern s32 rsa_builtin_dispatch[];

/* rsa_builtin_method: Return the RSA method descriptor bound by the operation initializers. */
void *rsa_builtin_method(void) {
    return rsa_builtin_dispatch;
}
/* localdecomp:end func_L39_004E3050 */
