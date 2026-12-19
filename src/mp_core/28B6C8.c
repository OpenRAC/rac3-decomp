#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0028B268();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028B6C8 */
typedef struct { s32 f0; u8 p4[0x20]; struct { s32 f24; u8 p28[0x9C]; } c[1]; } S_005A8968;
extern S_005A8968 D_001A43E0;
typedef struct { u8 p0[0x148]; s32 f148; u8 p14C[0x10]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; u8 p16C[8]; s32 f174; u8 p178[4]; s32 f17C; } M_005A8BF8;
__asm__(".extern D_00242388, 4");
extern s32 D_00242388;
__asm__(".extern D_00240320, 16");
extern s32 D_00240320;
extern u8 D_0021E260[];
extern void func_00139328(void *);
extern void func_00192418(void *);
s32 func_0028B6C8(void) {
    func_00139328(&D_00240320);
    func_00192418(&D_00240320);
    if (((M_005A8BF8 *)&D_001A43E0)->f148 == -1) return 0;
    if (((M_005A8BF8 *)&D_001A43E0)->f17C != 0 && ((M_005A8BF8 *)&D_001A43E0)->f15C < 3 && ((M_005A8BF8 *)&D_001A43E0)->f164 < 0) {
        ((M_005A8BF8 *)&D_001A43E0)->f174 = (s32)D_0021E260;
        func_0028B268(D_0021E260, 0, &D_00242388);
        if (((M_005A8BF8 *)&D_001A43E0)->f164 < 0) {
            ((M_005A8BF8 *)&D_001A43E0)->f164 = 0x22;
            ((M_005A8BF8 *)&D_001A43E0)->f168 = ((M_005A8BF8 *)&D_001A43E0)->f148;
        }
    }
    return ((M_005A8BF8 *)&D_001A43E0)->f164 == 0x22;
}
/* localdecomp:end func_0028B6C8 */
