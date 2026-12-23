#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005075D0 */
/* `alg_cipher_slot_run` log (ee296check.sh): written as `alg_key_slot_run`, its twin (vtable slot 0x18 for 0x14). */
typedef struct S_005075D0_vt {
    s32 (*get_length)(s32 *, s32, s32);
    s32 (*run)(s32, s32, s32, s32, void *, s32, s32);
    u8 pad8[0x10];
    s32 (*prepare)(void *);
} S_005075D0_vt;

typedef struct S_005075D0_obj {
    u8 pad0[0xC];
    S_005075D0_vt *vt;
} S_005075D0_obj;

typedef struct AlgCipherRunSlot {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 buffer;
} AlgCipherRunSlot;

s32 buffer_record_resize(void *, s32);
s32 crypto_error_to_status(s32);

/* alg_cipher_slot_run: callback of a cipher slot: asks the algorithm for the output length,
   grows the slot buffer to it, lets the algorithm prepare the buffer when it wants to (method at
   +0x18), and calls the algorithm to fill it. The twin of alg_key_slot_run, with the prepare
   method at another offset. Returns 0 or an error code. Parameters: slot, arg1 and arg2 inputs,
   alg the algorithm object, arg4 and arg5 passed on. */
s32 alg_cipher_slot_run(AlgCipherRunSlot *slot, s32 arg1, s32 arg2, S_005075D0_obj *alg, s32 arg4, s32 arg5) {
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
/* localdecomp:end func_L39_005075D0 */
