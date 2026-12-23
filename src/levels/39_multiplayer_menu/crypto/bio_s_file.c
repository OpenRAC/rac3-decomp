#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005000D0 */
extern void *bio_file_method __attribute__((section(".data")));

/* from rac2-decomp's func_00115210, renamed */
/* BIO_s_file: Returns the method table of the stdio file BIO (`bio_file_method`). */
void **BIO_s_file(void)
{
    return &bio_file_method;
}
/* localdecomp:end func_L39_005000D0 */
