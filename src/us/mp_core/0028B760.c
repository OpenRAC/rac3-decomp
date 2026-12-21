#include "common.h"

/* NTSC-U counterpart of func_0028B798 (src/mp_core/card/invalidate_card_caches.c), the same code at NTSC-U addresses; config/us/map.tsv does not pair them (PAL's entry holds the linker fill after the function, NTSC-U's next entry does) */

extern void func_U_0028B760(void);

/* localdecomp:start func_U_0028B760 */
extern s32 D_U_00240420[];
extern s32 D_U_00240450[];
extern s32 D_U_00240460[];
extern u8 D_U_001FC4C0[];
void func_U_0028B760(void)
{
  u8 *new_var;
 do { new_var = (u8 *) D_U_001FC4C0; D_U_00240420[0] = -1; *((s32 *) (new_var + 0x18)) = -1; D_U_00240450[0] = -1; D_U_00240460[0] = -1; } while (0);
  *((s32 *) (new_var + 0x30)) = -1;
}
/* localdecomp:end func_U_0028B760 */
