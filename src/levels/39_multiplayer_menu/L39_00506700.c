#include "common.h"

/* localdecomp:start func_L39_00506700 */
extern u8 D_L39_0046EDD0[];
extern void *func_L39_004F7590(s32);
extern void func_L39_004F74E8(void *, s32, s32);
void func_L39_00507378(void *, s32, s32, s32);
void func_L39_00507128(void *, s32, s32, s32);
void func_L39_005076E0(void *, s32);

typedef struct S_00506700 {
    u8 pad0[0xC];
    void *fC;
    u8 f10[0x2C];
    u8 f3C[0x28];
    s32 f64;
    s32 f68;
    u8 pad6C[0xC];
} S_00506700;

/* cipher_session_new: Creates (or initialises, when p is given) a cipher session: clears it, sets the method table (D_L39_0046EDD0), the mode words (+0x64, +0x68), and sets up a cipher slot (+0x10) and a key slot (+0x3C) from the algorithm descriptions.
 * Parameters: p an optional record, arg1 the owner context, arg2 and arg3 describe the key slot, arg4 and arg5 the cipher slot, arg6 the padding mode, arg7 the cipher mode. Returns the session, or 0 when out of memory. */
S_00506700 *func_L39_00506700(S_00506700 *session, s32 owner, s32 key_a, s32 key_b, s32 cipher_a, s32 cipher_b, s32 pad_mode, s32 cipher_mode) {
    if (session == 0) {
        session = func_L39_004F7590(sizeof(S_00506700));
        if (session == 0) {
            return session;
        }
    }
    func_L39_004F74E8(session, 0, sizeof(S_00506700));
    func_L39_005076E0(session, owner);
    session->fC = D_L39_0046EDD0;
    session->f64 = pad_mode;
    session->f68 = cipher_mode;
    func_L39_00507378(session->f10, owner, cipher_a, cipher_b);
    func_L39_00507128(session->f3C, owner, key_a, key_b);
    return session;
}
/* localdecomp:end func_L39_00506700 */

/* localdecomp:start func_L39_005067F0 */
typedef struct { char _p0[0x10]; u8 f10[0x2C]; u8 f3C[0x34]; void *f70; s32 f74; } S_005067F0;
extern void func_L39_00507408(void *);
extern void func_L39_005071B0(void *);
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
/* cipher_session_free: Releases a cipher session: tears down the cipher slot and the key slot, and wipes and frees its block buffer.
 * Parameter a0 is the session. */
void func_L39_005067F0(S_005067F0 *session) {
    func_L39_00507408(session->f10);
    func_L39_005071B0(session->f3C);
    if (session->f70 != 0) {
        func_L39_004F74E8(session->f70, 0, session->f74 * 2);
        func_L39_004F7620(session->f70);
    }
}
/* localdecomp:end func_L39_005067F0 */
