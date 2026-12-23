#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517120 */
typedef struct { char _p0[4]; s32 f4; } S4_00517120;
typedef struct { char _p0[4]; S4_00517120 *f4; char _p8[0x38]; s32 *f40; } S_00517120;
extern s32 alg_try_descriptors_embedded(void *);
extern void rsa_set_block_size(void *, s32);
/* Prepares an RSA object for encryption: it runs the descriptor search
   (alg_try_descriptors_embedded) and, when that reports a size, records it and sets up the block
   buffer with rsa_set_block_size (encrypt side). Parameter object is the object. */
void rsa_setup_encrypt(S_00517120 *object) {
    s32 key_size;
    object->f4->f4 = 0;
    if (alg_try_descriptors_embedded(object) != 0) {
        return;
    }
    key_size = object->f4->f4;
    if (key_size != 0) {
        object->f40[0] = key_size;
    }
    rsa_set_block_size(object, 1);
}
/* localdecomp:end func_L39_00517120 */

/* localdecomp:start func_L39_00517180 */
typedef struct { char _p0[4]; s32 f4; } S4_00517180;
typedef struct { char _p0[4]; S4_00517180 *f4; char _p8[0x38]; s32 *f40; } S_00517180;
extern s32 alg_try_descriptors_struct(void *);
extern void rsa_set_block_size(void *, s32);
/* Prepares an RSA object for decryption: the same as rsa_setup_encrypt with the other descriptor
   search (alg_try_descriptors_struct), the second size slot and the decrypt side. Parameter
   object is the object. */
void rsa_setup_decrypt(S_00517180 *object) {
    s32 key_size;
    object->f4->f4 = 0;
    if (alg_try_descriptors_struct(object) != 0) {
        return;
    }
    key_size = object->f4->f4;
    if (key_size != 0) {
        object->f40[1] = key_size;
    }
    rsa_set_block_size(object, 0);
}
/* localdecomp:end func_L39_00517180 */

/* localdecomp:start func_L39_005171E0 */
typedef struct {
    char _p0[0x30];
    u8 *block;
    s32 f34;
    u32 used;
    u32 cap;
} S_005171E0;
extern void *mem_copy_checked(void *, void *, u32);

/* Appends count bytes to the block buffer of an RSA object when they fit, otherwise gives 0x20D.
   Parameters: object the object (buffer, used and capacity), a1 and a3 unused, out_len receives
   0, data the bytes, count their number. */
s32 rsa_buffer_append(S_005171E0 *object, s32 a1, s32 *out_len, s32 a3, void *data, u32 count) {
    *out_len = 0;
    if (object->used + count > object->cap) {
        return 0x20D;
    }
    mem_copy_checked(object->block + object->used, data, count);
    object->used += count;
    return 0;
}
/* localdecomp:end func_L39_005171E0 */

/* localdecomp:start func_L39_00517250 */
typedef struct {
    char _p0[0x30];
    s32 block;
    s32 block_size;
    s32 used;
    char _p3C[4];
    s32 (**method)(void *, s32, s32);
} RsaObject;

extern s32 alg_vt8_call_checked(RsaObject *, s32, s32, s32, s32, s32, s32, s32);
extern s32 alg_vtC_call_checked(RsaObject *, s32, s32 *, s32, s32, s32);

/* Encrypts the block held by an RSA object: it runs the padding method from the object's table,
   then the transform of the block (alg_vt8_call_checked) and finishes it (alg_vtC_call_checked),
   clearing the used count on success. Parameters: object the object, out, out_len and out_max
   the output, a4 and a5 the padding method's arguments (a5 is also passed to the transforms).
   Returns 0 or the failing step's error. */
s32 rsa_encrypt_block(RsaObject *object, s32 out, s32 out_len, s32 out_max, s32 a4, s32 a5) {
    s32 final_len[2];
    s32 pad_err;
    s32 update_err;
    s32 final_err;
    pad_err = (*object->method)(object, a4, a5);
    if (pad_err != 0) {
        return pad_err;
    }
    update_err = alg_vt8_call_checked(object, out, out_len, out_max, object->block, object->block_size, 0, a5);
    if (update_err != 0) {
        return update_err;
    }
    final_err = alg_vtC_call_checked(object, 0, final_len, 0, 0, a5);
    if (final_err == 0) {
        object->used = 0;
    }
    return final_err;
}
/* localdecomp:end func_L39_00517250 */
