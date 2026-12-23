#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00597E48 */
extern s32 mp_sce_gs_put_disp_env();
extern s32 draw_env_block_mp[];

/* Sends the display environment at `draw_env_block_mp`[0] to the GS. */
void draw_env_put_mp(void) {
    mp_sce_gs_put_disp_env(draw_env_block_mp[0]);
}
/* localdecomp:end func_L39_00597E48 */
