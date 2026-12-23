#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00501130 */
extern u8 x509_file_lookup_method[];

/* Returns the address of the table at `x509_file_lookup_method`, which callers pass to the certificate
   store to add a lookup method (probably the file lookup). */
void *x509_lookup_file(void) {
    return x509_file_lookup_method;
}
/* localdecomp:end func_L39_00501130 */
