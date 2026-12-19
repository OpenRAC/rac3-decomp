#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x14];
    u8 flag14;
    u8 pad15[0x10];
    u8 flag25;
    u8 pad26[0x29];
    u8 flag4F;
    s32 mode;
} LobbySession;
typedef struct {
    u32 handle;
    void (*callback)(LobbyReply *);
    u32 data[6];
} LobbyOpen;
typedef struct {
    u32 data[4];
} LobbyOpenResult;
extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern u32 D_001EB5B8;
extern u32 D_001EB3C8;
extern s32 func_0014AE80(void *);
extern void func_0017DA48(void *);
extern void func_0017DB30(LobbyReply *);
extern void func_0017DA68(s32);
extern void func_0017DB88(s32, const void *);
extern s32 func_0014AED8(void *, void *);
extern s32 func_0017DFA8(s32, s32, s32, void *);

/* localdecomp:start func_0017E828 */
s32 func_0017E828(LobbySession *session, u32 arg1, u32 arg2) {
    LobbyOpen request;
    LobbyOpenResult reply;
    s32 mode;
    s32 result;

    session->flag14 = 0;
    session->flag25 = 0;
    session->flag4F = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (D_001A30DC == 0) {
        return -16;
    }

    mode = session->mode;
    D_001EB5B8 = arg1;
    D_001EB3C8 = arg2;
    if (mode == 2) {
        if (func_0014AE80(&request)) {
            return -2;
        }
        func_0017DA48(request.data);
        request.callback = func_0017DB30;
        func_0017DA68(3);
        func_0017DB88(0x2C, session);
        result = func_0014AED8(&request, &reply);
        if (result) {
            func_0017DA68(0);
            return -2;
        }
        return result;
    }
    if (func_0017DFA8(1, 0xF3, 0xC4, session)) {
        return -5;
    }
    return 0;
}
/* localdecomp:end func_0017E828 */
