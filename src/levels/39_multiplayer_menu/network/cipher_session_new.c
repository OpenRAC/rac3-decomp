#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00506700 */
extern u8 cipher_session_methods[];
extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
void alg_cipher_slot_init(void *, s32, s32, s32);
void alg_key_slot_init(void *, s32, s32, s32);
void alg_slot_set_owner_and_methods(void *, s32);

typedef struct CipherSession {
    u8 pad0[0xC];
    void *fC;
    u8 f10[0x2C];
    u8 f3C[0x28];
    s32 f64;
    s32 f68;
    u8 pad6C[0xC];
} CipherSession;

/* cipher_session_new: Creates (or initialises, when p is given) a cipher session: clears it, sets the method table (`cipher_session_methods`), the mode words (+0x64, +0x68), and sets up a cipher slot (+0x10) and a key slot (+0x3C) from the algorithm descriptions.
 * Parameters: p an optional record, arg1 the owner context, arg2 and arg3 describe the key slot, arg4 and arg5 the cipher slot, arg6 the padding mode, arg7 the cipher mode. Returns the session, or 0 when out of memory. */
CipherSession *cipher_session_new(CipherSession *session, s32 owner, s32 key_a, s32 key_b, s32 cipher_a, s32 cipher_b, s32 pad_mode, s32 cipher_mode) {
    if (session == 0) {
        session = lib_malloc(sizeof(CipherSession));
        if (session == 0) {
            return session;
        }
    }
    mem_set_checked(session, 0, sizeof(CipherSession));
    alg_slot_set_owner_and_methods(session, owner);
    session->fC = cipher_session_methods;
    session->f64 = pad_mode;
    session->f68 = cipher_mode;
    alg_cipher_slot_init(session->f10, owner, cipher_a, cipher_b);
    alg_key_slot_init(session->f3C, owner, key_a, key_b);
    return session;
}
/* localdecomp:end func_L39_00506700 */

/* localdecomp:start func_L39_005067F0 */
typedef struct { char _p0[0x10]; u8 f10[0x2C]; u8 f3C[0x34]; void *f70; s32 f74; } S_005067F0;
extern void alg_cipher_slot_free(void *);
extern void alg_key_slot_free(void *);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
/* cipher_session_free: Releases a cipher session: tears down the cipher slot and the key slot, and wipes and frees its block buffer.
 * Parameter a0 is the session. */
void cipher_session_free(S_005067F0 *session) {
    alg_cipher_slot_free(session->f10);
    alg_key_slot_free(session->f3C);
    if (session->f70 != 0) {
        mem_set_checked(session->f70, 0, session->f74 * 2);
        lib_free(session->f70);
    }
}
/* localdecomp:end func_L39_005067F0 */
