#include "common.h"

/* localdecomp:start func_L39_004CB730 */
typedef struct SslGetNewSessionView_004CB730 {
    u8 pad0[0x1C];
    void *sessions;
    u8 pad20[0x38 - 0x20];
    unsigned long timeout;
} SslGetNewSessionView_004CB730;

typedef struct SslGetNewSessionView2_004CB730 {
    s32 version;
    u8 pad4[0x44 - 0x4];
    s32 id_length;
    u8 id[0x68 - 0x48];
    s32 id_context_length;
    u8 id_context[0xA0 - 0x6C];
    unsigned long timeout;
} SslGetNewSessionView2_004CB730;

typedef struct SslGetNewSessionView3_004CB730 {
    s32 version;
    u8 pad4[0x8C - 0x4];
    s32 id_context_length;
    u8 id_context[0xB0 - 0x90];
    SslGetNewSessionView2_004CB730 *session;
    u8 padB4[0xDC - 0xB4];
    SslGetNewSessionView_004CB730 *ctx;
} SslGetNewSessionView3_004CB730;

extern void *func_L39_004CB698(void);
extern unsigned long func_L39_004EC7D8(SslGetNewSessionView3_004CB730 *);
extern void func_L39_004CBB38();
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004E5090(void);
extern void func_L39_004E4FC8(s32, void *, s32);
extern s32 func_L39_004BECC0(s32, s32, char *, s32);
extern s32 func_L39_004BCDE0(void *, SslGetNewSessionView2_004CB730 *);
extern void func_11D380(void *, void *, s32);
extern char D_L39_00475EE8[];

/* ssl_get_new_session: Replace the session on ssl and generate a unique ID when requested.
 * Return 1 on success or zero. */
s32 func_L39_004CB730(SslGetNewSessionView3_004CB730 *ssl, s32 generate_id)
{
    SslGetNewSessionView2_004CB730 *session;
    unsigned long timeout;
    s32 x;
    s32 existing;

    session = func_L39_004CB698();
    if (session == 0) {
        return 0;
    }
    timeout = ssl->ctx->timeout;
    if (timeout != 0) {
        session->timeout = timeout;
    } else {
        session->timeout = func_L39_004EC7D8(ssl);
    }
    if (ssl->session != 0) {
        func_L39_004CBB38(ssl->session);
        ssl->session = 0;
    }
    if (generate_id != 0) {
                if (ssl->version == 2) {
            session->version = ssl->version;
            session->id_length = 0x10;
        } else if (ssl->version == 0x300) {
            session->version = ssl->version;
            session->id_length = 0x20;
        } else if (ssl->version == 0x301) {
            session->version = ssl->version;
            session->id_length = 0x20;
        } else {
            func_L39_004BC6C8(0x14, 0xB5, 0x103, 0, 0);
            func_L39_004CBB38(session);
            return 0;
        }
        /* Retry on a session ID collision in this context. */
        do {
            func_L39_004E4FC8(func_L39_004E5090(), session->id, session->id_length);
            func_L39_004BECC0(5, 0xC, D_L39_00475EE8, 0x87);
            existing = func_L39_004BCDE0(ssl->ctx->sessions, session);
            func_L39_004BECC0(6, 0xC, D_L39_00475EE8, 0x8A);
        } while (existing != 0);
    } else {
        session->id_length = 0;
    }
    func_11D380(session->id_context, ssl->id_context, ssl->id_context_length);
    session->id_context_length = ssl->id_context_length;
    ssl->session = session;
    session->version = ssl->version;
    return 1;
}
/* localdecomp:end func_L39_004CB730 */

/* localdecomp:start func_L39_004CB8D0 */
/* OpenSSL's SSL_CTX_add_session: CRYPTO_add, CRYPTO_w_lock, lh_insert, SSL_SESSION_list_add, SSL_SESSION_free,
   SSL_CTX_ctrl (SSL_CTRL_SESS_NUMBER 0x14, SSL_CTRL_GET_SESS_CACHE_SIZE 0x2B), remove_session_lock */
