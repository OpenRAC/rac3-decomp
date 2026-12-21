#include "common.h"

/* declared by functions of L39_004D7740.c, which this file was cut from */
extern void func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *func_L39_004DBA08(void);

/* localdecomp:start func_L39_004DD858 */
void func_L39_004BC6C8(s32, s32, s32, s32, s32);
void *func_L39_004DBA08(void);
/* dsa_method_size: Return the registered signature size for dsa or -1 if unavailable. */
s32 func_L39_004DD858(s32 dsa) {
    s32 (*fn)(s32) = *(s32 (**)(s32))((u8 *)func_L39_004DBA08() + 0x28);
    if (fn == 0) {
        func_L39_004BC6C8(0xA, 0x6B, 0xE, 0, 0);
        return -1;
    }
    return fn(dsa);
}
/* localdecomp:end func_L39_004DD858 */

/* localdecomp:start func_L39_004DD8B0 */
/* dsa_method_sign_setup: Dispatch signing preparation for dsa using ctx and outputs inverse and
 * r. Return method status or -1 if unavailable. */
s32 func_L39_004DD8B0(s32 dsa, s32 ctx, s32 inverse, s32 r) {
    s32 (*f)(s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32))((char *)func_L39_004DBA08() + 0x2C);

    if (f == 0) {
        func_L39_004BC6C8(0xA, 0x6A, 0xE, 0, 0);
        return -1;
    }
    return f(dsa, ctx, inverse, r);
}
/* localdecomp:end func_L39_004DD8B0 */

/* localdecomp:start func_L39_004DD938 */
/* dsa_method_sign: Sign the digest of the given type and length with dsa into signature and
 * sig_len. Return method status or -1 if unavailable. */
s32 func_L39_004DD938(s32 type, s32 digest, s32 length, s32 signature, s32 sig_len, s32 dsa) {
    s32 (*f)(s32, s32, s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32, s32, s32))((char *)func_L39_004DBA08() + 0x30);

    if (f == 0) {
        func_L39_004BC6C8(0xA, 0x69, 0xE, 0, 0);
        return -1;
    }
    return f(type, digest, length, signature, sig_len, dsa);
}
/* localdecomp:end func_L39_004DD938 */

/* localdecomp:start func_L39_004DD9E0 */
/* dsa_method_verify: Check signature of sig_len bytes against the digest of the given type and
 * length using dsa. Return method status or -1 if unavailable. */
s32 func_L39_004DD9E0(s32 type, s32 digest, s32 length, s32 signature, s32 sig_len, s32 dsa) {
    s32 (*f)(s32, s32, s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32, s32, s32))((char *)func_L39_004DBA08() + 0x34);

    if (f == 0) {
        func_L39_004BC6C8(0xA, 0x6C, 0xE, 0, 0);
        return -1;
    }
    return f(type, digest, length, signature, sig_len, dsa);
}
/* localdecomp:end func_L39_004DD9E0 */

/* localdecomp:start func_L39_004DDA88 */
/* dsa_free: Run the registered destructor on dsa if available. */
void func_L39_004DDA88(void *dsa) {
    void (*fn)(void *) = *(void (**)(void *))((u8 *)func_L39_004DBA08() + 0x24);
    if (fn == 0) {
        func_L39_004BC6C8(0xA, 0x67, 0xE, 0, 0);
        return;
    }
    fn(dsa);
}
/* localdecomp:end func_L39_004DDA88 */

LINKER_REMNANT("asm/levels", func_L39_004DDAE0);

/* localdecomp:start func_L39_004DDAE8 */
extern s32 func_L39_00504410(void);
extern void func_L39_00504460(s32);
extern void func_L39_00504488(s32);
extern void func_L39_005044B0(s32);
extern void func_L39_005044D8(s32);
extern void func_L39_00504500(s32);
extern s32 func_L39_004DDB78(void *);
extern char *func_L39_004DDB48(char *);
extern void func_L39_004EE670();
extern void func_L39_004EE958();
extern void func_L39_004ED228();

