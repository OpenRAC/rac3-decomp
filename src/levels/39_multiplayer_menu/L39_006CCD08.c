#include "common.h"

/* localdecomp:start func_L39_006CCD08 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[0x38];
    void *connection;
    s32 news;
} SignInLobby;
typedef struct {
    u8 pad0[4];
    u8 name[0x20];
    u8 nameEnd;
    u8 pad25[0xB];
    u8 loginPending;
    u8 logoutPending;
    u8 pad32[0x3A];
    s32 loginStatus;
    u8 pad70[0xC];
    u8 connectionInfo[4];
} SignInState;
extern SignInLobby *D_L39_0024D760;
extern u8 D_001A5CD0[];
extern void func_00120D28(void *, void *, s32);
extern s32 func_L39_006CCE90(SignInState *, u8 *, s32);
extern s32 func_L39_006CD038(SignInState *, s32);
extern s32 func_L39_006DD340(void *);
extern s32 func_L39_006DD060(void *, void *);
extern void func_L39_006DDDE8(void);

/* mp_account_sign_in: (account, name, password) Log in, complete the lobby connection and
 * publish the local player name. Retry once after status -997. Return 1 on success, 0 on
 * failure. */
s32 func_L39_006CCD08(SignInState *account, void *name, s32 password) {
    SignInLobby *lobby = D_L39_0024D760;
    void *connection;
    u8 *connectInfo;
    u8 accountName[0x21];

    connection = lobby->connection;
    func_00120D28(accountName, name, 0x20);
    accountName[0x20] = 0;
    if (func_L39_006CCE90(account, accountName, password) == 0) {
        if (account->loginStatus == -0x3DF) {
            func_L39_006CD038(account, 0);
        fail:
            lobby->error = 1;
            if (lobby->firstError == 0) {
                lobby->firstError = 1;
            }
            return 0;
        /* Log out the existing session before retrying login. */
        } else if (account->loginStatus == -0x3E5) {
            if (func_L39_006CD038(account, 0) == 0) {
                goto fail;
            }
            if (func_L39_006CCE90(account, accountName, password) == 0) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (func_L39_006DD340(connection) == 0) {
        return 0;
    }
    connectInfo = 0;
    if (account->loginPending == 0) {
        if (account->logoutPending == 0) {
            connectInfo = account->connectionInfo;
        }
    }
    if (func_L39_006DD060(connection, connectInfo) == 0) {
        return 0;
    }
    func_00120D28(account->name, accountName, 0x20);
    account->nameEnd = 0;
    func_00120D28(D_001A5CD0 + 0x5E, accountName, 0xE);
    D_001A5CD0[0x6C] = 0;
    D_001A5CD0[0x80] = 0;
    lobby->error = 0;
    lobby->firstError = 0;
    ((void (*)(s32))func_L39_006DDDE8)(D_L39_0024D760->news);
    return 1;
}
/* localdecomp:end func_L39_006CCD08 */
