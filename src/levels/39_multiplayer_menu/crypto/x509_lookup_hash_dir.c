#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00500A80 */
extern u8 x509_hash_dir_lookup_method[];
/* X509_LOOKUP_hash_dir: Returns the method table of the hashed directory certificate lookup (`x509_hash_dir_lookup_method`). */
void *X509_LOOKUP_hash_dir(void) {
    return x509_hash_dir_lookup_method;
}
/* localdecomp:end func_L39_00500A80 */
