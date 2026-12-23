#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/rsa/rsa_decrypt_block.h"

/* declared by functions of L39_00517120.c, which this file was cut from */
extern s32 rsa_set_block_size();
extern void *mem_copy_checked(void *, void *, u32);

/* localdecomp:start func_L39_00517308 */
typedef struct {
    char _p0[0x30];
    s32 block;
    u32 block_size;
    s32 used;
    char _p3C[4];
    s32 (**method)(void *, s32 *, s32);
} S_00517308;

extern s32 alg_vt8_call_checked_b(void *, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 alg_vtC_call_checked_b(void *, s32, s32 *, s32, s32, s32);
extern void *mem_copy_checked(void *, void *, u32);

/* Decrypts a block into dst: it runs the transform (alg_vt8_call_checked_b) and finishes it,
   then the unpad method from the object's table, and copies the data out. The data must leave
   room for the 11 bytes of PKCS#1 padding (0x20C otherwise) and fit in out_max (0x218
   otherwise). Parameters: object the object, dst the output, out_len receives the length,
   out_max its size, a4 unused, a5 passed to the steps. */
s32 rsa_decrypt_block(S_00517308 *object, void *dst, u32 *out_len, u32 out_max, s32 a4, s32 a5) {
    s32 unpadded[2];
    s32 transform_len;
    s32 final_len;
    s32 err;

    err = alg_vt8_call_checked_b(object, object->block, &transform_len, object->block_size, object->block, object->used, 0, a5);
    if (err != 0) {
        return err;
    }
    err = alg_vtC_call_checked_b(object, 0, &final_len, 0, 0, a5);
    if (err != 0) {
        return err;
    }
    object->used = 0;
    err = object->method[1](object, unpadded, transform_len);
    if (err != 0) {
        return err;
    }
    if ((u32)unpadded[1] > object->block_size - 11) {
        return 0x20C;
    }
    *out_len = unpadded[1];
    if ((u32)unpadded[1] > out_max) {
        return 0x218;
    }
    mem_copy_checked(dst, (void *)unpadded[0], unpadded[1]);
    return 0;
}
/* localdecomp:end func_L39_00517308 */

/* localdecomp:start func_L39_00517408 */
typedef struct {
    s32 ptr;
    u32 len;
} RsaUnpadResult;

typedef struct {
    s32 f0;
    s32 (*unpad)(void *, RsaUnpadResult *, s32);
} RsaPaddingMethods;

typedef struct {
    u8 _p0[0x30];
    s32 block;
    u32 block_size;
    s32 used;
    s32 f3C;
    RsaPaddingMethods *method;
} RsaObject;

extern s32 alg_vt8_call_checked_b(void *, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 alg_vtC_call_checked_b(void *, s32, s32 *, s32, s32, s32);
extern void *mem_copy_checked(void *, void *, u32);

/* The in-place form of rsa_decrypt_block: the input is decrypted from buf and the result is
   copied back into the same buffer. Parameters: object the object, buf the data, data_len the
   length in and out, buf_max the buffer size, a4 unused, a5 passed to the steps. */
s32 rsa_decrypt_block_inplace(RsaObject *object, void *buf, u32 *data_len, u32 buf_max, s32 a4, s32 a5) {
    RsaUnpadResult unpadded;
    s32 transform_len;
    s32 final_len;
    s32 err;

    transform_len = *data_len;
    err = alg_vt8_call_checked_b(object, (s32)buf, &transform_len, object->block_size, object->block, object->used, 0, a5);
    if (err != 0) {
        return err;
    }
    mem_copy_checked((void *)object->block, buf, transform_len);
    err = alg_vtC_call_checked_b(object, 0, &final_len, 0, 0, a5);
    if (err != 0) {
        return err;
    }
    object->used = 0;
    err = object->method->unpad(object, &unpadded, transform_len);
    if (err != 0) {
        return err;
    }
    if (unpadded.len > object->block_size - 11) {
        return 0x20C;
    }
    *data_len = unpadded.len;
    if (unpadded.len > buf_max) {
        return 0x218;
    }
    mem_copy_checked(buf, (void *)unpadded.ptr, unpadded.len);
    return 0;
}
/* localdecomp:end func_L39_00517408 */

/* localdecomp:start func_L39_00517510 */
extern s32 alg_vt14_call_checked(void *, u32 *);
extern void *lib_realloc(void *, u32);
extern void mem_set_checked(void *, s32, s32);

typedef struct S_00517510 {
    char pad0[0x30];
    void *block;
    u32 block_size;
    s32 used;
    s32 data_size;
} S_00517510;

/* Sets up the block buffer of an RSA object from the key size: it reads the size
   (`alg_vt14_call_checked`), needs at least 12 bytes (0x217 otherwise), stores the usable data size
   (the size minus the 11 bytes of padding when flag is set), clears and resizes the buffer. A
   failed resize gives 0x206. Parameters: object_ptr the object, flag 1 for the encrypt side. */
s32 rsa_set_block_size(void *object_ptr, s32 flag) {
    S_00517510 *object = object_ptr;
    u32 key_size;
    s32 err;
    void *new_block;

    err = alg_vt14_call_checked(object, &key_size);
    if (err != 0) {
        return err;
    }
    if (key_size < 12) {
        return 0x217;
    }
    object->data_size = flag ? key_size - 11 : key_size;
    object->used = 0;
    mem_set_checked(object->block, 0, object->block_size);
    new_block = lib_realloc(object->block, key_size);
    object->block = new_block;
    if (new_block == 0) {
        object->block_size = 0;
        return 0x206;
    }
    object->block_size = key_size;
    return 0;
}
/* localdecomp:end func_L39_00517510 */
