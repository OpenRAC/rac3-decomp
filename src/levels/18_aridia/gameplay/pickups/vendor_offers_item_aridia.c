#include "common.h"

/* localdecomp:start func_L18_0042D0F0 */
typedef struct { s32 id; s32 flag_index; } E_42D0F0;
extern E_42D0F0 D_L18_002D1E40[];
extern u8 D_001D5570[] __attribute__((section(".sdata")));
extern u8 D_0014271D[];
extern s32 func_L01_0041A4F0(s32, s32);

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on the saved
   byte D_0014271D; an id listed in the table needs its flag index to equal flag_index or its
   flag byte to be set; other ids are not available. Probably an unlock test. */
s32 func_L18_0042D0F0(s32 id, s32 flag_index) {
    s32 i;
    if (func_L01_0041A4F0(id, flag_index) != 0) return 1;
    if (id == 0x67) return D_0014271D[0] != 0;
    for (i = 0; D_L18_002D1E40[i].id != 0; i++) {
        if (id == D_L18_002D1E40[i].id) {
            if (D_L18_002D1E40[i].flag_index == flag_index || D_001D5570[D_L18_002D1E40[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L18_0042D0F0 */
