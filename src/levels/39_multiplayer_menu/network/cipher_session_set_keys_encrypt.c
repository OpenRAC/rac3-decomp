#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00506860 */
typedef struct S_00506860 {
    u8 pad0[0x10];
    u8 cipher_slot[0x2C];
    u8 key_slot[0x30];
    s32 buffered_len;
    void *buffer;
    s32 block_size;
} S_00506860;

extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
void lib_free(void *);
s32 alg_key_slot_set_encrypt();
s32 alg_key_slot_get_length(void *, s32 *);
s32 alg_cipher_slot_set_encrypt(void *, s32, s32);
s32 alg_cipher_slot_get_length(void *, s32 *);

/* cipher_session_set_keys_encrypt: Sets the key of the key slot and of the cipher slot for encryption, checks that both give the same block size (error 0x20C otherwise), and allocates the session buffer of twice that size. Returns 0 or an error code (0x206 out of memory).
 * Parameters: p the session, arg1 the first key, arg2 and arg3 the second key. */
s32 cipher_session_set_keys_encrypt(S_00506860 *session, s32 key_a, s32 key_b, s32 key_c) {
    s32 key_block_size;
    s32 cipher_block_size;
    s32 status;

    status = alg_key_slot_set_encrypt(session->key_slot, key_a);
    if (status != 0) {
        return status;
    }
    status = alg_key_slot_get_length(session->key_slot, &key_block_size);
    if (status != 0) {
        return status;
    }
    status = alg_cipher_slot_set_encrypt(session->cipher_slot, key_b, key_c);
    if (status != 0) {
        return status;
    }
    status = alg_cipher_slot_get_length(session->cipher_slot, &cipher_block_size);
    if (status != 0) {
        return status;
    }
    if (cipher_block_size != key_block_size) {
        return 0x20C;
    }
    if (session->buffer != 0) {
        mem_set_checked(session->buffer, 0, session->block_size * 2);
        lib_free(session->buffer);
    }
    session->block_size = cipher_block_size;
    session->buffer = lib_malloc(cipher_block_size * 2);
    session->buffered_len = 0;
    if (session->buffer == 0) {
        status = 0x206;
    }
    return status;
}
/* localdecomp:end func_L39_00506860 */

/* localdecomp:start func_L39_00506958 */
s32 alg_key_slot_set_decrypt(u8 *, void *, s32, s32);
s32 alg_cipher_slot_set_decrypt(void *, s32, s32);
/* cipher_session_set_keys_by_mode: Like cipher_session_set_keys_encrypt, but chooses how the key slot is set from the cipher mode (+0x68): modes 4 to 7 use one setup, the others the other, and the cipher slot is set up for the opposite direction.
 * Parameters: arg0 the session, arg1 the first key, arg2 and arg3 the second key. Returns 0 or an error code. */
s32 cipher_session_set_keys_by_mode(u8 *session, s32 key_a, s32 key_b, s32 key_c) {
    s32 key_block_size;
    s32 cipher_block_size;
    s32 status;
    void *p;

    if ((u32)(*(s32 *)(session + 0x68) - 4) < 4) {
        if ((status = ((s32 (*)(void *))alg_key_slot_set_encrypt)(session + 0x3C)) != 0) {
            return status;
        }
    } else {
        if ((status = ((s32 (*)(void *))alg_key_slot_set_decrypt)(session + 0x3C)) != 0) {
            return status;
        }
    }
    status = alg_key_slot_get_length(session + 0x3C, &key_block_size);
    if (status != 0) {
        return status;
    }
    status = alg_cipher_slot_set_decrypt(session + 0x10, key_b, key_c);
    if (status != 0) {
        return status;
    }
    status = alg_cipher_slot_get_length(session + 0x10, &cipher_block_size);
    if (status != 0) {
        return status;
    }
    if (cipher_block_size != key_block_size) {
        return 0x20C;
    }
    if (*(void **)(session + 0x70) != 0) {
        mem_set_checked(*(void **)(session + 0x70), 0, *(s32 *)(session + 0x74) * 2);
        lib_free(*(void **)(session + 0x70));
    }
    *(s32 *)(session + 0x74) = cipher_block_size;
    p = lib_malloc(cipher_block_size * 2);
    *(s32 *)(session + 0x6C) = 0;
    *(void **)(session + 0x70) = p;
    if (p == 0) {
        return 0x206;
    }
    return status;
}
/* localdecomp:end func_L39_00506958 */

