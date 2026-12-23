#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004D7740.c, which this file was cut from */
extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *crypto_get_globals(void);

/* localdecomp:start func_L39_004DD858 */
void ERR_put_error(s32, s32, s32, s32, s32);
void *crypto_get_globals(void);
/* dsa_method_size: Return the registered signature size for dsa or -1 if unavailable. */
s32 dsa_method_size(s32 dsa) {
    s32 (*fn)(s32) = *(s32 (**)(s32))((u8 *)crypto_get_globals() + 0x28);
    if (fn == 0) {
        ERR_put_error(0xA, 0x6B, 0xE, 0, 0);
        return -1;
    }
    return fn(dsa);
}
/* localdecomp:end func_L39_004DD858 */

/* localdecomp:start func_L39_004DD8B0 */
/* dsa_method_sign_setup: Dispatch signing preparation for dsa using ctx and outputs inverse and
 * r. Return method status or -1 if unavailable. */
s32 dsa_method_sign_setup(s32 dsa, s32 ctx, s32 inverse, s32 r) {
    s32 (*f)(s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32))((char *)crypto_get_globals() + 0x2C);

    if (f == 0) {
        ERR_put_error(0xA, 0x6A, 0xE, 0, 0);
        return -1;
    }
    return f(dsa, ctx, inverse, r);
}
/* localdecomp:end func_L39_004DD8B0 */

/* localdecomp:start func_L39_004DD938 */
/* dsa_method_sign: Sign the digest of the given type and length with dsa into signature and
 * sig_len. Return method status or -1 if unavailable. */
s32 dsa_method_sign(s32 type, s32 digest, s32 length, s32 signature, s32 sig_len, s32 dsa) {
    s32 (*f)(s32, s32, s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32, s32, s32))((char *)crypto_get_globals() + 0x30);

    if (f == 0) {
        ERR_put_error(0xA, 0x69, 0xE, 0, 0);
        return -1;
    }
    return f(type, digest, length, signature, sig_len, dsa);
}
/* localdecomp:end func_L39_004DD938 */

/* localdecomp:start func_L39_004DD9E0 */
/* dsa_method_verify: Check signature of sig_len bytes against the digest of the given type and
 * length using dsa. Return method status or -1 if unavailable. */
s32 dsa_method_verify(s32 type, s32 digest, s32 length, s32 signature, s32 sig_len, s32 dsa) {
    s32 (*f)(s32, s32, s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32, s32, s32))((char *)crypto_get_globals() + 0x34);

    if (f == 0) {
        ERR_put_error(0xA, 0x6C, 0xE, 0, 0);
        return -1;
    }
    return f(type, digest, length, signature, sig_len, dsa);
}
/* localdecomp:end func_L39_004DD9E0 */

/* localdecomp:start func_L39_004DDA88 */
/* dsa_free: Run the registered destructor on dsa if available. */
void dsa_free(void *dsa) {
    void (*fn)(void *) = *(void (**)(void *))((u8 *)crypto_get_globals() + 0x24);
    if (fn == 0) {
        ERR_put_error(0xA, 0x67, 0xE, 0, 0);
        return;
    }
    fn(dsa);
}
/* localdecomp:end func_L39_004DDA88 */

LINKER_REMNANT("asm/levels", func_L39_004DDAE0);

/* localdecomp:start func_L39_004DDAE8 */
extern s32 lib_state_init_defaults(void);
extern void lib_state_set_field_28(s32);
extern void lib_state_set_field_30(s32);
extern void lib_state_set_field_2C(s32);
extern void lib_state_set_field_34(s32);
extern void lib_state_set_field_38(s32);
extern s32 DSA_size(void *);
extern char *dsaparams_dup(char *);
extern void DSA_sign();
extern void dsa_sign_setup();
extern void DSA_verify();

/* dsa_register_default_methods: Install the DSA allocation, size, signing, verification and
 * release callbacks and return 1. */
