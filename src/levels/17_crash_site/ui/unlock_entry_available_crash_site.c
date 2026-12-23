#include "common.h"

/* localdecomp:start func_L17_003F53F8 */
typedef struct { int id; int flag_index; } E_3F53F8;
extern int func_L01_0041A4F0(int, int);
extern E_3F53F8 D_L17_002D8EC0[];
extern unsigned char D_0014271D[];
extern unsigned char D_001D5570[] __attribute__((section(".sdata")));

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on the saved
   byte D_0014271D; an id listed in the table needs its flag index to equal flag_index or its
   flag byte to be set; other ids are not available. Probably an unlock test. */
int func_L17_003F53F8(int id, int flag_index) {
    int i;

    if (func_L01_0041A4F0(id, flag_index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L17_002D8EC0[i].id != 0; i++) {
        if (id == D_L17_002D8EC0[i].id) {
            if (D_L17_002D8EC0[i].flag_index == flag_index || D_001D5570[D_L17_002D8EC0[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L17_003F53F8 */
