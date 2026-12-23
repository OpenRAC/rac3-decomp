#include "common.h"

/* declared by functions of L39_004CCE58.c, which this file was cut from */
extern unsigned long D_L39_0046A088[];

/* localdecomp:start func_L39_004D0C78 */
extern unsigned long func_1306F8(unsigned long, unsigned long);

/* newlib rand() */
/* dnas_random: Advance the library generator and return a nonnegative 31-bit value. */
s32 func_L39_004D0C78(void) {
    D_L39_0046A088[0] = func_1306F8(D_L39_0046A088[0], 0x5851F42D4C957F2DUL) + 1;
    return (D_L39_0046A088[0] >> 32) & 0x7FFFFFFF;
}
/* localdecomp:end func_L39_004D0C78 */

/* localdecomp:start func_L39_004D0CE0 */
typedef union {
    struct {
        u32 day : 8;
        u32 hour : 8;
        u32 minute : 8;
        u32 second : 8;
    } f;
    u32 w;
} Seed_004D0CE0;

extern s32 func_L39_004CFF30(u8 *);
extern void func_L39_004D0C60(u32);

/* dnas_seed_from_clock: Use the day and time fields of the device clock to seed the generator.
 * Return zero. */
s32 func_L39_004D0CE0(void) {
    u8 clock[8];
    Seed_004D0CE0 seed;

    func_L39_004CFF30(clock);
    seed.f.day = clock[5];
    seed.f.hour = clock[3];
    seed.f.minute = clock[2];
    seed.f.second = clock[1];
    func_L39_004D0C60(seed.w);
    return 0;
}
/* localdecomp:end func_L39_004D0CE0 */

/* localdecomp:start func_L39_004D0D68 */
/* from rac4-decomp's func_003F6470 */
/* dnas_mix_identifier: Combine the eight-byte identifier with mask in place and return
 * identifier. */
u8 *func_L39_004D0D68(u8 *mask, u8 *identifier) {
    s32 i;

    for (i = 0; i < 8; i++) {
        identifier[i] ^= mask[i];
    }
    return identifier;
}
/* localdecomp:end func_L39_004D0D68 */

/* localdecomp:start func_L39_004D0DA8 */
/* best: 81 diff with this while(...){...; break;} form (if form also far). Retail lays the body (key hash, info struct, 4F4F68, 4F6A80) before the three checks (6ED0, 6FA0, 4E58) and enters with "b" to the checks, i.e. a rotated loop, and hoists only &D_L39_0046A090 into $s6; this loop form also hoists &h, arg6 and D_L39_004F48A0. Args: a0->s2, a1->s7, a2..t0->s3..s5, arg5->s1, arg6->fp. */
typedef struct { s32 w[2]; } DnasInitEncryptView_004D0DA8;
typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} DnasInitEncryptView2_004D0DA8;
extern DnasInitEncryptView_004D0DA8 D_L39_00475F78 __attribute__((section(".data")));
extern s32 D_L39_0046A090[];
extern s32 D_L39_004F48A0[];
extern s32 func_L39_004F6ED0(s32 *);
extern s32 func_L39_004F6FA0(s32, void *, s32);
extern s32 func_L39_004F4E58(s32 *);
extern s32 func_L39_004F4F68(s32, void *, DnasInitEncryptView2_004D0DA8 *);
extern s32 func_L39_004F6A80(s32, s32, void *, s32);
extern void func_L39_004F6F38(s32 *);

/* dnas_init_encrypt: Set up an encryption context for key_data, key_type and the selected
 * algorithm parameters. Store it in output and return the library status. */
