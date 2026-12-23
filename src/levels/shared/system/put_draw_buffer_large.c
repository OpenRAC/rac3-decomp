#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/system/put_draw_buffer_large.h"


/* localdecomp:start func_L39_00597E70 */
__asm__(".extern D_L39_0024CAD0_b, 4");
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_00240408, 16");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
extern void *draw_env_block_mp;
extern s32 sce_gs_put_draw_env(const void *packet);

/* from rac2-decomp's func_00284EA8 */
void gfx_put_draw_env_mp(void) {
    if (draw_chain_next_mp != 0) {
        draw_chain_next_mp[0] = 0x30000009;
        draw_chain_next_mp[1] = ((u32)draw_env_block_mp + 0x30) & 0x0FFFFFFF;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000009;
        draw_chain_next_mp_b = draw_chain_next_mp + 4;
    } else {
        sce_gs_put_draw_env((void *)((u32)draw_env_block_mp + 0x30));
    }
}
/* localdecomp:end func_L39_00597E70 */