/* dsa_register_default_methods: Install the DSA allocation, size, signing, verification and
 * release callbacks and return 1. */
s32 func_L39_004DDAE8(void) {
    func_L39_00504410();
    func_L39_00504460((s32)func_L39_004DDB78);
    func_L39_00504488((s32)func_L39_004EE670);
    func_L39_005044B0((s32)func_L39_004EE958);
    func_L39_005044D8((s32)func_L39_004ED228);
    func_L39_00504500((s32)func_L39_004DDB48);
    return 1;
}
/* localdecomp:end func_L39_004DDAE8 */

/* localdecomp:start func_L39_004DDB48 */
extern s32 func_L39_004DF4A8();
extern char *func_L39_005013E0();
extern char *func_L39_004F9278(s32 (*i2d)(), char *(*d2i)(), char *x);

/* dsaparams_dup: Return an independent copy of the DSA parameters through an ASN.1 round trip,
 * or null. */
char *func_L39_004DDB48(char *dsa) {
    return func_L39_004F9278(func_L39_004DF4A8, func_L39_005013E0, dsa);
}
/* localdecomp:end func_L39_004DDB48 */

/* localdecomp:start func_L39_004DDB78 */
/* OpenSSL's DSA_size (crypto/dsa/dsa_lib.c) */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} ASN1I_004DDB78;

extern s32 func_L39_004FC158(void *);
extern s32 func_L39_004F9340(void *, u8 **);
extern s32 func_L39_004FA1A0(s32 constructed, s32 length, s32 tag);

/* DSA_size: Return the maximum DER signature size for dsa using two integers of the subgroup
 * order width. */
s32 func_L39_004DDB78(void *dsa) {
    s32 size, bits;
    ASN1I_004DDB78 integer;
    u8 bytes[4];

    bits = func_L39_004FC158(((void **)dsa)[4]);
    integer.length = (bits + 7) / 8;
    integer.data = bytes;
    integer.type = 2;
    bytes[0] = 0xFF;
    bits = func_L39_004F9340(&integer, 0);
    bits += bits;
    size = func_L39_004FA1A0(1, bits, 0x10);
    return size;
}
/* localdecomp:end func_L39_004DDB78 */

LINKER_REMNANT("asm/levels", func_L39_004DDBE8);

/* localdecomp:start func_L39_004DDBF0 */
extern char D_L39_0046B670[];

/* evp_des_ede3_cbc: Return the triple DES CBC cipher descriptor. */
void *func_L39_004DDBF0(void) {
    return D_L39_0046B670;
}
/* localdecomp:end func_L39_004DDBF0 */

/* localdecomp:start func_L39_004DDC00 */
/* OpenSSL's des_ede3_init_key (crypto/evp/e_des3.c) */
typedef struct {
    u64 ks[0x180 / 8];
} KS_004DDC00;

typedef struct {
    KS_004DDC00 ks1;
    KS_004DDC00 ks2;
    KS_004DDC00 ks3;
} EDE_004DDC00;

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
    EDE_004DDC00 *cipher_data;
} CTX_004DDC00;

typedef u8 DESCB_004DDC00[8];

extern void func_L39_004ECE38(void *, void *);

/* des_ede3_init_key: Restore the CBC IV in ctx from iv or its saved value. With a key, prepare
 * two DES schedules and reuse the first for the third pass. */
void func_L39_004DDC00(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    DESCB_004DDC00 *keys = (DESCB_004DDC00 *)key;
    EDE_004DDC00 *schedules = ctx->cipher_data;

    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (keys != 0) {
        func_L39_004ECE38(&keys[0], &schedules->ks1);
        func_L39_004ECE38(&keys[1], &schedules->ks2);
        schedules->ks3 = schedules->ks1;
    }
}
/* localdecomp:end func_L39_004DDC00 */