s32 func_L39_004D0DA8(s32 key_data, void *algorithm, s32 provider, s32 mode, s32 *params, void *key_type, s32 *output) {
    DnasInitEncryptView_004D0DA8 label = D_L39_00475F78;
    DnasInitEncryptView2_004D0DA8 info;
    s32 key_handle = 0;
    s32 context = 0;
    s32 ret;

    while ((ret = func_L39_004F6ED0(&key_handle)) == 0 && (ret = func_L39_004F6FA0(key_handle, key_type, key_data)) == 0
           && (ret = func_L39_004F4E58(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = (s32)params;
        info.label = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, (u8 *)&label);
        info.flags = 0;
        ret = func_L39_004F4F68(context, D_L39_004F48A0, &info);
        if (ret == 0) {
            ret = func_L39_004F6A80(context, key_handle, algorithm, 0);
        }
        break;
    }
    func_L39_004F6F38(&key_handle);
    *output = context;
    return ret;
}
/* localdecomp:end func_L39_004D0DA8 */

/* localdecomp:start func_L39_004D0EF8 */
typedef struct { void *p; void *q; s32 r; } DnasInitDesEncryptView_004D0EF8;
extern DnasInitDesEncryptView_004D0EF8 D_L39_00475F80;
extern u8 D_L39_00475F90[];
extern u8 D_L39_00475F98[];
extern s32 D_L39_0046A090[];
extern s32 D_L39_004F71F0[];
extern s32 func_L39_004D0DA8(s32, void *, s32, s32, s32 *, void *, s32 *);

/* dnas_init_des_encrypt: Open a single-key encryption context for key in output. Return the
 * setup status. */
s32 func_L39_004D0EF8(s32 key, s32 *output) {
    DnasInitDesEncryptView_004D0EF8 algorithm;
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;

    algorithm = D_L39_00475F80;
    __builtin_memcpy(provider, D_L39_00475F90, 8);
    __builtin_memcpy(mode, D_L39_00475F98, 8);
    size = 8;
    provider_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, provider);
    mode_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, mode);
    return func_L39_004D0DA8(key, &algorithm, provider_id, mode_id, &size, D_L39_004F71F0, output);
}
/* localdecomp:end func_L39_004D0EF8 */

/* localdecomp:start func_L39_004D0FE8 */
typedef struct { void *p; void *q; s32 r; } DnasInitDesCbcEncryptView_004D0FE8;
typedef struct { s32 iv; s32 length; } DnasInitDesCbcEncryptView2_004D0FE8;
extern DnasInitDesCbcEncryptView_004D0FE8 D_L39_00475FA0;
extern u8 D_L39_00475FB0[];
extern u8 D_L39_00475FB8[];
extern s32 D_L39_0046A090[];
extern s32 D_L39_004F71F0[];
extern s32 func_L39_004D0DA8(s32, void *, s32, s32, s32 *, void *, s32 *);

/* dnas_init_des_cbc_encrypt: Initialize encryption with key and the eight-byte iv. Return the
 * status and store the context in output. */
s32 func_L39_004D0FE8(s32 key, s32 iv, s32 *output) {
    DnasInitDesCbcEncryptView_004D0FE8 algorithm;
    DnasInitDesCbcEncryptView2_004D0FE8 params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = D_L39_00475FA0;
    __builtin_memcpy(provider, D_L39_00475FB0, 8);
    __builtin_memcpy(mode, D_L39_00475FB8, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, provider);
    mode_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, mode);
    return func_L39_004D0DA8(key, &algorithm, provider_id, mode_id, (s32 *)&params, D_L39_004F71F0, output);
}
/* localdecomp:end func_L39_004D0FE8 */

/* localdecomp:start func_L39_004D10D8 */
typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView_004D10D8;
extern DnasInitTripleEncryptView_004D10D8 D_L39_00475FC0;
extern u8 D_L39_00475FD0[];
extern u8 D_L39_00475FD8[];
extern s32 D_L39_0046A090[];
extern s32 func_L39_004F7050(void **);
extern s32 func_L39_004D0DA8(s32, void *, s32, s32, s32 *, void *, s32 *);

