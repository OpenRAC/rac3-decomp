#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060FDB0 */
extern u8 gui_pools_mp[8];
extern s32 gui_pools_constructed_mp;
extern void block_pool_construct(void *);
extern void mp_atexit(void *);
extern void gui_pools_destruct(void);

/* Returns GUI memory pool n, constructing both pools and registering their exit handler on first
   use. */
void *gui_pool_get_mp(s32 index)
{
    s32 i;
    if (gui_pools_constructed_mp == 0) {
        u8 *pool = gui_pools_mp;
        for (i = 1; i != -1; i--) {
            block_pool_construct(pool);
            pool += 0x1C;
        }
        gui_pools_constructed_mp = 1;
        mp_atexit(gui_pools_destruct);
    }
    return gui_pools_mp + index * 0x1C;
}
/* localdecomp:end func_L39_0060FDB0 */
