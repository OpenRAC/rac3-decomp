#include "common.h"

/* localdecomp:start func_L39_005C1018 */
typedef struct {
    u8 data[36];
} Entry36;

extern s16 D_L39_002723B0[];
extern u8 D_L39_002722C0[];
extern u8 D_L39_00274790[];
extern Entry36 D_L39_004B2920[];

/* Returns the moby's 36-byte class interface entry, chosen by its byte +0x22 and by whether that
   entry's class id matches the moby's (+0xAA). */
Entry36 *func_L39_005C1018(u8 *moby) {
    u8 class_index = moby[34];
    if (D_L39_002723B0[class_index] != *(s16 *)(moby + 170)) {
        return &D_L39_004B2920[D_L39_00274790[class_index]];
    }
    return &D_L39_004B2920[D_L39_002722C0[class_index]];
}
/* localdecomp:end func_L39_005C1018 */