/* localdecomp:start func_L39_004DDCB8 */
extern void func_L39_004ECE38(void *, void *);

/* des_ede3_cbc_init: Restore the CBC IV in ctx and prepare all three DES schedules if key is
 * supplied. */
void func_L39_004DDCB8(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    EDE_004DDC00 *schedules = ctx->cipher_data;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        func_L39_004ECE38(key, &schedules->ks1);
        func_L39_004ECE38(key + 8, &schedules->ks2);
        func_L39_004ECE38(key + 0x10, &schedules->ks3);
    }
}
/* localdecomp:end func_L39_004DDCB8 */

/* localdecomp:start func_L39_004DDD40 */
extern void func_L39_00503B20(u8 *in, u8 *out, long len, void *ks1, void *ks2, void *ks3, u8 *iv, s32 enc);

/* des_ede3_cbc_cipher: Process inl bytes from in to out with the three schedules, IV and
 * direction in ctx. */
void func_L39_004DDD40(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    EDE_004DDC00 *schedules = ctx->cipher_data;
    func_L39_00503B20(in, out, inl, &schedules->ks1, &schedules->ks2, &schedules->ks3, ctx->iv, ctx->encrypt);
}
/* localdecomp:end func_L39_004DDD40 */

/* localdecomp:start func_L39_004DDD68 */
extern u8 D_L39_0046B6A0[];

/* evp_des_cbc: Return the single DES CBC cipher descriptor. */
void *func_L39_004DDD68(void) {
    return D_L39_0046B6A0;
}
/* localdecomp:end func_L39_004DDD68 */

/* localdecomp:start func_L39_004DDD78 */
extern void func_L39_004ECE38(void *, void *);

/* des_cbc_init: Restore the saved IV in ctx, updating it from iv if supplied, and prepare the
 * optional DES key. */
void func_L39_004DDD78(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    EDE_004DDC00 *schedule = ctx->cipher_data;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        func_L39_004ECE38(key, schedule);
    }
}
/* localdecomp:end func_L39_004DDD78 */

/* localdecomp:start func_L39_004DDDB8 */
extern void func_L39_00503360(u8 *input, u8 *output, long length, void *schedule, u8 *ivec, s32 enc);

/* des_cbc_cipher: Process inl bytes from in to out with the DES schedule, IV and direction in
 * ctx. */
void func_L39_004DDDB8(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    func_L39_00503360(in, out, inl, ctx->cipher_data, ctx->iv, ctx->encrypt);
}
/* localdecomp:end func_L39_004DDDB8 */

/* localdecomp:start func_L39_004DDDD8 */
extern char D_L39_0046B6D0[];

/* evp_rc2_cbc: Return the RC2 CBC cipher descriptor. */
void *func_L39_004DDDD8(void) {
    return D_L39_0046B6D0;
}
/* localdecomp:end func_L39_004DDDD8 */

LINKER_REMNANT("asm/levels", func_L39_004DDDE8);

/* localdecomp:start func_L39_004DDDF8 */
extern long func_L39_004DE938(u8 *object);
extern s32 func_L39_004DE918(void *);
extern void func_L39_004E9A68(void *key, s32 len, u8 *data, s32 bits);

/* rc2_cbc_init: Restore the CBC IV in ctx from iv or its saved value. Expand key using the
 * effective bit count or its full length. */
void func_L39_004DDDF8(CTX_004DDC00 *ctx, u8 *key, u8 *iv) {
    u8 *schedule = (u8 *)ctx->cipher_data;
    long bits;
    if (iv != 0) {
        __builtin_memcpy(&ctx->oiv[0], iv, 8);
    }
    __builtin_memcpy(&ctx->iv[0], &ctx->oiv[0], 8);
    if (key != 0) {
        bits = func_L39_004DE938((u8 *)ctx);
        if (bits == 0) {
            bits = func_L39_004DE918(ctx) * 8;
        }
        func_L39_004E9A68(schedule, func_L39_004DE918(ctx), key, bits);
    }
}
/* localdecomp:end func_L39_004DDDF8 */

