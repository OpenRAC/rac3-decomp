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
    void *unk_0C;
    u8 slot[0x2C];
    u8 slot2[0x28];
    s32 unk_64;
    s32 cipher_mode;
    u8 pad6C[0xC];
} CipherSession;

/*
 * Creates (or initialises, when p is given) a cipher session: clears it, sets the method table
 * (`cipher_session_methods`), the mode words, and sets up a cipher slot and a key slot from the
 * algorithm descriptions. Parameters: p an optional record, arg1 the owner context, arg2 and arg3
 * describe the key slot, arg4 and arg5 the cipher slot, arg6 the padding mode, arg7 the cipher
 * mode. Returns the session, or 0 when out of memory.
 */
CipherSession *cipher_session_new(CipherSession *session, s32 owner, s32 key_a, s32 key_b, s32 cipher_a, s32 cipher_b, s32 pad_mode, s32 cipher_mode) {
    if (session == 0) {
        session = lib_malloc(sizeof(CipherSession));
        if (session == 0) {
            return session;
        }
    }
    mem_set_checked(session, 0, sizeof(CipherSession));
    alg_slot_set_owner_and_methods(session, owner);
    session->unk_0C = cipher_session_methods;
    session->unk_64 = pad_mode;
    session->cipher_mode = cipher_mode;
    alg_cipher_slot_init(session->slot, owner, cipher_a, cipher_b);
    alg_key_slot_init(session->slot2, owner, key_a, key_b);
    return session;
}
/* localdecomp:end func_L39_00506700 */

/* localdecomp:start func_L39_005067F0 */
typedef struct {
    /* 0x00 */ char _p0[0x10];
    /* 0x10 */ u8 slot[0x2C];
    /* 0x3C */ u8 slot2[0x34];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ s32 unk_74;
} S_005067F0;
extern void alg_cipher_slot_free(void *);
extern void alg_key_slot_free(void *);
extern void lib_free(void *);
/*
 * Releases a cipher session: tears down the cipher slot and the key slot, and wipes and frees its
 * block buffer. Parameter a0 is the session.
 */
void cipher_session_free(S_005067F0 *session) {
    alg_cipher_slot_free(session->slot);
    alg_key_slot_free(session->slot2);
    if (session->unk_70 != 0) {
        mem_set_checked(session->unk_70, 0, session->unk_74 * 2);
        lib_free(session->unk_70);
    }
}
/* localdecomp:end func_L39_005067F0 */
