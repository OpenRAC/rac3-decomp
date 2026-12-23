#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ssl/ssl_get_new_session.h"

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

typedef struct SslConnection {
    s32 version;
    u8 pad4[0x8C - 0x4];
    s32 id_context_length;
    u8 id_context[0xB0 - 0x90];
    SslGetNewSessionView2_004CB730 *session;
    u8 padB4[0xDC - 0xB4];
    SslGetNewSessionView_004CB730 *ctx;
} SslConnection;

extern void *ssl_session_new(void);
extern unsigned long ssl_get_default_timeout(SslConnection *);
extern void SSL_SESSION_free();
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 crypto_get_random_method(void);
extern void crypto_random_bytes(s32, void *, s32);
extern s32 crypto_lock(s32, s32, char *, s32);
extern s32 lh_retrieve(void *, SslGetNewSessionView2_004CB730 *);
extern void mp_memcpy(void *, void *, s32);
extern char ssl_session_lock_source[];

/* ssl_get_new_session: Replace the session on ssl and generate a unique ID when requested.
 * Return 1 on success or zero. */
s32 ssl_get_new_session(SslConnection *ssl, s32 generate_id)
{
    SslGetNewSessionView2_004CB730 *session;
    unsigned long timeout;
    s32 x;
    s32 existing;

    session = ssl_session_new();
    if (session == 0) {
        return 0;
    }
    timeout = ssl->ctx->timeout;
    if (timeout != 0) {
        session->timeout = timeout;
    } else {
        session->timeout = ssl_get_default_timeout(ssl);
    }
    if (ssl->session != 0) {
        SSL_SESSION_free(ssl->session);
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
            ERR_put_error(0x14, 0xB5, 0x103, 0, 0);
            SSL_SESSION_free(session);
            return 0;
        }
        /* Retry on a session ID collision in this context. */
        do {
            crypto_random_bytes(crypto_get_random_method(), session->id, session->id_length);
            crypto_lock(5, 0xC, ssl_session_lock_source, 0x87);
            existing = lh_retrieve(ssl->ctx->sessions, session);
            crypto_lock(6, 0xC, ssl_session_lock_source, 0x8A);
        } while (existing != 0);
    } else {
        session->id_length = 0;
    }
    mp_memcpy(session->id_context, ssl->id_context, ssl->id_context_length);
    session->id_context_length = ssl->id_context_length;
    ssl->session = session;
    session->version = ssl->version;
    return 1;
}
/* localdecomp:end func_L39_004CB730 */

/* localdecomp:start func_L39_004CB8D0 */
/* OpenSSL's SSL_CTX_add_session: CRYPTO_add, CRYPTO_w_lock, lh_insert, SSL_SESSION_list_add, SSL_SESSION_free,
   SSL_CTX_ctrl (SSL_CTRL_SESS_NUMBER 0x14, SSL_CTRL_GET_SESS_CACHE_SIZE 0x2B), remove_session_lock */
typedef struct SslCtx {
    u8 pad0[0x1C];
    void *sessions;
    u8 pad20[0xC];
    void *tail;
    u8 pad30[0x3C];
    s32 evictions;
} SslCtx;

struct S_004CBE68;
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void *lh_insert(void *, void *);
extern void ssl_session_list_add(struct S_004CBE68 *, struct S_004CBE68 *);
extern s32 SSL_CTX_ctrl(SslCtx *, s32, s32, void *);
extern s32 ssl_remove_session_locked(void *, void *);

/* SSL_CTX_add_session: Insert session in the cache of ctx and evict old entries over the size
 * limit. Return 1 for a new entry or zero for replacement. */
s32 SSL_CTX_add_session(SslCtx *ctx, u8 *session) {
    s32 ret = 0;
    void *previous;

    crypto_add_lock(session + 0x98, 1, 0xE, ssl_session_lock_source, 0x119);
    crypto_lock(9, 0xC, ssl_session_lock_source, 0x11B);
    previous = lh_insert(ctx->sessions, session);
    if (previous == 0) {
        ssl_session_list_add((struct S_004CBE68 *)ctx, (struct S_004CBE68 *)session);
    }
    if (previous != 0) {
        SSL_SESSION_free(previous);
        ret = 0;
    } else {
        ret = 1;
        if (SSL_CTX_ctrl(ctx, 0x2B, 0, 0) > 0) {
            while (SSL_CTX_ctrl(ctx, 0x14, 0, 0) > SSL_CTX_ctrl(ctx, 0x2B, 0, 0)) {
                void *oldest = ctx->tail;
                if (oldest != 0) {
                    if (!ssl_remove_session_locked(ctx, oldest)) {
                        break;
                    }
                    ctx->evictions++;
                }
            }
        }
    }
    crypto_lock(0xA, 0xC, ssl_session_lock_source, 0x13F);
    return ret;
}
/* localdecomp:end func_L39_004CB8D0 */

