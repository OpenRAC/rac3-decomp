#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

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

extern void *CRYPTO_malloc(s32);
extern void *lh_new(void *, void *);
extern void *sk_new(void *);
extern void *mp_memset(void *, s32, u32);
extern void crypto_new_ex_data(void *, void *, void *);
extern s32 x509_object_hash(void *);
extern s32 x509_object_cmp(void *, void *);
extern void *x509_store_ex_data_methods __attribute__((section(".data")));

/* X509_STORE_new: Allocate a certificate store with a subject cache, lookup method stack and
 * extra data. Return the store or null on allocation failure. */
STORE_004F19E8 *X509_STORE_new(void) {
    STORE_004F19E8 *store;

    if ((store = CRYPTO_malloc(sizeof(STORE_004F19E8))) == 0) {
        return 0;
    }
    store->certs = lh_new(x509_object_hash, x509_object_cmp);
    store->cache = 1;
    store->get_cert_methods = sk_new(0);
    store->verify = 0;
    store->verify_cb = 0;
    mp_memset(&store->ex_data, 0, sizeof(store->ex_data));
    store->references = 1;
    crypto_new_ex_data(x509_store_ex_data_methods, store, &store->ex_data);
    return store;
}
/* localdecomp:end func_L39_004F19E8 */

/* localdecomp:start func_L39_004F1A90 */
extern void X509_free(void *);
extern void CRYPTO_free(void *);

/* x509_store_free_entry: Release the certificate held by a type 1 entry and free the entry
 * wrapper. */
void x509_store_free_entry(s32 *entry) {
    if (entry[0] == 1) {
        X509_free((void *)entry[1]);
    }
    CRYPTO_free(entry);
}
/* localdecomp:end func_L39_004F1A90 */

/* localdecomp:start func_L39_004F1AD0 */
extern void x509_store_free_entry(s32 *);
extern void X509_LOOKUP_init(void *);
extern void X509_LOOKUP_free(void *);
extern void sk_free(void *);
extern void crypto_free_ex_data(void *, void *, void *);
extern void lh_doall(void *, void *);
extern void lh_free(void *);

/* x509_store_free: Shut down and free the lookup methods in store, release extra data and cached
 * certificates and free the store. */
void x509_store_free(STORE_004F19E8 *store) {
    s32 *methods;
    s32 i;

    methods = store->get_cert_methods;
    for (i = 0; i < methods[0]; i++) {
        void *lookup = ((void **)methods[1])[i];
        X509_LOOKUP_init(lookup);
        X509_LOOKUP_free(lookup);
    }
    sk_free(methods);
    crypto_free_ex_data(x509_store_ex_data_methods, store, &store->ex_data);
    lh_doall(store->certs, x509_store_free_entry);
    lh_free(store->certs);
    CRYPTO_free(store);
}
/* localdecomp:end func_L39_004F1AD0 */
