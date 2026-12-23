#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F19A0 */
/* OpenSSL 0.9.6 x509_object_cmp (x509_lu.c); the lhash comparator `X509_STORE_new` passes to lh_new */
typedef struct {
    s32 type;
    union {
        char *ptr;
        void *x509;
    } data;
} OBJ_004F19A0;

extern s32 x509_subject_name_cmp(void *, void *);

/* x509_object_cmp: Compare two store entries by type, then by subject for certificates. Return
 * the signed ordering. */
s32 x509_object_cmp(void *left, void *right) {
    OBJ_004F19A0 *first = left;
    OBJ_004F19A0 *second = right;
    s32 order;

    order = first->type - second->type;
    if (order) {
        return order;
    }
    switch (first->type) {
    case 1:
        order = x509_subject_name_cmp(first->data.x509, second->data.x509);
        break;
    }
    return order;
}
/* localdecomp:end func_L39_004F19A0 */
