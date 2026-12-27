#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L30_0034C428 */
/* Sets the three render-state words of an effect quad. */
void fx_quad_set_render_state(struct FxQuadSetRecord *quad) {
    quad->unk_80 = 0xFF9000000260;
    quad->unk_88 = 0x8000000044;
    quad->unk_70 = 0;
}
/* localdecomp:end func_L30_0034C428 */
