#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x4C - 0x24];
    void (*f4C)(void *, s32, s32);
} VT_006AEF20;
typedef struct {
    u8 pad0[0x60];
    VT_006AEF20 *vt;
} OBJ_006AEF20;

/* localdecomp:start func_L39_006AF2F0 */
extern u8 mp_license_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_license_destroy: (screen, flags) Restore the license agreement method table and call the
 * base destructor with the supplied flags. */
void mp_license_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_license_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006AF2F0 */
