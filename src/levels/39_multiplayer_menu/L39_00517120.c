#include "common.h"

/* localdecomp:start func_L39_00517120 */
typedef struct { char _p0[4]; s32 f4; } S4_00517120;
typedef struct { char _p0[4]; S4_00517120 *f4; char _p8[0x38]; s32 *f40; } S_00517120;
extern s32 func_L39_0050C5A8(void *);
extern void func_L39_00517510(void *, s32);
/* rsa_setup_encrypt: Prepares an RSA object for encryption: it runs the descriptor search (alg_try_descriptors_embedded) and, when it found a key size, stores it and sets up the buffer with rsa_set_block_size (flag 1).
 * Parameter a0 is the object. */
void func_L39_00517120(S_00517120 *a0) {
    s32 v;
    a0->f4->f4 = 0;
    if (func_L39_0050C5A8(a0) != 0) {
        return;
    }
    v = a0->f4->f4;
    if (v != 0) {
        a0->f40[0] = v;
    }
    func_L39_00517510(a0, 1);
}
/* localdecomp:end func_L39_00517120 */

/* localdecomp:start func_L39_00517180 */
typedef struct { char _p0[4]; s32 f4; } S4_00517180;
typedef struct { char _p0[4]; S4_00517180 *f4; char _p8[0x38]; s32 *f40; } S_00517180;
extern s32 func_L39_0050C5F8(void *);
extern void func_L39_00517510(void *, s32);
/* rsa_setup_decrypt: Prepares an RSA object for decryption: the same as rsa_setup_encrypt with the other descriptor search (alg_try_descriptors_struct) and the flag 0.
 * Parameter a0 is the object. */
void func_L39_00517180(S_00517180 *a0) {
    s32 v;
    a0->f4->f4 = 0;
    if (func_L39_0050C5F8(a0) != 0) {
        return;
    }
    v = a0->f4->f4;
    if (v != 0) {
        a0->f40[1] = v;
    }
    func_L39_00517510(a0, 0);
}
/* localdecomp:end func_L39_00517180 */

/* localdecomp:start func_L39_005171E0 */
typedef struct {
    char _p0[0x30];
    u8 *buf;
    s32 f34;
    u32 used;
    u32 cap;
} S_005171E0;
extern void *func_L39_004F7510(void *, void *, u32);

/* rsa_buffer_append: Appends n bytes to the block buffer of an RSA object when they fit, otherwise gives 0x20D.
 * Parameters: p the object (buffer at +0x30, used, capacity), a1 unused, out receives 0, a3 unused, src the bytes, n their count. */
s32 func_L39_005171E0(S_005171E0 *p, s32 a1, s32 *out, s32 a3, void *data, u32 count) {
    *out = 0;
    if (p->used + count > p->cap) {
        return 0x20D;
    }
    func_L39_004F7510(p->buf + p->used, data, count);
    p->used += count;
    return 0;
}
/* localdecomp:end func_L39_005171E0 */

/* localdecomp:start func_L39_00517250 */
typedef struct {
    char _p0[0x30];
    s32 f30;
    s32 f34;
    s32 f38;
    char _p3C[4];
    s32 (**vt)(void *, s32, s32);
} S_00517250;

extern s32 func_L39_0050C648(S_00517250 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_0050C6D8(S_00517250 *, s32, s32 *, s32, s32, s32);

/* rsa_encrypt_block: Encrypts the block held by an RSA object: it runs the padding method (+0 of its table), then the transform of the block (alg_vt8_call_checked) and finishes it (alg_vtC_call_checked), clearing the used count on success.
 * Parameters: p the object, a1 to a3 the transform arguments, a4 and a5 the padding arguments. Returns 0 or the failing step. */
s32 func_L39_00517250(S_00517250 *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 buf[2];
    s32 e1;
    s32 e2;
    s32 e3;
    e1 = (*p->vt)(p, a4, a5);
    if (e1 != 0) {
        return e1;
    }
    e2 = func_L39_0050C648(p, a1, a2, a3, p->f30, p->f34, 0, a5);
    if (e2 != 0) {
        return e2;
    }
    e3 = func_L39_0050C6D8(p, 0, buf, 0, 0, a5);
    if (e3 == 0) {
        p->f38 = 0;
    }
    return e3;
}
/* localdecomp:end func_L39_00517250 */
