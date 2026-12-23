#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004CB698 */
typedef struct SslSessionRecord {
    char _p0[0x98];
    s32 references;
    char _p9C[4];
    unsigned long timeout;
    s32 time;
    char _pAC[0x10];
    char ex_data[8];
    void *prev;
    void *next;
} SslSessionRecord;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *CRYPTO_malloc(s32);
extern void *mp_memset(void *, s32, s32);
extern s32 ssl_time_new(void);
extern void crypto_new_ex_data(s32, void *, void *);
extern s32 ssl_session_ex_class __attribute__((section(".data")));

/* ssl_session_new: Allocate a session with one reference, a creation time and a default timeout.
 * Return null on failure. */
void *ssl_session_new(void) {
    SslSessionRecord *session = CRYPTO_malloc(0xD0);
    if (session == 0) {
        ERR_put_error(0x14, 0xBD, 0x21, 0, 0);
        return 0;
    }
    mp_memset(session, 0, 0xD0);
    session->references = 1;
    session->timeout = 60 * 5 + 4;
    session->time = ssl_time_new();
    session->prev = 0;
    session->next = 0;
    crypto_new_ex_data(ssl_session_ex_class, session, session->ex_data);
    return session;
}
/* localdecomp:end func_L39_004CB698 */
