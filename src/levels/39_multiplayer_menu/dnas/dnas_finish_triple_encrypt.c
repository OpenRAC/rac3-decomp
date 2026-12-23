#include "common.h"

/* localdecomp:start func_L39_004D14C8 */
/* dnas_finish_triple_encrypt: Finish the three-key encryption context and return its status. */
s32 func_L39_004D14C8(s32 context) {
    return func_L39_004D1480(context);
}
/* localdecomp:end func_L39_004D14C8 */

/* localdecomp:start func_L39_004D14E0 */
/* best: 81 diff (file flags). Retail layout = while-loop (body first, cond chain at bottom, body ends in break).
 * Differs: loop.c hoists &h0 (spilled to 0x3c), a6 spilled to 0x38, D_L39_004F48A0 lui hoisted into $fp;
 * retail only hoists D_L39_0046A090 into $s6. Plain nested-if version gives wrong block order. */
typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} CipherParams_004D14E0;

typedef struct {
    u8 bytes[8];
} AlgorithmName_004D14E0;

extern AlgorithmName_004D14E0 D_L39_00476000 __attribute__((section(".data")));
extern u8 D_L39_0046A090[];
extern u8 D_L39_004F48A0[];
extern s32 func_L39_004D0D68(void *, void *);
extern s32 func_L39_004F4F68(s32, void *, void *);
extern s32 func_L39_004F6CA8(s32, s32, s32, s32);
extern s32 func_L39_004F6ED0(s32 *);
extern s32 func_L39_004F6FA0(s32, s32, s32);
extern s32 func_L39_004F4E58(s32 *);
extern void func_L39_004F6F38(s32 *);

/* dnas_init_decrypt: Initialize decryption with key_data and key_type under the selected
 * algorithm parameters. Store the context in output and return the status. */
