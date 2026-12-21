#include "common.h"

/* localdecomp:start func_L39_006C8F30 */
extern u8 D_L39_0047ECB8[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_clan_invites_destroy: (screen, flags) Restore the Clan Invitations method table and call
 * the base destructor with the supplied flags. */
void func_L39_006C8F30(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047ECB8;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006C8F30 */
