#include "common.h"

/* localdecomp:start func_L02_003F2870 */
typedef struct { int id; int flag_index; } E_3F2870;
extern int func_L01_0041A4F0(int, int);
extern E_3F2870 D_L02_002CF100[];
extern unsigned char D_0014271D[];
extern unsigned char D_001D5570[] __attribute__((section(".sdata")));

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on a saved byte;
   an id listed in the table needs its flag index to equal extra_flag or its flag byte to be set;
   other ids are not available. Probably an unlock test. */
int func_L02_003F2870(int id, int extra_flag) {
    int i;

    if (func_L01_0041A4F0(id, extra_flag) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L02_002CF100[i].id != 0; i++) {
        if (id == D_L02_002CF100[i].id) {
            if (D_L02_002CF100[i].flag_index == extra_flag || D_001D5570[D_L02_002CF100[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003F2870 */
