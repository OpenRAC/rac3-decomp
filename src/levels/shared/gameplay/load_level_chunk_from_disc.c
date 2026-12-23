#include "common.h"

/* localdecomp:start func_L39_005A3D98 */
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x670 - 0x650]; s32 f668; s32 f66C; } S_395360;
extern S_395360 D_L39_001F0A00;
extern s32 *D_L39_00240290;
extern u8 D_L39_01F37FF0[];
extern s32 func_L39_005C2A40();
/* Reads the level's chunk from disc into a page-rounded buffer just below D_L39_01F37FF0; the
   buffer's first word, preset to 0x60, is the offset the data is read to. Returns 1. */
s32 func_L39_005A3D98(void) {
    S_395360 *toc = &D_L39_001F0A00;
    u32 bytes;
    s32 *chunk;
    bytes = ((toc->f66C << 11) + 0x1057) & 0xFFFFF000;
    chunk = (s32 *)((s32)((u32)D_L39_01F37FF0 - bytes) & -16);
    D_L39_00240290 = chunk;
    *chunk = 0x60;
    func_L39_005C2A40((s32)D_L39_00240290 + D_L39_00240290[0], toc->f668 + toc->f64C, toc->f66C);
    return 1;
}
/* localdecomp:end func_L39_005A3D98 */
