#include "common.h"

/* localdecomp:start func_L39_004F19E8 */
/* OpenSSL 0.9.6 X509_STORE_new (x509_lu.c) */
typedef struct {
    s32 cache;
    void *certs;
    void *get_cert_methods;
    void *verify;
    void *verify_cb;
    struct { void *sk; s32 dummy; } ex_data;
    s32 references;
    s32 depth;
} STORE_004F19E8;

extern void *func_L39_004BEED8(s32);
extern void *func_L39_004BCA88(void *, void *);
extern void *func_L39_004CC228(void *);
extern void *func_0011D534(void *, s32, u32);
extern void func_L39_004DEF48(void *, void *, void *);
extern s32 func_L39_004F1960(void *);
extern s32 func_L39_004F19A0(void *, void *);
extern void *D_L39_0046D4FC __attribute__((section(".data")));

/* X509_STORE_new: Allocate a certificate store with a subject cache, lookup method stack and
 * extra data. Return the store or null on allocation failure. */
STORE_004F19E8 *func_L39_004F19E8(void) {
    STORE_004F19E8 *store;

    if ((store = func_L39_004BEED8(sizeof(STORE_004F19E8))) == 0) {
        return 0;
    }
    store->certs = func_L39_004BCA88(func_L39_004F1960, func_L39_004F19A0);
    store->cache = 1;
    store->get_cert_methods = func_L39_004CC228(0);
    store->verify = 0;
    store->verify_cb = 0;
    func_0011D534(&store->ex_data, 0, sizeof(store->ex_data));
    store->references = 1;
    func_L39_004DEF48(D_L39_0046D4FC, store, &store->ex_data);
    return store;
}
/* localdecomp:end func_L39_004F19E8 */

/* localdecomp:start func_L39_004F1A90 */
extern void func_L39_004F4818(void *);
extern void func_L39_004BEF28(void *);

/* x509_store_free_entry: Release the certificate held by a type 1 entry and free the entry
 * wrapper. */
void func_L39_004F1A90(s32 *entry) {
    if (entry[0] == 1) {
        func_L39_004F4818((void *)entry[1]);
    }
    func_L39_004BEF28(entry);
}
/* localdecomp:end func_L39_004F1A90 */

/* localdecomp:start func_L39_004F1AD0 */
extern void func_L39_004F1A90(s32 *);
extern void func_L39_00505E28(void *);
extern void func_L39_00505DD0(void *);
extern void func_L39_004CC538(void *);
extern void func_L39_004DEE70(void *, void *, void *);
extern void func_L39_004BCE38(void *, void *);
extern void func_L39_004BCBB0(void *);

/* x509_store_free: Shut down and free the lookup methods in store, release extra data and cached
 * certificates and free the store. */
void func_L39_004F1AD0(STORE_004F19E8 *store) {
    s32 *methods;
    s32 i;

    methods = store->get_cert_methods;
    for (i = 0; i < methods[0]; i++) {
        void *lookup = ((void **)methods[1])[i];
        func_L39_00505E28(lookup);
        func_L39_00505DD0(lookup);
    }
    func_L39_004CC538(methods);
    func_L39_004DEE70(D_L39_0046D4FC, store, &store->ex_data);
    func_L39_004BCE38(store->certs, func_L39_004F1A90);
    func_L39_004BCBB0(store->certs);
    func_L39_004BEF28(store);
}
/* localdecomp:end func_L39_004F1AD0 */
