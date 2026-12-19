#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0028DA18();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028DA18 */
#include "vu0.h"
typedef struct { u8 mode[4]; } __attribute__((packed)) CdMode_003A2A80;
extern CdMode_003A2A80 D_002256A0_0028DA18[];
extern u8 D_002410E4_0028DA18;
__asm__(".extern D_002410E4_0028DA18, 16");
extern s32 D_00240428_0028DA18;
__asm__(".extern D_00240428_0028DA18, 16");
extern s32 D_0024042C_0028DA18;
__asm__(".extern D_0024042C_0028DA18, 4");
extern void func_00194970(s32, s32, s32, CdMode_003A2A80 *);
extern void func_00194670(void);
extern void func_00193590(void);

s32 func_0028DA18(s32 a0, s32 a1, s32 a2)
{
    CdMode_003A2A80 mode = D_002256A0_0028DA18[0];
    mode.mode[1] = D_002410E4_0028DA18;
    D_00240428_0028DA18 = 0;
    D_0024042C_0028DA18 = 0;
    func_00194970(a1, a2, a0, &mode);
    func_00194670();
    func_00193590();
    return 1;
}
/* localdecomp:end func_0028DA18 */