/* localdecomp:start func_L39_004DDEC0 */
extern void func_L39_004E52B0(u8 *in, u8 *out, long length, void *schedule, u8 *iv, s32 enc);

/* rc2_cbc_cipher: Process inl bytes from in to out with the RC2 schedule, IV and direction in
 * ctx. */
void func_L39_004DDEC0(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    func_L39_004E52B0(in, out, inl, ctx->cipher_data, ctx->iv, ctx->encrypt);
}
/* localdecomp:end func_L39_004DDEC0 */

/* localdecomp:start func_L39_004DDEE0 */
extern char D_L39_0046B760[];

/* evp_enc_null: Return the pass-through cipher descriptor. */
void *func_L39_004DDEE0(void) {
    return D_L39_0046B760;
}
/* localdecomp:end func_L39_004DDEE0 */

/* localdecomp:start func_L39_004DDEF0 */
/* null_cipher_init: Clear the cipher data pointer and size in ctx for the pass-through method. */
void func_L39_004DDEF0(s32 *ctx) {
    ctx[0x78 / 4] = 0;
    ctx[0x74 / 4] = 0;
}
/* localdecomp:end func_L39_004DDEF0 */

/* localdecomp:start func_L39_004DDF00 */
extern void *func_0011D380(void *, const void *, unsigned int);

/* null_cipher_copy: Copy inl bytes from in to out unless they already share storage. The method
 * needs no state from ctx. */
void func_L39_004DDF00(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    if (in != out) {
        func_0011D380(out, in, inl);
    }
}
/* localdecomp:end func_L39_004DDF00 */

/* localdecomp:start func_L39_004DDF20 */
extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 func_L39_004DE918(void *);
extern void func_L39_004E9CD0(void *key, s32 len, u8 *data);

/* rc4_init_key: Copy the optional key into the storage of ctx and initialize its RC4 state. */
void func_L39_004DDF20(CTX_004DDC00 *ctx, u8 *key) {
    u8 *state = (u8 *)ctx->cipher_data;
    if (key != 0) {
        func_0011D380(state, key, func_L39_004DE918(ctx));
    }
    func_L39_004E9CD0(state + 0x10, func_L39_004DE918(ctx), state);
}
/* localdecomp:end func_L39_004DDF20 */

/* localdecomp:start func_L39_004DDF90 */
extern void func_L39_004E9C10(void *key, u64 len, u8 *indata, u8 *outdata);

/* rc4_cipher: Apply the RC4 state of ctx to inl bytes from in and write out. */
void func_L39_004DDF90(CTX_004DDC00 *ctx, u8 *out, u8 *in, u32 inl) {
    func_L39_004E9C10((u8 *)ctx->cipher_data + 0x10, inl, in, out);
}
/* localdecomp:end func_L39_004DDF90 */

/* localdecomp:start func_L39_004DDFB0 */
extern char D_L39_0046B790[];

/* evp_rc4: Return the RC4 cipher descriptor. */
void *func_L39_004DDFB0(void) {
    return D_L39_0046B790;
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

extern void func_L39_004BEF28(void *);

/* ERR_STATE_free: Release owned strings in the thread error queue and free state. */
void func_L39_004DDFC8(s32 state) {
    ErrStateFreeView_004DDFC8 *queue = (ErrStateFreeView_004DDFC8 *)state;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (queue->err_data[i] != 0 && (queue->err_data_flags[i] & 1)) {
            func_L39_004BEF28(queue->err_data[i]);
            queue->err_data[i] = 0;
        }
        queue->err_data_flags[i] = 0;
    }
    func_L39_004BEF28(queue);
}
/* localdecomp:end func_L39_004DDFC8 */

/* localdecomp:start func_L39_004DE050 */
extern s32 func_L39_004BECC0();
extern void func_L39_004BCBB0(void *);
extern char D_L39_00476298[];

