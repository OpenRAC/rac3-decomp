#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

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
extern SignInLobby *mp_lobby_context;
extern u8 mp_network_state[];
extern void mp_strncpy(void *, void *, s32);
extern s32 mp_account_login(SignInState *, u8 *, s32);
extern s32 mp_account_logout(SignInState *, s32);
extern s32 mp_session_disconnect(void *);
extern s32 mp_session_connect_world(void *, void *);
extern void mp_news_clear_licence(void);

/* mp_account_sign_in: (account, name, password) Log in, complete the lobby connection and
 * publish the local player name. Retry once after status -997. Return 1 on success, 0 on
 * failure. */
s32 mp_account_sign_in(SignInState *account, void *name, s32 password) {
    SignInLobby *lobby = mp_lobby_context;
    void *connection;
    u8 *connectInfo;
    u8 accountName[0x21];

    connection = lobby->connection;
    mp_strncpy(accountName, name, 0x20);
    accountName[0x20] = 0;
    if (mp_account_login(account, accountName, password) == 0) {
        if (account->loginStatus == -0x3DF) {
            mp_account_logout(account, 0);
        fail:
            lobby->error = 1;
            if (lobby->firstError == 0) {
                lobby->firstError = 1;
            }
            return 0;
        /* Log out the existing session before retrying login. */
        } else if (account->loginStatus == -0x3E5) {
            if (mp_account_logout(account, 0) == 0) {
                goto fail;
            }
            if (mp_account_login(account, accountName, password) == 0) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (mp_session_disconnect(connection) == 0) {
        return 0;
    }
    connectInfo = 0;
    if (account->loginPending == 0) {
        if (account->logoutPending == 0) {
            connectInfo = account->connectionInfo;
        }
    }
    if (mp_session_connect_world(connection, connectInfo) == 0) {
        return 0;
    }
    mp_strncpy(account->name, accountName, 0x20);
    account->nameEnd = 0;
    mp_strncpy(mp_network_state + 0x5E, accountName, 0xE);
    mp_network_state[0x6C] = 0;
    mp_network_state[0x80] = 0;
    lobby->error = 0;
    lobby->firstError = 0;
    ((void (*)(s32))mp_news_clear_licence)(mp_lobby_context->news);
    return 1;
}
/* localdecomp:end func_L39_006CCD08 */