typedef struct SslCtxAddSessionView_004CB8D0 {
    u8 pad0[0x1C];
    void *sessions;
    u8 pad20[0xC];
    void *tail;
    u8 pad30[0x3C];
    s32 evictions;
} SslCtxAddSessionView_004CB8D0;

struct S_004CBE68;
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void *func_L39_004BCC38(void *, void *);
extern void func_L39_004CBEE0(struct S_004CBE68 *, struct S_004CBE68 *);
extern s32 func_L39_004C3F68(SslCtxAddSessionView_004CB8D0 *, s32, s32, void *);
extern s32 func_L39_004CBAA8(void *, void *);

/* SSL_CTX_add_session: Insert session in the cache of ctx and evict old entries over the size
 * limit. Return 1 for a new entry or zero for replacement. */
s32 func_L39_004CB8D0(SslCtxAddSessionView_004CB8D0 *ctx, u8 *session) {
    s32 ret = 0;
    void *previous;

    func_L39_004BECF0(session + 0x98, 1, 0xE, D_L39_00475EE8, 0x119);
    func_L39_004BECC0(9, 0xC, D_L39_00475EE8, 0x11B);
    previous = func_L39_004BCC38(ctx->sessions, session);
    if (previous == 0) {
        func_L39_004CBEE0((struct S_004CBE68 *)ctx, (struct S_004CBE68 *)session);
    }
    if (previous != 0) {
        func_L39_004CBB38(previous);
        ret = 0;
    } else {
        ret = 1;
        if (func_L39_004C3F68(ctx, 0x2B, 0, 0) > 0) {
            while (func_L39_004C3F68(ctx, 0x14, 0, 0) > func_L39_004C3F68(ctx, 0x2B, 0, 0)) {
                void *oldest = ctx->tail;
                if (oldest != 0) {
                    if (!func_L39_004CBAA8(ctx, oldest)) {
                        break;
                    }
                    ctx->evictions++;
                }
            }
        }
    }
    func_L39_004BECC0(0xA, 0xC, D_L39_00475EE8, 0x13F);
    return ret;
}
/* localdecomp:end func_L39_004CB8D0 */

/* localdecomp:start func_L39_004CBA18 */
typedef struct SslCtxRemoveSessionView_004CBA18 {
    char pad0[0x44];
    s32 id_length;
} SslCtxRemoveSessionView_004CBA18;

extern char D_L39_00475EE8[];
extern s32 func_L39_004BECC0(s32, s32, char *, s32);
extern s32 func_L39_004CBAA8(void *, void *);

/* ssl_ctx_remove_session: Remove entry from the cache of ctx under the session lock. Return 1
 * for removal or zero. */