typedef struct {
    char _p0[0x4];
    void *strings;
} ErrFreeStringsView_004DE050;

/* err_free_strings: Free the shared error string table under the library lock and clear its
 * pointer. */
void func_L39_004DE050(void) {
    ErrFreeStringsView_004DE050 *globals = (ErrFreeStringsView_004DE050 *)func_L39_004DBA08();

    func_L39_004BECC0(9, 1, D_L39_00476298, 0x13E);
    if (globals->strings != 0) {
        func_L39_004BCBB0(globals->strings);
        globals->strings = 0;
    }
    func_L39_004BECC0(10, 1, D_L39_00476298, 0x14D);
}
/* localdecomp:end func_L39_004DE050 */

/* localdecomp:start func_L39_004DE0C8 */
/* The file declares func_L39_004BC8B0 later as returning S_004DE150 * (the error-stack
   struct of func_L39_004DE150); forward-declare that tag so the two declarations agree. */
struct ErrGetErrorValuesView_004DE150;
extern struct ErrGetErrorValuesView_004DE150 *func_L39_004BC8B0(void);

/* err_clear_error: Reset both ends of the current thread's error queue. */
void func_L39_004DE0C8(void) {
    s32 *state = (s32 *)func_L39_004BC8B0();
    state[0x18C / 4] = 0;
    state[0x188 / 4] = 0;
}
/* localdecomp:end func_L39_004DE0C8 */

/* localdecomp:start func_L39_004DE0F0 */
extern u64 func_L39_004DE150(s32 inc, char **file, s32 *line, char **data, s32 *flags);

/* err_get_error: Remove and return the oldest queued error or zero if the queue is empty. */
u64 func_L39_004DE0F0(void) {
    return func_L39_004DE150(1, 0, 0, 0, 0);
}
/* localdecomp:end func_L39_004DE0F0 */

/* localdecomp:start func_L39_004DE120 */
extern u64 func_L39_004DE150(s32 inc, char **file, s32 *line, char **data, s32 *flags);

/* err_peek_error: Return the oldest queued error without consuming it, or zero if empty. */
u64 func_L39_004DE120(void) {
    return func_L39_004DE150(0, 0, 0, 0, 0);
}
/* localdecomp:end func_L39_004DE120 */

