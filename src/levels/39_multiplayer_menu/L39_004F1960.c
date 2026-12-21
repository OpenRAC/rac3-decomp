#include "common.h"

/* localdecomp:start func_L39_004F1960 */
typedef struct X509ObjectHashView_004F1960 {
    s32 type;
    void *certificate;
} X509ObjectHashView_004F1960;

extern s32 func_L39_004CC800(void *);
extern unsigned long func_L39_004F1800(void *);

/* x509_object_hash: Return the certificate subject name hash for a type 1 store entry, or zero
 * for other types. */
unsigned long func_L39_004F1960(X509ObjectHashView_004F1960 *entry) {
    if (entry->type == 1) {
        return func_L39_004F1800((void *)func_L39_004CC800(entry->certificate));
    }
    return 0;
}
/* localdecomp:end func_L39_004F1960 */