s32 dsa_register_default_methods(void) {
    lib_state_init_defaults();
    lib_state_set_field_28((s32)DSA_size);
    lib_state_set_field_30((s32)DSA_sign);
    lib_state_set_field_2C((s32)dsa_sign_setup);
    lib_state_set_field_34((s32)DSA_verify);
    lib_state_set_field_38((s32)dsaparams_dup);
    return 1;
}
/* localdecomp:end func_L39_004DDAE8 */

/* localdecomp:start func_L39_004DDB48 */
extern s32 i2d_DSAparams();
extern char *d2i_DSAparams();
extern char *ASN1_dup(s32 (*i2d)(), char *(*d2i)(), char *x);

/* dsaparams_dup: Return an independent copy of the DSA parameters through an ASN.1 round trip,
 * or null. */
char *dsaparams_dup(char *dsa) {
    return ASN1_dup(i2d_DSAparams, d2i_DSAparams, dsa);
}
/* localdecomp:end func_L39_004DDB48 */

/* localdecomp:start func_L39_004DDB78 */
/* OpenSSL's DSA_size (crypto/dsa/dsa_lib.c) */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} Asn1Integer;

extern s32 BN_num_bits(void *);
extern s32 i2d_ASN1_INTEGER(void *, u8 **);
extern s32 ASN1_object_size(s32 constructed, s32 length, s32 tag);

/* DSA_size: Return the maximum DER signature size for dsa using two integers of the subgroup
 * order width. */
s32 DSA_size(void *dsa) {
    s32 size, bits;
    Asn1Integer integer;
    u8 bytes[4];

    bits = BN_num_bits(((void **)dsa)[4]);
    integer.length = (bits + 7) / 8;
    integer.data = bytes;
    integer.type = 2;
    bytes[0] = 0xFF;
    bits = i2d_ASN1_INTEGER(&integer, 0);
    bits += bits;
    size = ASN1_object_size(1, bits, 0x10);
    return size;
}
/* localdecomp:end func_L39_004DDB78 */

LINKER_REMNANT("asm/levels", func_L39_004DDBE8);

/* localdecomp:start func_L39_004DDBF0 */
extern char des_ede3_cbc_method[];

/* evp_des_ede3_cbc: Return the triple DES CBC cipher descriptor. */
void *evp_des_ede3_cbc(void) {
    return des_ede3_cbc_method;
}
/* localdecomp:end func_L39_004DDBF0 */

/* localdecomp:start func_L39_004DDC00 */
/* OpenSSL's des_ede3_init_key (crypto/evp/e_des3.c) */
typedef struct {
    u64 ks[0x180 / 8];
} DesKeySchedule;

typedef struct {
    DesKeySchedule ks1;
    DesKeySchedule ks2;
    DesKeySchedule ks3;
} DesEde3Key;

typedef struct {
    void *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 key_len;
    DesEde3Key *cipher_data;
} CTX_004DDC00;

typedef u8 DESCB_004DDC00[8];

extern void des_set_key(void *, void *);

/* des_ede3_init_key: Restore the CBC IV in ctx from iv or its saved value. With a key, prepare
 * two DES schedules and reuse the first for the third pass. */
void des_ede3_init_key(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    DESCB_004DDC00 *keys = (DESCB_004DDC00 *)key;
    DesEde3Key *schedules = ctx->cipher_data;

    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (keys != 0) {
        des_set_key(&keys[0], &schedules->ks1);
        des_set_key(&keys[1], &schedules->ks2);
        schedules->ks3 = schedules->ks1;
    }
}
/* localdecomp:end func_L39_004DDC00 */

/* localdecomp:start func_L39_004DDCB8 */
extern void des_set_key(void *, void *);

/* des_ede3_cbc_init: Restore the CBC IV in ctx and prepare all three DES schedules if key is
 * supplied. */