/* localdecomp:start func_L39_00506A80 */
typedef struct {
    u8 _p0[0x10];
    u8 cipher[0x38];
    void *f48;
    u8 _p4C[0xC];
    void *f58;
    u8 _p5C[0x8];
    s32 mode;
    u8 _p68[0x4];
    u32 bufLen;
    u8 *buf;
    u32 blockSize;
} S_00506A80;

extern s32 alg_cipher_slot_update(void *, void *, void *, u8 *, u32 *, u8 *, u32, s32);
extern void mem_copy_checked(void *, void *, u32);

/* cipher_session_encrypt_update: encrypts a chunk of data in whole blocks, keeping a partial
   block in the session buffer (+0x70, length at +0x6C). In mode 2 it passes the data straight
   through. Returns 0 or an error code (0x218 when the output is too small). Parameters: session,
   out the output, outl receives the byte count, out_size the output size, in the input, inl its
   length, arg7 passed on (arg6 is not used). */
s32 cipher_session_encrypt_update(S_00506A80 *session, u8 *out, u32 *outl, u32 out_size, u8 *in, u32 inl, s32 arg6, s32 arg7) {
    u32 buffered;
    u32 block_size;
    u32 total;
    u32 whole_bytes;
    u8 *chunk;
    u8 *out_ptr;
    s32 status;
    u32 written;
    u32 written_total;
    s32 mode;

    *outl = 0;
    mode = session->mode;
    written = 0;
    buffered = session->bufLen;
    block_size = session->blockSize;
    if (mode == 2) {
        if (out_size < inl) {
            return 0x218;
        }
        return alg_cipher_slot_update(session->cipher, session->f48, session->f58, out, outl, in, inl, arg7);
    }
    total = buffered + inl;
    if (total < block_size) {
        mem_copy_checked(session->buf + buffered, in, inl);
        session->bufLen += inl;
        return 0;
    }
    whole_bytes = total / block_size * block_size;
    if (out_size < whole_bytes) {
        return 0x218;
    }
    out_ptr = out;
    written = 0;
    chunk = in;
    if (buffered != 0) {
        chunk = session->buf;
        mem_copy_checked(chunk + buffered, in, block_size - buffered);
        status = alg_cipher_slot_update(session->cipher, session->f48, session->f58, out_ptr, &written, chunk, block_size, arg7);
        if (status != 0) {
            return status;
        }
        chunk = in + block_size - buffered;
        written_total = written;
        out_ptr += written_total;
        *outl = written_total;
    } else {
        written_total = 0;
    }
    if (written_total < whole_bytes) {
        status = alg_cipher_slot_update(session->cipher, session->f48, session->f58, out_ptr, &written, chunk, whole_bytes - written_total, arg7);
        if (status != 0) {
            return status;
        }
        *outl += written;
    }
    if (whole_bytes < total) {
        buffered = total - whole_bytes;
        mem_copy_checked(session->buf, in + inl - buffered, buffered);
        session->bufLen = buffered;
    } else {
        session->bufLen = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_00506A80 */

/* localdecomp:start func_L39_00506C80 */
typedef struct CipherSessionState {
    u8 pad0[0x10];
    u8 cipher_slot[0x38];
    void *f48;
    u8 pad4C[0xC];
    void *f58;
    u8 pad5C[8];
    u32 mode;
    u8 pad68[4];
    u32 buffered_len;
    u8 *buffer;
    u32 block_size;
} CipherSessionState;

s32 alg_cipher_slot_finish(void *, void *, void *);

/* cipher_session_encrypt_final: finishes encryption: mode 1 fills the buffered partial block
   with the padding byte (the number of missing bytes) and encrypts it; modes 0 and 2 produce
   nothing (mode 0 requires an empty buffer, error 0x20D otherwise). Then it resets the cipher
   slot. Returns 0 or an error code (0x217 unknown mode). Parameters: session, out the output,
   outl receives the byte count, out_size the output size. */
s32 cipher_session_encrypt_final(CipherSessionState *session, u8 *out, u32 *outl, u32 out_size, s32 arg4, s32 arg5) {
    u32 i;
    u32 buffered;
    u32 pad_byte;
    s32 status;

    switch (session->mode) {
    case 0:
        if (session->buffered_len != 0) {
            return 0x20D;
        }
        *outl = 0;
        break;
    case 1:
        if (out_size < session->block_size) {
            return 0x20D;
        }
        buffered = session->buffered_len;
        pad_byte = session->block_size - buffered;
        for (i = buffered; i < session->block_size; i++) {
            session->buffer[i] = pad_byte;
        }
        status = alg_cipher_slot_update(session->cipher_slot, session->f48, session->f58, out, outl, session->buffer, session->block_size, arg5);
        if (status != 0) {
            return status;
        }
        session->buffered_len = 0;
        break;
    case 2:
        *outl = 0;
        break;
    default:
        return 0x217;
    }
    if ((status = alg_cipher_slot_finish(session->cipher_slot, session->f48, session->f58)) != 0) {
        return status;
    }
    return 0;
}
/* localdecomp:end func_L39_00506C80 */

/* localdecomp:start func_L39_00506D78 */
typedef struct {
    u8 _p0[0x10];
    u8 cipher[0x38];
    void *f48;
    u8 _p4C[0xC];
    void *f58;
    u8 _p5C[0x8];
    s32 mode;
    u8 _p68[0x4];
    u32 bufLen;
    u8 *buf;
    u32 blockSize;
} S_00506D78;

extern s32 alg_cipher_slot_update(void *, void *, void *, u8 *, u32 *, u8 *, u32, s32);
extern void mem_copy_checked(void *, void *, u32);

/* cipher_session_decrypt_update: decrypts a chunk of data in whole blocks, holding back the last
   block when padding has to be checked at the end, and keeping a partial block in the session
   buffer. In mode 2 it passes the data through. Returns 0 or an error code (0x218 when the
   output is too small). Parameters: as for cipher_session_encrypt_update. */
s32 cipher_session_decrypt_update(S_00506D78 *session, u8 *out, u32 *outl, u32 out_size, u8 *in, u32 inl, s32 arg6, s32 arg7) {
    u32 buffered;
    u32 block_size;
    u32 total;
    u32 whole_bytes;
    u8 *chunk;
    u8 *out_ptr;
    s32 status;
    u32 written;
    u32 written_total;
    u32 hold_back;
    s32 mode;

    *outl = 0;
    written = 0;
    buffered = session->bufLen;
    total = buffered + inl;
    mode = session->mode;
    block_size = session->blockSize;
    if (mode == 2) {
        if (out_size < inl) {
            return 0x218;
        }
        return alg_cipher_slot_update(session->cipher, session->f48, session->f58, out, outl, in, inl, arg7);
    }
    hold_back = (mode == 0);
    if (total <= block_size - hold_back) {
        mem_copy_checked(session->buf + buffered, in, inl);
        session->bufLen += inl;
        return 0;
    }
    whole_bytes = total - (mode != 0);
    whole_bytes = whole_bytes / block_size * block_size;
    if (out_size < whole_bytes) {
        return 0x218;
    }
    out_ptr = out;
    written = 0;
    chunk = in;
    if (buffered != 0) {
        chunk = session->buf;
        mem_copy_checked(chunk + buffered, in, block_size - buffered);
        status = alg_cipher_slot_update(session->cipher, session->f48, session->f58, out_ptr, &written, chunk, block_size, arg7);
        if (status != 0) {
            return status;
        }
        chunk = in + block_size - buffered;
        written_total = written;
        out_ptr += written_total;
        *outl = written_total;
    } else {
        written_total = 0;
    }
    if (written_total < whole_bytes) {
        status = alg_cipher_slot_update(session->cipher, session->f48, session->f58, out_ptr, &written, chunk, whole_bytes - written_total, arg7);
        if (status != 0) {
            return status;
        }
        *outl += written;
    }
    if (whole_bytes < total) {
        buffered = total - whole_bytes;
        mem_copy_checked(session->buf, in + inl - buffered, buffered);
        session->bufLen = buffered;
    } else {
        session->bufLen = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_00506D78 */

/* localdecomp:start func_L39_00506F90 */
s32 alg_cipher_slot_finish(void *, void *, void *);
/* cipher_session_decrypt_final: finishes decryption: for the padded mode (1) it decrypts the
   held-back last block, checks the padding bytes (error 0x20C when wrong) and shortens the
   output by the pad length; other modes produce nothing. Then it resets the cipher slot. Returns
   0 or an error code (0x20D wrong buffered length, 0x218 output too small, 0x217 unknown mode).
   Parameters: session, out the output, outl receives the byte count, out_size the output size. */
s32 cipher_session_decrypt_final(u8 *session, u8 *out, u32 *outl, u32 out_size, s32 arg4, s32 arg5, s32 arg6) {
    u32 out_len;
    u32 pad_byte;
    u32 block_size;
    u32 i;
    s32 status;

    switch (*(u32 *)(session + 0x64)) {
    case 0:
        if (*(s32 *)(session + 0x6C) != 0) {
            return 0x20D;
        }
        *outl = 0;
        break;
    case 1:
        if (*(u32 *)(session + 0x6C) != *(u32 *)(session + 0x74)) {
            return 0x20D;
        }
        if (out_size < *(u32 *)(session + 0x6C)) {
            return 0x218;
        }
        status = alg_cipher_slot_update(session + 0x10, *(void **)(session + 0x48), *(void **)(session + 0x58), out, outl,
                              *(u8 **)(session + 0x70), *(u32 *)(session + 0x6C), arg5);
        if (status != 0) {
            return status;
        }
        out_len = *outl;
        pad_byte = out[out_len - 1];
        if (pad_byte == 0 || (block_size = *(u32 *)(session + 0x74)) < pad_byte) {
            return 0x20C;
        }
        for (i = block_size - pad_byte; i < block_size; ) {
            if (out[i++] != pad_byte) {
                return 0x20C;
            }
        }
        *outl = out_len - pad_byte;
        *(s32 *)(session + 0x6C) = 0;
        break;
    case 2:
        *outl = 0;
        break;
    default:
        return 0x217;
    }
    if ((status = alg_cipher_slot_finish(session + 0x10, *(void **)(session + 0x48), *(void **)(session + 0x58))) != 0) {
        return status;
    }
    return 0;
}
/* localdecomp:end func_L39_00506F90 */

/* localdecomp:start func_L39_005070D0 */
typedef struct {
    void *f0;
    s32 f4;
} IvBuffer;

extern void mem_copy_checked(void *, void *, u32);
void alg_cipher_slot_mark_reset(void *);

/* cipher_session_load_iv: Copies an initialisation block (arg2) into a buffer (arg1) of the same length and resets the cipher slot. Returns 0, or 0x20D when the lengths differ.
 * Parameters: arg0 the session, arg1 the destination buffer record, arg2 the source record. */
s32 cipher_session_load_iv(u8 *session, IvBuffer *dst, IvBuffer *src) {
    if (dst->f4 != src->f4) {
        return 0x20D;
    }
    mem_copy_checked(dst->f0, src->f0, dst->f4);
    alg_cipher_slot_mark_reset(session + 0x10);
    return 0;
}
/* localdecomp:end func_L39_005070D0 */

/* localdecomp:start func_L39_00507128 */
extern void *lib_malloc(s32);
extern void sub_state_clear(void *);
extern s32 alg_key_slot_run();

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    void (*f18)(void);
    u8 f1C[0xC];
} AlgKeySlot;

/* alg_key_slot_init: Initialises a key slot (allocating 0x2C bytes when none is given): stores the owner, two parameters and the callback `alg_key_slot_run`, and clears the state at +0x1C.
 * Parameters: o the slot (or 0), a1 the owner, a2 and a3 the parameters. Returns the slot, or 0 when out of memory. */
AlgKeySlot *alg_key_slot_init(AlgKeySlot *slot, s32 owner, s32 param_a, s32 param_b) {
    if (slot == 0) {
        slot = lib_malloc(sizeof(AlgKeySlot));
        if (slot == 0) return slot;
    }
    slot->f4 = owner; slot->f0 = 0; sub_state_clear(slot->f1C);
    slot->f18 = alg_key_slot_run; slot->f10 = param_a; slot->f14 = param_b;
    return slot;
}
/* localdecomp:end func_L39_00507128 */

/* localdecomp:start func_L39_005071B0 */
void buffer_record_release(void *);

/* alg_key_slot_free: Releases the state of a key slot (at +0x1C).
 * Parameter arg0 is the slot. */
void alg_key_slot_free(void *slot) {
    buffer_record_release((u8 *)slot + 0x1C);
}
/* localdecomp:end func_L39_005071B0 */

/* localdecomp:start func_L39_005071C8 */
typedef struct AlgKeyMethods {
    u8 pad0[0x10];
    s32 (*get)(void *, s32 *);
} AlgKeyMethods;

s32 crypto_error_to_status(s32);

/* alg_key_slot_get_length: Asks the slot's algorithm (its method table at +0xC) for its length and stores it in *arg1. Returns 0, or the converted error code.
 * Parameters: arg0 the slot, arg1 the output. */
s32 alg_key_slot_get_length(void *slot, s32 *out) {
    s32 r = (*(AlgKeyMethods **)((u8 *)slot + 0xC))->get(*(void **)((u8 *)slot + 0x1C), out);
    if (r != 0) {
        return crypto_error_to_status(r);
    }
    return r;
}
/* localdecomp:end func_L39_005071C8 */

/* localdecomp:start func_L39_00507208 */
s32 alg_try_descriptors(void *, void *, s32, void *, s32, s32, s32);

/* alg_key_slot_set_encrypt: Sets up a key slot for encryption: calls `alg_try_descriptors` with direction 1, the given key and its two parameters.
 * Parameters: arg0 the slot, arg1 the key, arg2 and arg3 parameters. Returns 0 or an error code. */
s32 alg_key_slot_set_encrypt(u8 *slot, void *key, s32 param_a, s32 param_b) {
    return alg_try_descriptors(slot, slot + 0xC, 1, key, 0, param_a, param_b);
}
/* localdecomp:end func_L39_00507208 */

/* localdecomp:start func_L39_00507238 */
s32 alg_try_descriptors(void *, void *, s32, void *, s32, s32, s32);

/* alg_key_slot_set_decrypt: Sets up a key slot for decryption: like alg_key_slot_set_encrypt with direction 0.
 * Parameters: arg0 the slot, arg1 the key, arg2 and arg3 parameters. Returns 0 or an error code. */
s32 alg_key_slot_set_decrypt(u8 *slot, void *key, s32 param_a, s32 param_b) {
    return alg_try_descriptors(slot, slot + 0xC, 0, key, 0, param_a, param_b);
}
/* localdecomp:end func_L39_00507238 */

/* localdecomp:start func_L39_00507268 */
typedef struct S_00507268_vt {
    s32 (*get_length)(s32 *, s32, s32);
    s32 (*run)(s32, s32, s32, s32, void *, s32, s32);
    u8 pad8[0xC];
    s32 (*prepare)(void *);
} S_00507268_vt;

typedef struct S_00507268_obj {
    u8 pad0[0xC];
    S_00507268_vt *vt;
} S_00507268_obj;

typedef struct S_00507268 {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 buffer;
} S_00507268;

s32 buffer_record_resize(void *, s32);
s32 crypto_error_to_status(s32);

/* alg_key_slot_run: callback of a key slot: asks the algorithm for the output length, grows the
   slot buffer to it (`buffer_record_resize`), lets the algorithm prepare the buffer when it wants to,
   and calls the algorithm to fill it. Returns 0 or an error code. Parameters: slot, arg1 and
   arg2 inputs, alg the algorithm object (method table at +0xC), arg4 and arg5 passed on. */
s32 alg_key_slot_run(S_00507268 *slot, s32 arg1, s32 arg2, S_00507268_obj *alg, s32 arg4, s32 arg5) {
    s32 out_len;
    s32 alg_err;
    s32 status;

    alg_err = alg->vt->get_length(&out_len, arg1, slot->f8);
    if (alg_err != 0) {
        return crypto_error_to_status(alg_err);
    }
    status = buffer_record_resize(&slot->buffer, out_len);
    if (status != 0) {
        return status;
    }
    if (alg->vt->prepare != 0) {
        alg_err = alg->vt->prepare(&slot->buffer);
        if (alg_err != 0) {
            return crypto_error_to_status(alg_err);
        }
    }
    alg_err = alg->vt->run(slot->buffer, arg1, slot->f8, arg2, alg, arg4, arg5);
    if (alg_err != 0) {
        return crypto_error_to_status(alg_err);
    }
    return alg_err;
}
/* localdecomp:end func_L39_00507268 */

/* localdecomp:start func_L39_00507378 */
extern void *lib_malloc(s32);
extern void sub_state_clear(void *);
extern void alg_cipher_slot_run(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    void (*f18)(void);
    u8 f1C[0xC];
    s32 f28;
} AlgCipherSlot;

/* alg_cipher_slot_init: Initialises a cipher slot (allocating 0x2C bytes when none is given): stores the owner, two parameters and the callback `alg_cipher_slot_run`, clears the state at +0x1C and the flag at +0x28.
 * Parameters: o the slot (or 0), a1 the owner, a2 and a3 the parameters. Returns the slot, or 0 when out of memory. */
AlgCipherSlot *alg_cipher_slot_init(AlgCipherSlot *slot, s32 owner, s32 param_a, s32 param_b) {
    if (slot == 0) {
        slot = lib_malloc(sizeof(AlgCipherSlot));
        if (slot == 0) return slot;
    }
    slot->f4 = owner;
    slot->f0 = 0;
    sub_state_clear(slot->f1C);
    slot->f18 = alg_cipher_slot_run;
    slot->f10 = param_a;
    slot->f14 = param_b;
    slot->f28 = 0;
    return slot;
}
/* localdecomp:end func_L39_00507378 */

/* localdecomp:start func_L39_00507408 */
void buffer_record_release(void *);

/* alg_cipher_slot_free: Releases the state of a cipher slot (at +0x1C).
 * Parameter arg0 is the slot. */
void alg_cipher_slot_free(void *slot) {
    buffer_record_release((u8 *)slot + 0x1C);
}
/* localdecomp:end func_L39_00507408 */

/* localdecomp:start func_L39_00507420 */
typedef struct AlgCipherMethods {
    u8 pad0[0x14];
    s32 (*get)(void *, s32 *);
} AlgCipherMethods;

s32 crypto_error_to_status(s32);

/* alg_cipher_slot_get_length: Asks the slot's cipher (its method table at +0xC) for its block length and stores it in *arg1. Returns 0, or the converted error code.
 * Parameters: arg0 the slot, arg1 the output. */
s32 alg_cipher_slot_get_length(void *slot, s32 *out) {
    s32 r = (*(AlgCipherMethods **)((u8 *)slot + 0xC))->get(*(void **)((u8 *)slot + 0x1C), out);
    if (r != 0) {
        return crypto_error_to_status(r);
    }
    return r;
}
/* localdecomp:end func_L39_00507420 */

/* localdecomp:start func_L39_00507460 */
s32 alg_try_descriptors(void *, void *, s32, void *, s32, s32, s32);

/* alg_cipher_slot_set_encrypt: Sets up a cipher slot for encryption: calls `alg_try_descriptors` with direction 1 and no key.
 * Parameters: arg0 the slot, arg1 and arg2 parameters. Returns 0 or an error code. */
s32 alg_cipher_slot_set_encrypt(void *slot, s32 param_a, s32 param_b) {
    return alg_try_descriptors(slot, (u8 *)slot + 0xC, 1, 0, 0, param_a, param_b);
}
/* localdecomp:end func_L39_00507460 */

/* localdecomp:start func_L39_00507490 */
s32 alg_try_descriptors(void *, void *, s32, void *, s32, s32, s32);

/* alg_cipher_slot_set_decrypt: Sets up a cipher slot for decryption: like alg_cipher_slot_set_encrypt with direction 0.
 * Parameters: arg0 the slot, arg1 and arg2 parameters. Returns 0 or an error code. */
s32 alg_cipher_slot_set_decrypt(void *slot, s32 param_a, s32 param_b) {
    return alg_try_descriptors(slot, (u8 *)slot + 0xC, 0, 0, 0, param_a, param_b);
}
/* localdecomp:end func_L39_00507490 */

/* localdecomp:start func_L39_005074C0 */
typedef struct S_005074C0 {
    u8 pad0[0xC];
    s32 (*update)(void *, void *, void *, u8 *, u32 *, u8 *, u32, s32);
} S_005074C0;

s32 crypto_error_to_status(s32);

/* alg_cipher_slot_update: Runs a chunk of data through the cipher slot (the update method of its method table). Returns 0, or the converted error code.
 * Parameters: arg0 the slot, arg1 and arg2 the key and IV objects, out and outl the output and its length, in and inl the input, arg7 passed on. */
s32 alg_cipher_slot_update(void *slot, void *key_obj, void *iv_obj, u8 *out, u32 *outl, u8 *in, u32 inl, s32 arg7) {
    s32 r = (*(S_005074C0 **)((u8 *)slot + 0xC))->update(*(void **)((u8 *)slot + 0x1C), key_obj, iv_obj, out, outl, in, inl, arg7);
    if (r != 0) {
        return crypto_error_to_status(r);
    }
    return r;
}
/* localdecomp:end func_L39_005074C0 */
