#include "common.h"

/* localdecomp:start func_L39_004CB698 */
typedef struct SslSessionNewView_004CB698 {
    char _p0[0x98];
    s32 references;
    char _p9C[4];
    unsigned long timeout;
    s32 time;
    char _pAC[0x10];
    char ex_data[8];
    void *prev;
    void *next;
} SslSessionNewView_004CB698;

extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void *func_0011D534(void *, s32, s32);
extern s32 func_L39_004E5108(void);
extern void func_L39_004DEF48(s32, void *, void *);
extern s32 D_L39_00465704 __attribute__((section(".data")));

/* ssl_session_new: Allocate a session with one reference, a creation time and a default timeout.
 * Return null on failure. */
void *func_L39_004CB698(void) {
    SslSessionNewView_004CB698 *session = func_L39_004BEED8(0xD0);
    if (session == 0) {
        func_L39_004BC6C8(0x14, 0xBD, 0x21, 0, 0);
        return 0;
    }
    func_0011D534(session, 0, 0xD0);
    session->references = 1;
    session->timeout = 60 * 5 + 4;
    session->time = func_L39_004E5108();
    session->prev = 0;
    session->next = 0;
    func_L39_004DEF48(D_L39_00465704, session, session->ex_data);
    return session;
}
/* localdecomp:end func_L39_004CB698 */