void des_ede3_cbc_init(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    DesEde3Key *schedules = ctx->cipher_data;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        des_set_key(key, &schedules->ks1);
        des_set_key(key + 8, &schedules->ks2);
        des_set_key(key + 0x10, &schedules->ks3);
    }
}
/* localdecomp:end func_L39_004DDCB8 */

/* localdecomp:start func_L39_004DDD40 */
extern void des_ede3_cbc_encrypt(u8 *in, u8 *out, long len, void *ks1, void *ks2, void *ks3, u8 *iv, s32 enc);

/* des_ede3_cbc_cipher: Process inl bytes from in to out with the three schedules, IV and
 * direction in ctx. */
void des_ede3_cbc_cipher(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    DesEde3Key *schedules = ctx->cipher_data;
    des_ede3_cbc_encrypt(in, out, inl, &schedules->ks1, &schedules->ks2, &schedules->ks3, ctx->iv, ctx->encrypt);
}
/* localdecomp:end func_L39_004DDD40 */

/* localdecomp:start func_L39_004DDD68 */
extern u8 des_cbc_method[];

/* evp_des_cbc: Return the single DES CBC cipher descriptor. */
void *evp_des_cbc(void) {
    return des_cbc_method;
}
/* localdecomp:end func_L39_004DDD68 */

/* localdecomp:start func_L39_004DDD78 */
extern void des_set_key(void *, void *);

/* des_cbc_init: Restore the saved IV in ctx, updating it from iv if supplied, and prepare the
 * optional DES key. */
void des_cbc_init(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    DesEde3Key *schedule = ctx->cipher_data;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        des_set_key(key, schedule);
    }
}
/* localdecomp:end func_L39_004DDD78 */

/* localdecomp:start func_L39_004DDDB8 */
extern void des_ncbc_encrypt(u8 *input, u8 *output, long length, void *schedule, u8 *ivec, s32 enc);

/* des_cbc_cipher: Process inl bytes from in to out with the DES schedule, IV and direction in
 * ctx. */
void des_cbc_cipher(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    des_ncbc_encrypt(in, out, inl, ctx->cipher_data, ctx->iv, ctx->encrypt);
}
/* localdecomp:end func_L39_004DDDB8 */

/* localdecomp:start func_L39_004DDDD8 */
extern char rc2_cbc_method[];

/* evp_rc2_cbc: Return the RC2 CBC cipher descriptor. */
void *evp_rc2_cbc(void) {
    return rc2_cbc_method;
}
/* localdecomp:end func_L39_004DDDD8 */

LINKER_REMNANT("asm/levels", func_L39_004DDDE8);

/* localdecomp:start func_L39_004DDDF8 */
extern long evp_cipher_ctx_effective_bits(u8 *object);
extern s32 evp_cipher_ctx_key_length(void *);
extern void RC2_set_key(void *key, s32 len, u8 *data, s32 bits);

/* rc2_cbc_init: Restore the CBC IV in ctx from iv or its saved value. Expand key using the
 * effective bit count or its full length. */
void rc2_cbc_init(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    u8 *schedule = (u8 *)ctx->cipher_data;
    long bits;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        bits = evp_cipher_ctx_effective_bits((u8 *)ctx);
        if (bits == 0) {
            bits = evp_cipher_ctx_key_length(ctx) * 8;
        }
        RC2_set_key(schedule, evp_cipher_ctx_key_length(ctx), key, bits);
    }
}
/* localdecomp:end func_L39_004DDDF8 */

/* localdecomp:start func_L39_004DDEC0 */
extern void rc2_cbc_encrypt(u8 *in, u8 *out, long length, void *schedule, u8 *iv, s32 enc);

/* rc2_cbc_cipher: Process inl bytes from in to out with the RC2 schedule, IV and direction in
 * ctx. */
void rc2_cbc_cipher(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    rc2_cbc_encrypt(in, out, inl, ctx->cipher_data, ctx->iv, ctx->encrypt);
}
/* localdecomp:end func_L39_004DDEC0 */

/* localdecomp:start func_L39_004DDEE0 */
extern char null_cipher_method[];

