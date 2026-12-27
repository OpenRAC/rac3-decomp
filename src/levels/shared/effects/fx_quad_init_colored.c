#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L19_00336088 */
extern void fx_quad_setup(struct FxQuadInitRecord6 *a0, s32 a1, s32 a2, s32 a3);

/* Sets up an effect quad with the given texture, one color on all four corners and the whole
   texture mapped across it. */
void fx_quad_init_colored(struct FxQuadInitRecord6 *quad, s32 texture, s32 a2, s32 color) {
    fx_quad_setup(quad, texture, a2, 128);
    quad->color_4C = color;
    quad->color_48 = color;
    quad->color_44 = color;
    quad->color_40 = color;
    quad->unk_50 = 0;
    quad->unk_54 = 0;
    quad->unk_58 = 0;
    quad->unk_5C = 1.0f;
    quad->unk_60 = 1.0f;
    quad->unk_64 = 0;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_70 = 5;
}
/* localdecomp:end func_L19_00336088 */
