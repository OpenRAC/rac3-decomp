#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005ABE58 */
/* from rac2-decomp's func_002A0180 */
extern void mp_flush_cache(s32);
extern u8 moby_anim_scratchpad_data_mp[];
extern void *moby_anim_proc_list_mp;
__asm__(".extern D_L39_0024BB70, 12");
extern s32 D_L39_0024BB78;
extern void moby_anim_proc(void *, s32);
extern void copy_qwords(void *, void *, s32);

/* Flushes the cache, copies 2 KB of data to scratchpad 0x70003800 and runs the moby animation
   processor over the current list. */
void moby_anim_process_mp(void) {
    mp_flush_cache(0);
    copy_qwords((void *)0x70003800, moby_anim_scratchpad_data_mp, 0x800);
    moby_anim_proc(moby_anim_proc_list_mp, D_L39_0024BB78);
}
/* localdecomp:end func_L39_005ABE58 */