/* evp_enc_null: Return the pass-through cipher descriptor. */
void *evp_enc_null(void) {
    return null_cipher_method;
}
/* localdecomp:end func_L39_004DDEE0 */

/* localdecomp:start func_L39_004DDEF0 */
/* null_cipher_init: Clear the cipher data pointer and size in ctx for the pass-through method. */
void null_cipher_init(s32 *ctx) {
    ctx[0x78 / 4] = 0;
    ctx[0x74 / 4] = 0;
}
/* localdecomp:end func_L39_004DDEF0 */

/* localdecomp:start func_L39_004DDF00 */
extern void *mp_memcpy(void *, const void *, unsigned int);

/* null_cipher_copy: Copy inl bytes from in to out unless they already share storage. The method
 * needs no state from ctx. */
void null_cipher_copy(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    if (in != out) {
        mp_memcpy(out, in, inl);
    }
}
/* localdecomp:end func_L39_004DDF00 */

/* localdecomp:start func_L39_004DDF20 */
extern void *mp_memcpy(void *, const void *, unsigned int);
extern s32 evp_cipher_ctx_key_length(void *);
extern void rc4_set_key(void *key, s32 len, u8 *data);

/* rc4_init_key: Copy the optional key into the storage of ctx and initialize its RC4 state. */
void rc4_init_key(CTX_004DDC00 *ctx, u8 *key) {
    u8 *state = (u8 *)ctx->cipher_data;
    if (key != 0) {
        mp_memcpy(state, key, evp_cipher_ctx_key_length(ctx));
    }
    rc4_set_key(state + 0x10, evp_cipher_ctx_key_length(ctx), state);
}
/* localdecomp:end func_L39_004DDF20 */

/* localdecomp:start func_L39_004DDF90 */
extern void rc4_transform(void *key, u64 len, u8 *indata, u8 *outdata);

/* rc4_cipher: Apply the RC4 state of ctx to inl bytes from in and write out. */
void rc4_cipher(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    rc4_transform((u8 *)ctx->cipher_data + 0x10, inl, in, out);
}
/* localdecomp:end func_L39_004DDF90 */

/* localdecomp:start func_L39_004DDFB0 */
extern char rc4_method[];

/* evp_rc4: Return the RC4 cipher descriptor. */
void *evp_rc4(void) {
    return rc4_method;
}
/* localdecomp:end func_L39_004DDFB0 */

LINKER_REMNANT("asm/levels", func_L39_004DDFC0);

/* localdecomp:start func_L39_004DDFC8 */
/* OpenSSL's ERR_STATE_free (crypto/err/err.c) with err_clear_data inlined; no NULL check in this build */
typedef struct ErrStateFreeView_004DDFC8 {
    u64 pid;
    u64 err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrStateFreeView_004DDFC8;

extern void CRYPTO_free(void *);

/* ERR_STATE_free: Release owned strings in the thread error queue and free state. */
void ERR_STATE_free(s32 state) {
    ErrStateFreeView_004DDFC8 *queue = (ErrStateFreeView_004DDFC8 *)state;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (queue->err_data[i] != 0 && (queue->err_data_flags[i] & 1)) {
            CRYPTO_free(queue->err_data[i]);
            queue->err_data[i] = 0;
        }
        queue->err_data_flags[i] = 0;
    }
    CRYPTO_free(queue);
}
/* localdecomp:end func_L39_004DDFC8 */

/* localdecomp:start func_L39_004DE050 */
extern s32 crypto_lock();
extern void lh_free(void *);
extern char err_strings_lock_source[];

typedef struct {
    char _p0[0x4];
    void *strings;
} ErrFreeStringsView_004DE050;

/* err_free_strings: Free the shared error string table under the library lock and clear its
 * pointer. */
