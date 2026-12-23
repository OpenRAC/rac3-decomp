#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F1960 */
typedef struct X509ObjectEntry {
    s32 type;
    void *certificate;
} X509ObjectEntry;

extern s32 x509_subject_name(void *);
extern unsigned long X509_NAME_hash(void *);

/* x509_object_hash: Return the certificate subject name hash for a type 1 store entry, or zero
 * for other types. */
unsigned long x509_object_hash(X509ObjectEntry *entry) {
    if (entry->type == 1) {
        return X509_NAME_hash((void *)x509_subject_name(entry->certificate));
    }
    return 0;
}
/* localdecomp:end func_L39_004F1960 */