s32 func_L39_004CBA18(void *ctx, void *entry) {
    SslCtxRemoveSessionView_004CBA18 *session = entry;
    s32 result;
    char *filename;
    if (session != 0 && session->id_length != 0) {
        filename = D_L39_00475EE8;
        func_L39_004BECC0(9, 0xC, filename, 0x14B);
        result = func_L39_004CBAA8(ctx, session);
        func_L39_004BECC0(0xA, 0xC, filename, 0x14D);
    } else {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_004CBA18 */

/* localdecomp:start func_L39_004CBAA8 */
typedef struct SslRemoveSessionLockedView_004CBAA8 { u8 pad[0x8C]; s32 not_resumable; } SslRemoveSessionLockedView_004CBAA8;
typedef struct SslRemoveSessionLockedView2_004CBAA8 {
    u8 pad[0x1C];
    s32 sessions;
    u8 pad20[0x24];
    void (*remove_session)(struct SslRemoveSessionLockedView2_004CBAA8 *, SslRemoveSessionLockedView_004CBAA8 *);
} SslRemoveSessionLockedView2_004CBAA8;
struct S_004CBE68;
extern SslRemoveSessionLockedView_004CBAA8 *func_L39_004BCD28(s32);
extern void func_L39_004CBE68(struct S_004CBE68 *, struct S_004CBE68 *);
extern void func_L39_004CBB38();

/* ssl_remove_session_locked: Unlink session from context, mark it nonresumable and notify the
 * removal callback. Return 1 if found or zero. */
s32 func_L39_004CBAA8(void *context, void *session) {
    SslRemoveSessionLockedView2_004CBAA8 *ctx = context;
    s32 result = 0;
    SslRemoveSessionLockedView_004CBAA8 *removed = func_L39_004BCD28(ctx->sessions);

    if (removed != 0) {
        result = 1;
        func_L39_004CBE68(context, session);
    }
    if (result != 0) {
        removed->not_resumable = 1;
        if (ctx->remove_session != 0) {
            ctx->remove_session(ctx, removed);
        }
        func_L39_004CBB38(removed);
    }
    return result;
}
/* localdecomp:end func_L39_004CBAA8 */

/* localdecomp:start func_L39_004CBB38 */
/* OpenSSL SSL_SESSION_free (ssl_sess.c) */
typedef struct {
    char _p0[0x8];
    char key_arg[0x8];
    char _p10[0x14 - 0x10];
    char master_key[0x30];
    char _p44[0x48 - 0x44];
    char session_id[0x20];
    char _p68[0x90 - 0x68];
    void *sess_cert;
    void *peer;
    s32 references;
    char _p9C[0xA8 - 0x9C];
    s32 time;
    char _pAC[0xB8 - 0xAC];
    void *ciphers;
    char ex_data[0xD0 - 0xBC];
} SslSessionFreeView_004CBB38;

extern s32 D_L39_00465704 __attribute__((section(".data")));
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004DEE70(s32, void *, void *);
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004E5168(s32);
extern void func_L39_004C3498(void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004CC538(void *);
extern void func_L39_004BEF28(void *);

/* SSL_SESSION_free: Drop a reference to session. Clear its secrets and release its certificate
 * and cipher data on the last reference. */
void func_L39_004CBB38(void *session) {
    SslSessionFreeView_004CBB38 *record = session;
    s32 references;

    references = func_L39_004BECF0(&record->references, -1, 0xE, D_L39_00475EE8, 0x172);
    if (references > 0) {
        return;
    }
    func_L39_004DEE70(D_L39_00465704, record, record->ex_data);
    func_0011D534(record->key_arg, 0, sizeof(record->key_arg));
    func_0011D534(record->master_key, 0, sizeof(record->master_key));
    func_0011D534(record->session_id, 0, sizeof(record->session_id));
    if (record->time != 0) {
        func_L39_004E5168(record->time);
    }
    if (record->sess_cert != 0) {
        func_L39_004C3498(record->sess_cert);
    }
    if (record->peer != 0) {
        func_L39_004BBBA0(record->peer);
    }
    if (record->ciphers != 0) {
        func_L39_004CC538(record->ciphers);
    }
    func_0011D534(record, 0, sizeof(SslSessionFreeView_004CBB38));
    func_L39_004BEF28(record);
}
/* localdecomp:end func_L39_004CBB38 */

LINKER_REMNANT("asm/levels", func_L39_004CBC30);

/* localdecomp:start func_L39_004CBC38 */
/* OpenSSL ssl_sess.c timeout(): lh_delete, SSL_SESSION_list_remove, remove_session_cb, SSL_SESSION_free */
typedef struct SslSessionTimeoutView_004CBC38 {
    u8 pad0[0x44];
    void (*remove_session)(struct SslSessionTimeoutView_004CBC38 *, void *);
} SslSessionTimeoutView_004CBC38;
typedef struct SslSessionTimeoutView2_004CBC38 {
    SslSessionTimeoutView_004CBC38 *ctx;
    s32 time;
    s32 cache;
} SslSessionTimeoutView2_004CBC38;
typedef struct Sess_004CBC38 {
    u8 pad0[0x8C];
    s32 not_resumable;
    u8 pad90[0xA0 - 0x90];
    s32 timeout;
    u8 padA4[4];
    s32 time;
} Sess_004CBC38;
extern s32 func_L39_004E5108(void);
extern void func_L39_004E5170(s32, s32, s32, s32);
extern s32 func_L39_004E51C0(s32, s32);
extern void func_L39_004E5168(s32);

/* ssl_session_timeout: Remove session during a cache sweep if its expiry is at or before the
 * cutoff time. */
void func_L39_004CBC38(Sess_004CBC38 *session, SslSessionTimeoutView2_004CBC38 *sweep)
{
    s32 expiry;
    s32 comparison;

    expiry = func_L39_004E5108();
    func_L39_004E5170(expiry, session->time, session->timeout, 0);
    comparison = func_L39_004E51C0(expiry, sweep->time);
    func_L39_004E5168(expiry);
    if (comparison <= 0) {
        ((void *(*)(s32, void *))func_L39_004BCD28)(sweep->cache, session);
        func_L39_004CBE68((struct S_004CBE68 *)sweep->ctx, (struct S_004CBE68 *)session);
        session->not_resumable = 1;
        if (sweep->ctx->remove_session != 0) {
            sweep->ctx->remove_session(sweep->ctx, session);
        }
        ((s32 (*)(void *))func_L39_004CBB38)(session);
    }
}
/* localdecomp:end func_L39_004CBC38 */

/* localdecomp:start func_L39_004CBCF0 */
extern s32 func_L39_004E5108(void);
extern void func_L39_004E5210(s32 *, s32, s32, s32);
extern void func_L39_004E4C68(s32);
extern void func_L39_004E5168(s32);
extern s32 func_L39_004BECC0(s32, s32, char *, s32);
extern void func_L39_004BCE40(void *, void *, void *);
extern s32 D_L39_00475F00[];
extern char D_L39_00475EE8[];
extern s32 D_L39_004CBC38[];

typedef struct SslCtxFlushSessionsView_004CBCF0 {
    s32 pad[7];
    s64 *sessions;
} SslCtxFlushSessionsView_004CBCF0;

typedef struct SslCtxFlushSessionsView2_004CBCF0 {
    SslCtxFlushSessionsView_004CBCF0 *ctx;
    s32 time;
    s64 *sessions;
} SslCtxFlushSessionsView2_004CBCF0;

/* ssl_ctx_flush_sessions: Walk the cache of ctx under lock. Flush expired sessions or all
 * sessions when expired_only is zero. */
void func_L39_004CBCF0(SslCtxFlushSessionsView_004CBCF0 *ctx, s32 expired_only) {
    SslCtxFlushSessionsView2_004CBCF0 sweep;
    s64 saved;

    sweep.ctx = ctx;
    sweep.time = func_L39_004E5108();
    sweep.sessions = ctx->sessions;
    if (sweep.sessions != 0) {
        if (expired_only == 0) {
            func_L39_004E5210(D_L39_00475F00, 0x11, 2, sweep.time);
        } else {
            func_L39_004E4C68(sweep.time);
        }
        func_L39_004BECC0(9, 0xC, D_L39_00475EE8, 0x235);
        /* Disable hash contraction while callbacks remove expired sessions. */
        saved = sweep.sessions[5];
        sweep.sessions[5] = 0;
        func_L39_004BCE40(sweep.sessions, D_L39_004CBC38, &sweep);
        sweep.sessions[5] = saved;
        func_L39_004BECC0(0xA, 0xC, D_L39_00475EE8, 0x23A);
        func_L39_004E5168(sweep.time);
    }
}
/* localdecomp:end func_L39_004CBCF0 */

/* localdecomp:start func_L39_004CBDC0 */
extern s32 func_L39_004C4EE0();
extern s32 func_L39_004CBA18(void *, void *);

/* ssl_clear_bad_session: Invalidate a session on ssl closed without a clean shutdown. Return 1
 * when discarded or zero. */
s32 func_L39_004CBDC0(u8 *ssl) {
    if (*(s32 *)(ssl + 0xB0) != 0 && !(*(s32 *)(ssl + 0x2C) & 1)
        && (func_L39_004C4EE0() & 0x3000) != func_L39_004C4EE0(ssl)
        && !(func_L39_004C4EE0(ssl) & 0x4000)
        && func_L39_004C4EE0(ssl) != 3) {
        *(s32 *)(*(u8 **)(ssl + 0xB0) + 0x8C) = 1;
        func_L39_004CBA18(*(void **)(ssl + 0xDC), *(void **)(ssl + 0xB0));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004CBDC0 */