void err_free_strings(void) {
    ErrFreeStringsView_004DE050 *globals = (ErrFreeStringsView_004DE050 *)crypto_get_globals();

    crypto_lock(9, 1, err_strings_lock_source, 0x13E);
    if (globals->strings != 0) {
        lh_free(globals->strings);
        globals->strings = 0;
    }
    crypto_lock(10, 1, err_strings_lock_source, 0x14D);
}
/* localdecomp:end func_L39_004DE050 */

/* localdecomp:start func_L39_004DE0C8 */
/* The file declares `ERR_get_state` later as returning S_004DE150 * (the error-stack
   struct of `err_get_error_values`); forward-declare that tag so the two declarations agree. */
struct ErrState;
extern struct ErrState *ERR_get_state(void);

/* err_clear_error: Reset both ends of the current thread's error queue. */
void err_clear_error(void) {
    s32 *state = (s32 *)ERR_get_state();
    state[0x18C / 4] = 0;
    state[0x188 / 4] = 0;
}
/* localdecomp:end func_L39_004DE0C8 */

/* localdecomp:start func_L39_004DE0F0 */
extern u64 err_get_error_values(s32 inc, char **file, s32 *line, char **data, s32 *flags);

/* err_get_error: Remove and return the oldest queued error or zero if the queue is empty. */
u64 err_get_error(void) {
    return err_get_error_values(1, 0, 0, 0, 0);
}
/* localdecomp:end func_L39_004DE0F0 */

/* localdecomp:start func_L39_004DE120 */
extern u64 err_get_error_values(s32 inc, char **file, s32 *line, char **data, s32 *flags);

/* err_peek_error: Return the oldest queued error without consuming it, or zero if empty. */
u64 err_peek_error(void) {
    return err_get_error_values(0, 0, 0, 0, 0);
}
/* localdecomp:end func_L39_004DE120 */

/* localdecomp:start func_L39_004DE150 */
typedef struct ErrState {
    u64 pid;
    u64 err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrState;

extern ErrState *ERR_get_state(void);
extern char err_missing_file[];
extern char err_missing_data[];

/* err_get_error_values: Return the oldest error or zero. Optionally consume it and supply file,
 * line, data and flags to the caller. */
u64 err_get_error_values(s32 consume, char **file, s32 *line, char **data, s32 *flags) {
    ErrState *es;
    s32 slot;
    u64 code;

    es = ERR_get_state();

    if (es->bottom == es->top) {
        return 0;
    }
    /* The 16-slot ring advances before reading the oldest error. */
    slot = (es->bottom + 1) % 16;

    code = es->err_buffer[slot];
    if (consume) {
        es->bottom = slot;
        es->err_buffer[slot] = 0;
    }

    if ((file != 0) && (line != 0)) {
        if (es->err_file[slot] == 0) {
            *file = err_missing_file;
            *line = 0;
        } else {
            *file = es->err_file[slot];
            *line = es->err_line[slot];
        }
    }

    if (data != 0) {
        if (es->err_data[slot] == 0) {
            *data = err_missing_data;
            if (flags != 0) {
                *flags = 0;
            }
        } else {
            *data = es->err_data[slot];
            if (flags != 0) {
                *flags = es->err_data_flags[slot];
            }
        }
    }
    return code;
}
/* localdecomp:end func_L39_004DE150 */

/* localdecomp:start func_L39_004DE280 */
extern char err_remove_lock_source[];
extern void *crypto_get_globals(void);
extern s32 crypto_thread_id(void);
extern s32 crypto_lock(void);
extern s32 lh_delete(s32, void *);
extern void lh_free(void *);
extern void ERR_STATE_free(s32);

typedef struct {
    char _p0[0x8];
    s32 threads;
} ErrGlobals;
typedef struct {
    char _p0[0x30];
    long count;
} ErrThreadTable;
typedef struct {
    long thread_id;
    char _p8[0x188];
} ErrorState_004DE280;

/* err_remove_state: Remove and free the error state for thread_id or the current thread if zero.
 * Free an empty thread table. */
void err_remove_state(s32 thread_id) {
    ErrorState_004DE280 key;
    ErrGlobals *globals = (ErrGlobals *)crypto_get_globals();
    s32 state;

    if (globals->threads != 0) {
        if (thread_id == 0) {
            thread_id = crypto_thread_id();
        }
        key.thread_id = thread_id;
        ((void (*)(s32, s32, char *, s32))crypto_lock)(9, 1, err_remove_lock_source, 0x27C);
        state = lh_delete(globals->threads, &key);
        if (((ErrThreadTable *)globals->threads)->count == 0) {
            lh_free((ErrThreadTable *)globals->threads);
            globals->threads = 0;
        }
        ((void (*)(s32, s32, char *, s32))crypto_lock)(10, 1, err_remove_lock_source, 0x28E);
        if (state != 0) {
            ERR_STATE_free(state);
        }
    }
}
/* localdecomp:end func_L39_004DE280 */

/* localdecomp:start func_L39_004DE348 */
/* OpenSSL's ERR_add_error_data (crypto/err/err.c) */
typedef char *va_list_004DE348;
extern void *CRYPTO_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void CRYPTO_free(void *);
extern s32 mp_strlen(char *);
extern char *mp_strcat(char *, char *);
extern void err_set_file_line(char *, s32);

/* ERR_add_error_data: Join num string arguments and attach the resulting owned message to the
 * latest error. */
void ERR_add_error_data(s32 num, ...) {
    va_list_004DE348 args;
    s32 i, length, capacity;
    char *message, *grown, *part;

    capacity = 64;
    message = CRYPTO_malloc(capacity + 1);
    if (message == 0) {
        return;
    }
    message[0] = '\0';

    args = (char *)__builtin_next_arg(num)
           - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);

    length = 0;
    for (i = 0; i < num; i++) {
        args += 8;
        part = *(char **)(args - 8);
        if (part != 0) {
            length += mp_strlen(part);
            if (length > capacity) {
                grown = crypto_realloc(message, length + 20 + 1, capacity + 1);
                capacity = length + 20;
                if (grown == 0) {
                    CRYPTO_free(message);
                    return;
                }
                message = grown;
            }
            mp_strcat(message, part);
        }
    }
    err_set_file_line(message, 3);
}
/* localdecomp:end func_L39_004DE348 */