/* copy_004D10D8: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D10D8(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* clear_004D10D8: Clear n bytes of the temporary buffer. */
static __inline__ void clear_004D10D8(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* dnas_init_triple_encrypt: Assemble three key parts and initialize encryption in output. Clear
 * the temporary keys and return the setup status. */
s32 func_L39_004D10D8(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleEncryptView_004D10D8 algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_L39_00475FC0;
    __builtin_memcpy(provider, D_L39_00475FD0, 8);
    __builtin_memcpy(mode, D_L39_00475FD8, 8);
    copy_004D10D8(keys, first, 8);
    copy_004D10D8(keys + 8, second, 8);
    copy_004D10D8(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, provider);
    mode_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, mode);
    ret = func_L39_004D0DA8((s32)keys, &algorithm, provider_id, mode_id, &size, func_L39_004F7050, output);
    clear_004D10D8(keys, 24);
    return ret;
}
/* localdecomp:end func_L39_004D10D8 */

/* localdecomp:start func_L39_004D1268 */
typedef struct { void *p; void *q; s32 r; } DnasInitTripleCbcEncryptView_004D1268;
typedef struct { s32 iv; s32 length; } DnasInitTripleCbcEncryptView2_004D1268;
extern DnasInitTripleCbcEncryptView_004D1268 D_L39_00475FE0;
extern u8 D_L39_00475FF0[];
extern u8 D_L39_00475FF8[];

/* copy_004D1268: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D1268(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* clear_004D1268: Clear n bytes of the temporary buffer. */
static __inline__ void clear_004D1268(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* dnas_init_triple_cbc_encrypt: Set up the three-key encryption context with iv in output. Clear
 * the temporary keys and return the status. */
s32 func_L39_004D1268(u8 *first, u8 *second, u8 *third, s32 iv, s32 *output) {
    DnasInitTripleCbcEncryptView_004D1268 algorithm;
    u8 keys[24];
    DnasInitTripleCbcEncryptView2_004D1268 params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_L39_00475FE0;
    __builtin_memcpy(provider, D_L39_00475FF0, 8);
    __builtin_memcpy(mode, D_L39_00475FF8, 8);
    copy_004D1268(keys, first, 8);
    copy_004D1268(keys + 8, second, 8);
    copy_004D1268(keys + 16, third, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, provider);
    mode_id = (s32)func_L39_004D0D68((u8 *)D_L39_0046A090, mode);
    ret = func_L39_004D0DA8((s32)keys, &algorithm, provider_id, mode_id, (s32 *)&params, func_L39_004F7050, output);
    clear_004D1268(keys, 24);
    return ret;
}
/* localdecomp:end func_L39_004D1268 */

/* localdecomp:start func_L39_004D13F8 */
extern s32 func_L39_004F6B10(void *, void *, void *, void *, void *, void *, void *, void *);

/* dnas_encrypt_blocks: Encrypt blocks of eight bytes from input to output with context. Return
 * zero or an error on failure or short output. */
s32 func_L39_004D13F8(s32 context, s32 input, s32 output, s32 blocks) {
    s32 produced;
    s32 bytes;
    s32 status;

    do {
        bytes = blocks * 8;
        status = func_L39_004F6B10((void *)context, (void *)output, &produced, (void *)bytes, (void *)input, (void *)bytes, 0, 0);
        if (status != 0) {
            break;
        }
        if (produced != bytes) {
            status = -2;
        }
    } while (0);
    return status;
}
/* localdecomp:end func_L39_004D13F8 */

LINKER_REMNANT("asm/levels", func_L39_004D1458);

/* localdecomp:start func_L39_004D1460 */
// file: src/levels/39_multiplayer_menu/L39_004D0C78.c
extern s32 func_L39_004D13F8(s32, s32, s32, s32);
/* dnas_triple_encrypt_blocks: Pass blocks of input to the encryption context and return the
 * output transfer status. */
s32 func_L39_004D1460(s32 context, s32 input, s32 output, s32 blocks) {
    return func_L39_004D13F8(context, input, output, blocks);
}
/* localdecomp:end func_L39_004D1460 */

LINKER_REMNANT("asm/levels", func_L39_004D1478);