/* localdecomp:start func_L39_004DE150 */
typedef struct ErrGetErrorValuesView_004DE150 {
    u64 pid;
    u64 err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrGetErrorValuesView_004DE150;

extern ErrGetErrorValuesView_004DE150 *func_L39_004BC8B0(void);
extern char D_L39_004762B0[];
extern char D_L39_004762B8[];

/* err_get_error_values: Return the oldest error or zero. Optionally consume it and supply file,
 * line, data and flags to the caller. */
u64 func_L39_004DE150(s32 consume, char **file, s32 *line, char **data, s32 *flags) {
    ErrGetErrorValuesView_004DE150 *es;
    s32 slot;
    u64 code;

    es = func_L39_004BC8B0();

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
            *file = D_L39_004762B0;
            *line = 0;
        } else {
            *file = es->err_file[slot];
            *line = es->err_line[slot];
        }
    }

    if (data != 0) {
        if (es->err_data[slot] == 0) {
            *data = D_L39_004762B8;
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
extern char D_L39_004762C0[];
extern void *func_L39_004DBA08(void);
extern s32 func_L39_004BEDB0(void);
extern s32 func_L39_004BECC0(void);
extern s32 func_L39_004BCD28(s32, void *);
extern void func_L39_004BCBB0(void *);
extern void func_L39_004DDFC8(s32);

typedef struct {
    char _p0[0x8];
    s32 threads;
} ErrorGlobals_004DE280;
typedef struct {
    char _p0[0x30];
    long count;
} ThreadTable_004DE280;
typedef struct {
    long thread_id;
    char _p8[0x188];
} ErrorState_004DE280;

/* err_remove_state: Remove and free the error state for thread_id or the current thread if zero.
 * Free an empty thread table. */
void func_L39_004DE280(s32 thread_id) {
    ErrorState_004DE280 key;
    ErrorGlobals_004DE280 *globals = (ErrorGlobals_004DE280 *)func_L39_004DBA08();
    s32 state;

    if (globals->threads != 0) {
        if (thread_id == 0) {
            thread_id = func_L39_004BEDB0();
        }
        key.thread_id = thread_id;
        ((void (*)(s32, s32, char *, s32))func_L39_004BECC0)(9, 1, D_L39_004762C0, 0x27C);
        state = func_L39_004BCD28(globals->threads, &key);
        if (((ThreadTable_004DE280 *)globals->threads)->count == 0) {
            func_L39_004BCBB0((ThreadTable_004DE280 *)globals->threads);
            globals->threads = 0;
        }
        ((void (*)(s32, s32, char *, s32))func_L39_004BECC0)(10, 1, D_L39_004762C0, 0x28E);
        if (state != 0) {
            func_L39_004DDFC8(state);
        }
    }
}
/* localdecomp:end func_L39_004DE280 */

/* localdecomp:start func_L39_004DE348 */
/* OpenSSL's ERR_add_error_data (crypto/err/err.c) */
typedef char *va_list_004DE348;
extern void *func_L39_004BEED8(s32);
extern void *func_L39_004BEF00(void *, s32, s32);
extern void func_L39_004BEF28(void *);
extern s32 func_00120884(char *);
extern char *func_001202F4(char *, char *);
extern void func_L39_005049D8(char *, s32);

/* ERR_add_error_data: Join num string arguments and attach the resulting owned message to the
 * latest error. */
void func_L39_004DE348(s32 num, ...) {
    va_list_004DE348 args;
    s32 i, length, capacity;
    char *message, *grown, *part;

    capacity = 64;
    message = func_L39_004BEED8(capacity + 1);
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
            length += func_00120884(part);
            if (length > capacity) {
                grown = func_L39_004BEF00(message, length + 20 + 1, capacity + 1);
                capacity = length + 20;
                if (grown == 0) {
                    func_L39_004BEF28(message);
                    return;
                }
                message = grown;
            }
            func_001202F4(message, part);
        }
    }
    func_L39_005049D8(message, 3);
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
} CipherMethod_004DE458;

typedef struct {
    CipherMethod_004DE458 *cipher;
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
} CipherContext_004DE458;

extern void func_0011D534(void *, s32, s32);
extern void func_L39_004BEF28(void *);
extern void *func_L39_004BEED8(s32);

/* evp_cipher_ctx_reset: Reset context to encryption mode, clear both IVs and prepare the method
 * storage. Return 1 or zero on allocation failure. */
s32 func_L39_004DE458(void *context) {
    CipherContext_004DE458 *ctx = context;

    ctx->encrypt = 1;
    ctx->buf_len = 0;
    func_0011D534(ctx->oiv, 0, 32);
    func_0011D534(ctx->iv, 0, 32);
    func_0011D534(ctx->buf, 0, 32);
    ctx->num = 0;
    if (ctx->cipher != 0 && ctx->storage_size != ctx->cipher->ctx_size) {
        if (ctx->cipher_data != 0) {
            func_0011D534(ctx->cipher_data, 0, ctx->storage_size);
            func_L39_004BEF28(ctx->cipher_data);
        }
        ctx->cipher_data = func_L39_004BEED8(ctx->cipher->ctx_size);
        if (ctx->cipher_data == 0) {
            func_L39_004BC6C8(6, 0x6C, 0x21, 0, 0);
            return 0;
        }
        ctx->storage_size = ctx->cipher->ctx_size;
    }
    if (ctx->cipher_data != 0) {
        func_0011D534(ctx->cipher_data, 0, ctx->storage_size);
    }
    ctx->key_override = 0;
    ctx->effective_bits = 0;
    return 1;
}
/* localdecomp:end func_L39_004DE458 */