/* localdecomp:start func_L39_004DE458 */
/* OpenSSL's EVP_CIPHER_CTX reset: clears the context and (re)allocates cipher_data */
typedef struct {
    s32 nid;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
    void *init;
    void *do_cipher;
    void *cleanup;
    s32 ctx_size;
} EvpCipher;

typedef struct {
    EvpCipher *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 storage_size;
    void *cipher_data;
    s32 f7C;
    s32 key_override;
    s32 f84;
    s64 effective_bits;
} EvpCipherCtx;

extern void mp_memset(void *, s32, s32);
extern void CRYPTO_free(void *);
extern void *CRYPTO_malloc(s32);

/* evp_cipher_ctx_reset: Reset context to encryption mode, clear both IVs and prepare the method
 * storage. Return 1 or zero on allocation failure. */
s32 evp_cipher_ctx_reset(void *context) {
    EvpCipherCtx *ctx = context;

    ctx->encrypt = 1;
    ctx->buf_len = 0;
    mp_memset(ctx->oiv, 0, 32);
    mp_memset(ctx->iv, 0, 32);
    mp_memset(ctx->buf, 0, 32);
    ctx->num = 0;
    if (ctx->cipher != 0 && ctx->storage_size != ctx->cipher->ctx_size) {
        if (ctx->cipher_data != 0) {
            mp_memset(ctx->cipher_data, 0, ctx->storage_size);
            CRYPTO_free(ctx->cipher_data);
        }
        ctx->cipher_data = CRYPTO_malloc(ctx->cipher->ctx_size);
        if (ctx->cipher_data == 0) {
            ERR_put_error(6, 0x6C, 0x21, 0, 0);
            return 0;
        }
        ctx->storage_size = ctx->cipher->ctx_size;
    }
    if (ctx->cipher_data != 0) {
        mp_memset(ctx->cipher_data, 0, ctx->storage_size);
    }
    ctx->key_override = 0;
    ctx->effective_bits = 0;
    return 1;
}
/* localdecomp:end func_L39_004DE458 */