s32 func_L39_004D14E0(s32 key_data, s32 algorithm, s32 provider, s32 mode, s32 params, s32 key_type, s32 *output) {
    AlgorithmName_004D14E0 label;
    CipherParams_004D14E0 info;
    s32 key_handle;
    s32 context;
    s32 ret;

    label = D_L39_00476000;
    key_handle = 0;
    context = 0;
    while ((ret = func_L39_004F6ED0(&key_handle)) == 0
           && (ret = func_L39_004F6FA0(key_handle, key_type, key_data)) == 0
           && (ret = func_L39_004F4E58(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = params;
        info.label = func_L39_004D0D68(D_L39_0046A090, &label);
        info.flags = 0;
        ret = func_L39_004F4F68(context, D_L39_004F48A0, &info);
        if (ret == 0) {
            ret = func_L39_004F6CA8(context, key_handle, algorithm, 0);
        }
        break;
    }
    func_L39_004F6F38(&key_handle);
    *output = context;
    return ret;
}
/* localdecomp:end func_L39_004D14E0 */

/* localdecomp:start func_L39_004D1630 */
typedef struct { s32 w[3]; } DnasInitDesDecryptView_004D1630;
typedef struct { s32 w[2]; } DnasInitDesDecryptView2_004D1630;
extern DnasInitDesDecryptView_004D1630 D_L39_00476008;
extern DnasInitDesDecryptView2_004D1630 D_L39_00476018 __attribute__((section(".data")));
extern DnasInitDesDecryptView2_004D1630 D_L39_00476020 __attribute__((section(".data")));
extern s32 D_L39_004F71F0[];
extern s32 func_L39_004D0D68(void *, void *);

/* dnas_init_des_decrypt: Create the single-key decryption context for key in output. Return the
 * setup status. */
s32 func_L39_004D1630(s32 key, s32 *output) {
    DnasInitDesDecryptView_004D1630 algorithm;
    DnasInitDesDecryptView2_004D1630 provider;
    DnasInitDesDecryptView2_004D1630 mode;
    s32 size;
    DnasInitDesDecryptView2_004D1630 *provider_ptr = &provider;
    DnasInitDesDecryptView2_004D1630 *mode_ptr = &mode;
    s32 provider_id;
    s32 mode_id;

    algorithm = D_L39_00476008;
    *provider_ptr = D_L39_00476018;
    *mode_ptr = D_L39_00476020;
    size = 8;
    provider_id = func_L39_004D0D68(D_L39_0046A090, provider_ptr);
    mode_id = func_L39_004D0D68(D_L39_0046A090, mode_ptr);
    return func_L39_004D14E0(key, (s32)&algorithm, provider_id, mode_id, (s32)&size, (s32)D_L39_004F71F0, output);
}
/* localdecomp:end func_L39_004D1630 */

/* localdecomp:start func_L39_004D1720 */
/* the same shape as func_L39_004D1630 above it, with a value and a length passed on the stack */
typedef struct { s32 w[3]; } DnasInitDesCbcDecryptView_004D1720;
typedef struct { s32 w[2]; } DnasInitDesCbcDecryptView2_004D1720;
extern DnasInitDesCbcDecryptView_004D1720 D_L39_00476028;
extern DnasInitDesCbcDecryptView2_004D1720 D_L39_00476038 __attribute__((section(".data")));
extern DnasInitDesCbcDecryptView2_004D1720 D_L39_00476040 __attribute__((section(".data")));

/* dnas_init_des_cbc_decrypt: Set up decryption with key and iv. Store the context in output and
 * return the status. */
s32 func_L39_004D1720(void *key, void *iv, s32 *output) {
    DnasInitDesCbcDecryptView_004D1720 algorithm;
    s32 params[2];
    DnasInitDesCbcDecryptView2_004D1720 provider;
    DnasInitDesCbcDecryptView2_004D1720 mode;
    DnasInitDesCbcDecryptView2_004D1720 *provider_ptr = &provider;
    DnasInitDesCbcDecryptView2_004D1720 *mode_ptr = &mode;
    s32 provider_id;
    s32 mode_id;

    algorithm = D_L39_00476028;
    *provider_ptr = D_L39_00476038;
    *mode_ptr = D_L39_00476040;
    params[0] = (s32)iv;
    params[1] = 8;
    provider_id = func_L39_004D0D68(D_L39_0046A090, provider_ptr);
    mode_id = func_L39_004D0D68(D_L39_0046A090, mode_ptr);
    return func_L39_004D14E0((s32)key, (s32)&algorithm, provider_id, mode_id, (s32)params, (s32)D_L39_004F71F0, output);
}
/* localdecomp:end func_L39_004D1720 */

/* localdecomp:start func_L39_004D1810 */
typedef struct { s32 w[3]; } DnasInitTripleDecryptView_004D1810;
extern DnasInitTripleDecryptView_004D1810 D_L39_00476048;
extern u8 D_L39_00476058[];
extern u8 D_L39_00476060[];
extern s32 func_L39_004F7050(void **);

/* copy_004D1810: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D1810(u8 *dst, u8 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* clear_004D1810: Clear n bytes of the temporary buffer. */
static __inline__ void clear_004D1810(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* dnas_init_triple_decrypt: Combine the three key parts for decryption and store the context in
 * output. Return the setup status. */
s32 func_L39_004D1810(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleDecryptView_004D1810 algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = D_L39_00476048;
    __builtin_memcpy(provider, D_L39_00476058, 8);
    __builtin_memcpy(mode, D_L39_00476060, 8);
    copy_004D1810(keys, first, 8);
    copy_004D1810(keys + 8, second, 8);
    copy_004D1810(keys + 16, third, 8);
    size = 8;
    provider_id = func_L39_004D0D68(D_L39_0046A090, provider);
    mode_id = func_L39_004D0D68(D_L39_0046A090, mode);
    ret = func_L39_004D14E0((s32)keys, (s32)&algorithm, provider_id, mode_id, (s32)&size, (s32)func_L39_004F7050, output);
    clear_004D1810(keys, 24);
    return ret;
}
/* localdecomp:end func_L39_004D1810 */