/* localdecomp:start func_L39_004CBA18 */
typedef struct SslCtxRemoveSessionView_004CBA18 {
    char pad0[0x44];
    s32 id_length;
} SslCtxRemoveSessionView_004CBA18;

extern char ssl_session_lock_source[];
extern s32 crypto_lock(s32, s32, char *, s32);
extern s32 ssl_remove_session_locked(void *, void *);

/* ssl_ctx_remove_session: Remove entry from the cache of ctx under the session lock. Return 1
 * for removal or zero. */
s32 ssl_ctx_remove_session(void *ctx, void *entry) {
    SslCtxRemoveSessionView_004CBA18 *session = entry;
    s32 result;
    char *filename;
    if (session != 0 && session->id_length != 0) {
        filename = ssl_session_lock_source;
        crypto_lock(9, 0xC, filename, 0x14B);
        result = ssl_remove_session_locked(ctx, session);
        crypto_lock(0xA, 0xC, filename, 0x14D);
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
extern SslRemoveSessionLockedView_004CBAA8 *lh_delete(s32);
extern void ssl_session_list_remove(struct S_004CBE68 *, struct S_004CBE68 *);
extern void SSL_SESSION_free();

/* ssl_remove_session_locked: Unlink session from context, mark it nonresumable and notify the
 * removal callback. Return 1 if found or zero. */
s32 ssl_remove_session_locked(void *context, void *session) {
    SslRemoveSessionLockedView2_004CBAA8 *ctx = context;
    s32 result = 0;
    SslRemoveSessionLockedView_004CBAA8 *removed = lh_delete(ctx->sessions);

    if (removed != 0) {
        result = 1;
        ssl_session_list_remove(context, session);
    }
    if (result != 0) {
        removed->not_resumable = 1;
        if (ctx->remove_session != 0) {
            ctx->remove_session(ctx, removed);
        }
        SSL_SESSION_free(removed);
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
} SslSession;

extern s32 ssl_session_ex_class __attribute__((section(".data")));
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void crypto_free_ex_data(s32, void *, void *);
extern void mp_memset(void *, s32, s32);
extern void ssl_time_free(s32);
extern void ssl_cert_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_free(void *);
extern void CRYPTO_free(void *);

/* SSL_SESSION_free: Drop a reference to session. Clear its secrets and release its certificate
 * and cipher data on the last reference. */
void SSL_SESSION_free(void *session) {
    SslSession *record = session;
    s32 references;

    references = crypto_add_lock(&record->references, -1, 0xE, ssl_session_lock_source, 0x172);
    if (references > 0) {
        return;
    }
    crypto_free_ex_data(ssl_session_ex_class, record, record->ex_data);
    mp_memset(record->key_arg, 0, sizeof(record->key_arg));
    mp_memset(record->master_key, 0, sizeof(record->master_key));
    mp_memset(record->session_id, 0, sizeof(record->session_id));
    if (record->time != 0) {
        ssl_time_free(record->time);
    }
    if (record->sess_cert != 0) {
        ssl_cert_free(record->sess_cert);
    }
    if (record->peer != 0) {
        ssl_dispatch_cert_free(record->peer);
    }
    if (record->ciphers != 0) {
        sk_free(record->ciphers);
    }
    mp_memset(record, 0, sizeof(SslSession));
    CRYPTO_free(record);
}
/* localdecomp:end func_L39_004CBB38 */

LINKER_REMNANT("asm/levels", func_L39_004CBC30);

/* localdecomp:start func_L39_004CBC38 */
/* OpenSSL ssl_sess.c timeout(): lh_delete, SSL_SESSION_list_remove, remove_session_cb, SSL_SESSION_free */
typedef struct SslSessionTimeoutView_004CBC38 {
    u8 pad0[0x44];
    void (*remove_session)(struct SslSessionTimeoutView_004CBC38 *, void *);
} SslSessionTimeoutView_004CBC38;
typedef struct SslSessionSweep {
    SslSessionTimeoutView_004CBC38 *ctx;
    s32 time;
    s32 cache;
} SslSessionSweep;
typedef struct Sess_004CBC38 {
    u8 pad0[0x8C];
    s32 not_resumable;
    u8 pad90[0xA0 - 0x90];
    s32 timeout;
    u8 padA4[4];
    s32 time;
} Sess_004CBC38;
extern s32 ssl_time_new(void);
extern void ssl_time_add(s32, s32, s32, s32);
extern s32 ssl_time_cmp(s32, s32);
extern void ssl_time_free(s32);

/* ssl_session_timeout: Remove session during a cache sweep if its expiry is at or before the
 * cutoff time. */
void ssl_session_timeout(Sess_004CBC38 *session, SslSessionSweep *sweep)
{
    s32 expiry;
    s32 comparison;

    expiry = ssl_time_new();
    ssl_time_add(expiry, session->time, session->timeout, 0);
    comparison = ssl_time_cmp(expiry, sweep->time);
    ssl_time_free(expiry);
    if (comparison <= 0) {
        ((void *(*)(s32, void *))lh_delete)(sweep->cache, session);
        ssl_session_list_remove((struct S_004CBE68 *)sweep->ctx, (struct S_004CBE68 *)session);
        session->not_resumable = 1;
        if (sweep->ctx->remove_session != 0) {
            sweep->ctx->remove_session(sweep->ctx, session);
        }
        ((s32 (*)(void *))SSL_SESSION_free)(session);
    }
}
/* localdecomp:end func_L39_004CBC38 */

/* localdecomp:start func_L39_004CBCF0 */
extern s32 ssl_time_new(void);
extern void ssl_time_parse(s32 *, s32, s32, s32);
extern void ssl_time_now(s32);
extern void ssl_time_free(s32);
extern s32 crypto_lock(s32, s32, char *, s32);
extern void lh_doall_arg(void *, void *, void *);
extern s32 ssl_session_sweep_time_text[];
extern char ssl_session_lock_source[];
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
void ssl_ctx_flush_sessions(SslCtxFlushSessionsView_004CBCF0 *ctx, s32 expired_only) {
    SslCtxFlushSessionsView2_004CBCF0 sweep;
    s64 saved;

    sweep.ctx = ctx;
    sweep.time = ssl_time_new();
    sweep.sessions = ctx->sessions;
    if (sweep.sessions != 0) {
        if (expired_only == 0) {
            ssl_time_parse(ssl_session_sweep_time_text, 0x11, 2, sweep.time);
        } else {
            ssl_time_now(sweep.time);
        }
        crypto_lock(9, 0xC, ssl_session_lock_source, 0x235);
        /* Disable hash contraction while callbacks remove expired sessions. */
        saved = sweep.sessions[5];
        sweep.sessions[5] = 0;
        lh_doall_arg(sweep.sessions, D_L39_004CBC38, &sweep);
        sweep.sessions[5] = saved;
        crypto_lock(0xA, 0xC, ssl_session_lock_source, 0x23A);
        ssl_time_free(sweep.time);
    }
}
/* localdecomp:end func_L39_004CBCF0 */

/* localdecomp:start func_L39_004CBDC0 */
extern s32 SSL_state();
extern s32 ssl_ctx_remove_session(void *, void *);

/* ssl_clear_bad_session: Invalidate a session on ssl closed without a clean shutdown. Return 1
 * when discarded or zero. */
s32 ssl_clear_bad_session(u8 *ssl) {
    if (*(s32 *)(ssl + 0xB0) != 0 && !(*(s32 *)(ssl + 0x2C) & 1)
        && (SSL_state() & 0x3000) != SSL_state(ssl)
        && !(SSL_state(ssl) & 0x4000)
        && SSL_state(ssl) != 3) {
        *(s32 *)(*(u8 **)(ssl + 0xB0) + 0x8C) = 1;
        ssl_ctx_remove_session(*(void **)(ssl + 0xDC), *(void **)(ssl + 0xB0));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004CBDC0 */