/* localdecomp:start func_L39_004DE550 */
extern s32 evp_cipher_ctx_reset(void *);
extern void CRYPTO_free(void *);
extern void *CRYPTO_malloc(s32);

/* evp_cipher_ctx_new: Return a fresh reset cipher context or null with an allocation error. */
void *evp_cipher_ctx_new(void) {
    void *storage = CRYPTO_malloc(0x90);
    s32 *ctx = storage;
    if (ctx != 0) {
        ctx[0] = 0; ctx[0x78 / 4] = 0; ctx[0x74 / 4] = 0; ctx[0x7C / 4] = 0; ctx[0x80 / 4] = 0; *(s64 *)&ctx[0x88 / 4] = 0;
        if (evp_cipher_ctx_reset(ctx) != 0) return ctx;
    }
    if (storage != 0) CRYPTO_free(storage);
    ERR_put_error(6, 0x6D, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DE550 */

/* localdecomp:start func_L39_004DE5D0 */
/* OpenSSL's EVP_EncryptInit (crypto/evp/evp_enc.c) */
typedef struct CipherContext_004DE5D0 CipherContext_004DE5D0;
typedef struct {
    s32 nid;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
    void (*init)(CipherContext_004DE5D0 *, u8 *, u8 *, s32);
} CipherMethod_004DE5D0;
struct CipherContext_004DE5D0 {
    CipherMethod_004DE5D0 *cipher;
    s32 encrypt;
    s32 buf_len;
};

extern s32 evp_ctx_set_cipher(void *, void *);

/* EVP_EncryptInit: Select cipher for encryption in ctx, apply key and iv and return
 * initialization status. */
s32 EVP_EncryptInit(CipherContext_004DE5D0 *ctx, CipherMethod_004DE5D0 *cipher, u8 *key, u8 *iv) {
    s32 status;
    s32 direction = 1;
    if (cipher != 0 && evp_ctx_set_cipher(ctx, cipher) == 0) {
        status = 0;
    } else {
        ctx->cipher->init(ctx, key, iv, direction);
        status = 1;
        ctx->encrypt = direction;
        ctx->buf_len = 0;
    }
    return status;
}
/* localdecomp:end func_L39_004DE5D0 */

/* localdecomp:start func_L39_004DE650 */
/* OpenSSL's EVP_DecryptInit (crypto/evp/evp_enc.c) */
typedef struct CipherContext_004DE650 CipherContext_004DE650;
typedef struct {
    s32 nid;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
    s32 (*init)(CipherContext_004DE650 *, u8 *, u8 *, s32);
} CipherMethod_004DE650;
struct CipherContext_004DE650 {
    CipherMethod_004DE650 *cipher;
    s32 encrypt;
    s32 buf_len;
};

extern s32 evp_ctx_set_cipher(void *, void *);

/* EVP_DecryptInit: Select cipher for decryption in ctx, apply key and iv and return
 * initialization status. */
s32 EVP_DecryptInit(CipherContext_004DE650 *ctx, CipherMethod_004DE650 *cipher, u8 *key, u8 *iv) {
    s32 status;
    if (cipher != 0 && evp_ctx_set_cipher(ctx, cipher) == 0) {
        status = 0;
    } else {
        ctx->cipher->init(ctx, key, iv, 0);
        status = 1;
        ctx->encrypt = 0;
        ctx->buf_len = 0;
    }
    return status;
}
/* localdecomp:end func_L39_004DE650 */

/* localdecomp:start func_L39_004DE6D0 */
extern void *mp_memcpy(void *, const void *, unsigned int);

typedef struct CipherContext_004DE6D0 CipherContext_004DE6D0;
typedef struct {
    s32 nid;
    s32 block_size;
    char _p8[0x14 - 0x8];
    void (*process)(CipherContext_004DE6D0 *, s32, u8 *, s32);
} CipherMethod_004DE6D0;
struct CipherContext_004DE6D0 {
    CipherMethod_004DE6D0 *method;
    s32 encrypt;
    s32 pending;
    char _pC[0x4C - 0xC];
    u8 buffer[32];
};

/* evp_cipher_update: Process complete blocks from len bytes at in into out. Set out_len and save
 * the remaining bytes in ctx for the next call. */
void evp_cipher_update(CipherContext_004DE6D0 *ctx, s32 out, s32 *out_len, u8 *in, s32 len) {
    s32 pending, needed, block_size;

    pending = ctx->pending;
    block_size = ctx->method->block_size;
    *out_len = 0;
    if ((len == 0) && (pending != block_size)) {
        return;
    }
    /* Complete the saved partial block before processing the new input directly. */
    if (pending != 0) {
        if (pending + len < block_size) {
            mp_memcpy((u8 *)(pending + (s32)ctx) + 0x4C, in, len);
            ctx->pending += len;
            return;
        } else {
            needed = block_size - pending;
            if (needed != 0) {
                mp_memcpy((u8 *)(pending + (s32)ctx) + 0x4C, in, needed);
            }
            ctx->method->process(ctx, out, ctx->buffer, block_size);
            len -= needed;
            in += needed;
            out += block_size;
            *out_len += block_size;
        }
    }
    pending = len % block_size;
    len -= pending;
    if (len > 0) {
        ctx->method->process(ctx, out, in, len);
        *out_len += len;
    }
    if (pending != 0) {
        mp_memcpy(ctx->buffer, &(in[len]), pending);
    }
    ctx->pending = pending;
}
/* localdecomp:end func_L39_004DE6D0 */

/* localdecomp:start func_L39_004DE828 */
typedef struct EvpCipherCtxFreeView_004DE828 {
    char _p0[0x78];
    void *storage;
} EvpCipherCtxFreeView_004DE828;

extern void evp_cipher_ctx_cleanup(void *);
extern void CRYPTO_free(void *);

/* evp_cipher_ctx_free: Clean up the cipher context and free its allocation. */
void evp_cipher_ctx_free(void *context) {
    EvpCipherCtxFreeView_004DE828 *p = context;

    evp_cipher_ctx_cleanup(p);
    if (p->storage != 0) {
        CRYPTO_free(p->storage);
    }
    CRYPTO_free(p);
}
/* localdecomp:end func_L39_004DE828 */

/* localdecomp:start func_L39_004DE868 */
extern void mp_memset(void *, s32, s32);
extern void CRYPTO_free(void *);

typedef struct CipherContext_004DE868 CipherContext_004DE868;
typedef struct {
    char _p0[0x18];
    void (*cleanup)(CipherContext_004DE868 *);
} CipherMethod_004DE868;
struct CipherContext_004DE868 {
    CipherMethod_004DE868 *method;
    char _p4[0x74 - 0x4];
    s32 storage_size;
    void *storage;
    char _p7C[0x90 - 0x7C];
};

/* evp_cipher_ctx_cleanup: Call the selected cleanup hook, wipe and free private storage and
 * clear context. */
void evp_cipher_ctx_cleanup(void *context) {
    CipherContext_004DE868 *ctx = context;

    if (ctx->method != 0 && ctx->method->cleanup != 0) {
        ctx->method->cleanup(ctx);
    }
    if (ctx->storage != 0) {
        mp_memset(ctx->storage, 0, ctx->storage_size);
        CRYPTO_free(ctx->storage);
        ctx->storage = 0;
        ctx->storage_size = 0;
    }
    mp_memset(ctx, 0, sizeof(CipherContext_004DE868));
}
/* localdecomp:end func_L39_004DE868 */
