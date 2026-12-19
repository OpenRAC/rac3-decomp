#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028B798(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028B798 */
extern s32 D_002402A0[];
extern s32 D_002402D0[];
extern s32 D_002402E0[];
extern u8 D_001FC340[];
void func_0028B798(void)
{
  u8 *new_var;
 do { new_var = (u8 *) D_001FC340; D_002402A0[0] = -1; *((s32 *) (new_var + 0x18)) = -1; D_002402D0[0] = -1; D_002402E0[0] = -1; } while (0);
  *((s32 *) (new_var + 0x30)) = -1;
}
/* localdecomp:end func_0028B798 */
TEXT_FILL(14);
