#include "common.h"
#include "names/levels/level_07.h"

/* localdecomp:start func_L07_003670F0 */
extern int D_L07_001DD800;
extern int D_L07_0028E440[];
/* Returns how many of the first D_L07_001DD800 entries of D_L07_0028E440 are non-zero, as a
   byte. */
unsigned char count_nonzero_entries(void) {
    unsigned char count = 0;
    int i;
    for (i = 0; i < D_L07_001DD800; i++) {
        if (D_L07_0028E440[i] != 0) count++;
    }
    return count;
}
/* localdecomp:end func_L07_003670F0 */
