#include "common.h"

/* declared by functions of L39_005076E0.c, which this file was cut from */
extern u8 D_L39_00507B18[];

/* localdecomp:start func_L39_005076F8 */
s32 func_L39_004F5D38(void *, void *, s32, s32);
s32 func_L39_005089B0(void *, s32, s32, s32, s32);
typedef struct P_005076F8 { s32 f0; s32 f4; } P_005076F8;
typedef struct V_005076F8 { u8 pad[0x8]; s32 (*fn)(void *, s32, s32, s32); } V_005076F8;
typedef struct O_005076F8 { u8 pad[0x8]; P_005076F8 *params; V_005076F8 *vt; } O_005076F8;
typedef struct C_005076F8 { u8 pad[0x28]; O_005076F8 *f28; s32 flags; } C_005076F8;

/* alg_load_encrypt_key: loads an algorithm and its parameters through the method of the record's
   +0x28 object, then sets up the key for encryption from the parameter block that call leaves
   (func_L39_005089B0 with direction 1), and marks the record as loaded (flag 1 at +0x2C).
   Returns 0 or an error code. Parameters: rec the record, arg1, arg2, arg3 passed on. */
s32 func_L39_005076F8(C_005076F8 *rec, s32 arg1, s32 arg2, s32 arg3) {
    s32 status;
    P_005076F8 *params;

    status = func_L39_004F5D38(rec, D_L39_00507B18, arg2, arg3);
    if (status != 0) {
        return status;
    }
    rec->f28->params = 0;
    status = rec->f28->vt->fn(rec->f28, arg1, arg2, arg3);
    if (status != 0) {
        return status;
    }
    params = rec->f28->params;
    if (params != 0) {
        status = func_L39_005089B0(rec, params->f4, 1, params->f0, arg2);
        if (status != 0) {
            return status;
        }
    }
    rec->flags |= 1;
    return 0;
}
/* localdecomp:end func_L39_005076F8 */

/* localdecomp:start func_L39_005077B8 */
s32 func_L39_004F5D38(void *, void *, s32, s32);
s32 func_L39_005089B0(void *, s32, s32, s32, s32);
typedef struct P_005077B8 { s32 f0; s32 f4; } P_005077B8;
typedef struct V_005077B8 { u8 pad[0xC]; s32 (*fn)(void *, s32, s32, s32); } V_005077B8;
typedef struct O_005077B8 { u8 pad[0x8]; P_005077B8 *params; V_005077B8 *vt; } O_005077B8;
typedef struct C_005077B8 { u8 pad[0x28]; O_005077B8 *f28; s32 flags; } C_005077B8;

/* alg_load_decrypt_key: the same as alg_load_encrypt_key with the method at another offset (+0xC
   of the method table) and direction 0 (decryption). Parameters: rec the record, arg1, arg2,
   arg3 passed on. */
s32 func_L39_005077B8(C_005077B8 *rec, s32 arg1, s32 arg2, s32 arg3) {
    s32 status;
    P_005077B8 *params;

    status = func_L39_004F5D38(rec, D_L39_00507B18, arg2, arg3);
    if (status != 0) {
        return status;
    }
    rec->f28->params = 0;
    status = rec->f28->vt->fn(rec->f28, arg1, arg2, arg3);
    if (status != 0) {
        return status;
    }
    params = rec->f28->params;
    if (params != 0) {
        status = func_L39_005089B0(rec, params->f4, 0, params->f0, arg2);
        if (status != 0) {
            return status;
        }
    }
    rec->flags |= 1;
    return 0;
}
/* localdecomp:end func_L39_005077B8 */
