#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EBE78 */
extern s32 func_L39_004CA3D0(void *, void **, void **);
extern s32 func_L39_004DE8F8(void *);
extern s32 func_L01_00494120(void *);
extern s32 func_L01_004CC758(void *);
extern void func_L39_004EBF88(void *);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004EB8B0(void *, void *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl3_setup_key_block: Resolve the session cipher and allocate key material for both directions
 * of ssl if absent. Return 1 on success or zero on failure. */
s32 func_L39_004EBE78(u8 *ssl) {
    void *methods[2];
    s32 length;
    void *block;

    if (*(s32 *)(*(u8 **)(ssl + 0x54) + 0x184) != 0) {
        return 1;
    }
    if (func_L39_004CA3D0(*(void **)(*(u8 **)(ssl + 0xB0) + 0xAC), &methods[0], &methods[1]) == 0) {
        func_L39_004BC6C8(0x14, 0x9E, 0x8A, 0, 0);
        return 0;
    }
    *(void **)(*(u8 **)(ssl + 0x54) + 0x18C) = methods[0];
    *(void **)(*(u8 **)(ssl + 0x54) + 0x190) = methods[1];
    length = func_L39_004DE8F8(methods[0]) + func_L01_00494120(methods[1]) + func_L01_004CC758(methods[0]);
    length = length * 2 + 1;
    func_L39_004EBF88(ssl);
    block = func_L39_004BEED8(length);
    if (block != 0) {
        *(s32 *)(*(u8 **)(ssl + 0x54) + 0x184) = length;
        *(void **)(*(u8 **)(ssl + 0x54) + 0x188) = block;
        func_L39_004EB8B0(ssl, block, length);
        return 1;
    }
    func_L39_004BC6C8(0x14, 0x9E, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004EBE78 */

/* localdecomp:start func_L39_004EBF88 */
extern void *func_11D534(void *, s32, u32);
extern void func_L39_004BEF28(void *);

/* ssl3_cleanup_key_block: Wipe and free the temporary key block of connection and reset its
 * length. */
void func_L39_004EBF88(void *connection) {
    u8 *ssl = connection;

    if (*(void **)(*(u8 **)(ssl + 0x54) + 0x188) != 0) {
        func_11D534(*(void **)(*(u8 **)(ssl + 0x54) + 0x188), 0, *(u32 *)(*(u8 **)(ssl + 0x54) + 0x184));
        func_L39_004BEF28(*(void **)(*(u8 **)(ssl + 0x54) + 0x188));
        *(void **)(*(u8 **)(ssl + 0x54) + 0x188) = 0;
    }
    *(u32 *)(*(u8 **)(ssl + 0x54) + 0x184) = 0;
}
/* localdecomp:end func_L39_004EBF88 */

/* localdecomp:start func_L39_004EBFE0 */
extern void *func_L39_00505060(void *);
extern u32 func_L39_004DE908(void *);
extern void *func_11D380(void *, const void *, u32);
extern void func_L39_00504A30(void *, u8 *, u8 *, u32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004C9F50(void *, s32, s32);

typedef struct Rec_004EBFE0 {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
    u8 *input;
} Rec_004EBFE0;

/* OpenSSL's ssl3_enc */
/* ssl3_enc: Encrypt for send or decrypt the incoming record on ssl. Copy directly before cipher
 * activation. Return 1 on success or zero for an invalid padding length. */
s32 func_L39_004EBFE0(u8 *ssl, s32 send) {
    Rec_004EBFE0 *record;
    void *ctx;
    u64 length;
    s32 block_size, padding;
    void *cipher;

    if (send) {
        ctx = *(void **)(ssl + 0x7C);
        record = (Rec_004EBFE0 *)(*(u8 **)(ssl + 0x54) + 0xCC);
    } else {
        ctx = *(void **)(ssl + 0x70);
        record = (Rec_004EBFE0 *)(*(u8 **)(ssl + 0x54) + 0xB4);
    }
    if (ctx == 0) {
        cipher = 0;
    } else {
        cipher = func_L39_00505060(ctx);
    }

    if (*(void **)(ssl + 0xB0) == 0 || ctx == 0 || cipher == 0) {
        func_11D380(record->data, record->input, record->length);
        record->input = record->data;
    } else {
        length = record->length;
        block_size = func_L39_004DE908(ctx);
        if (block_size != 1 && send) {
            padding = block_size - ((s32)length % block_size);
            length += padding;
            record->length += padding;
            record->input[length - 1] = padding - 1;
        }
        func_L39_00504A30(ctx, record->data, record->input, length);
        if (block_size != 1 && !send) {
            padding = record->data[length - 1] + 1;
            if (padding > block_size) {
                func_L39_004BC6C8(0x14, 0x86, 0x81, 0, 0);
                func_L39_004C9F50(ssl, 2, 0x33);
                return 0;
            }
            record->length -= padding;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004EBFE0 */
