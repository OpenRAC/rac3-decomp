#include "common.h"

/* localdecomp:start func_L39_005D72E8 */
typedef struct { u8 p0[17664]; } E_005D4D78;

extern E_005D4D78 D_L39_002FB000[];
extern u8 D_L39_002435F8[2];
extern s32 D_L39_002435E8[2];
extern E_005D4D78 *D_L39_00243600[2];
extern s32 func_L01_00516AA0(s32, s32, s32);

/* If the health panel of `hero` is enabled, shows it for `frames` frames for that hero. */
void func_L39_005D72E8(s32 frames, E_005D4D78 *hero) {
    s32 index = hero - D_L39_002FB000;
    if (D_L39_002435F8[index] != 0) {
        D_L39_002435E8[index] = frames;
        D_L39_00243600[index] = hero;
        func_L01_00516AA0(0x90000, 1, 1);
    }
}
/* localdecomp:end func_L39_005D72E8 */