/* localdecomp:start func_L39_004DE550 */
extern s32 func_L39_004DE458(void *);
extern void func_L39_004BEF28(void *);
extern void *func_L39_004BEED8(s32);

/* evp_cipher_ctx_new: Return a fresh reset cipher context or null with an allocation error. */
void *func_L39_004DE550(void) {
    void *storage = func_L39_004BEED8(0x90);
    s32 *ctx = storage;
    if (ctx != 0) {
        ctx[0] = 0; ctx[0x78 / 4] = 0; ctx[0x74 / 4] = 0; ctx[0x7C / 4] = 0; ctx[0x80 / 4] = 0; *(s64 *)&ctx[0x88 / 4] = 0;
        if (func_L39_004DE458(ctx) != 0) return ctx;
    }
    if (storage != 0) func_L39_004BEF28(storage);
    func_L39_004BC6C8(6, 0x6D, 0x21, 0, 0);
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

extern s32 func_L39_00504A58(void *, void *);

/* EVP_EncryptInit: Select cipher for encryption in ctx, apply key and iv and return
 * initialization status. */
s32 func_L39_004DE5D0(CipherContext_004DE5D0 *ctx, CipherMethod_004DE5D0 *cipher, u8 *key, u8 *iv) {
    s32 status;
    s32 direction = 1;
    if (cipher != 0 && func_L39_00504A58(ctx, cipher) == 0) {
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

extern s32 func_L39_00504A58(void *, void *);

/* EVP_DecryptInit: Select cipher for decryption in ctx, apply key and iv and return
 * initialization status. */
s32 func_L39_004DE650(CipherContext_004DE650 *ctx, CipherMethod_004DE650 *cipher, u8 *key, u8 *iv) {
    s32 status;
    if (cipher != 0 && func_L39_00504A58(ctx, cipher) == 0) {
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
extern void *func_0011D380(void *, const void *, unsigned int);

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
void func_L39_004DE6D0(CipherContext_004DE6D0 *ctx, s32 out, s32 *out_len, u8 *in, s32 len) {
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
            func_0011D380((u8 *)(pending + (s32)ctx) + 0x4C, in, len);
            ctx->pending += len;
            return;
        } else {
            needed = block_size - pending;
            if (needed != 0) {
                func_0011D380((u8 *)(pending + (s32)ctx) + 0x4C, in, needed);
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
        func_0011D380(ctx->buffer, &(in[len]), pending);
    }
    ctx->pending = pending;
}
/* localdecomp:end func_L39_004DE6D0 */

/* localdecomp:start func_L39_004DE828 */
typedef struct EvpCipherCtxFreeView_004DE828 {
    char _p0[0x78];
    void *storage;
} EvpCipherCtxFreeView_004DE828;

extern void func_L39_004DE868(void *);
extern void func_L39_004BEF28(void *);

/* evp_cipher_ctx_free: Clean up the cipher context and free its allocation. */
void func_L39_004DE828(void *context) {
    EvpCipherCtxFreeView_004DE828 *p = context;

    func_L39_004DE868(p);
    if (p->storage != 0) {
        func_L39_004BEF28(p->storage);
    }
    func_L39_004BEF28(p);
}
/* localdecomp:end func_L39_004DE828 */

/* localdecomp:start func_L39_004DE868 */
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004BEF28(void *);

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
void func_L39_004DE868(void *context) {
    CipherContext_004DE868 *ctx = context;

    if (ctx->method != 0 && ctx->method->cleanup != 0) {
        ctx->method->cleanup(ctx);
    }
    if (ctx->storage != 0) {
        func_0011D534(ctx->storage, 0, ctx->storage_size);
        func_L39_004BEF28(ctx->storage);
        ctx->storage = 0;
        ctx->storage_size = 0;
    }
    func_0011D534(ctx, 0, sizeof(CipherContext_004DE868));
}
/* localdecomp:end func_L39_004DE868 */
