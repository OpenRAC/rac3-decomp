#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0018C8E8(Codebook **, s32, s32 *, f32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0018C8E8 */
void func_0018C8E8(Codebook **books, s32 index, s32 *codes, f32 *out)
{
    f32 residual[2];
    const f32 *pair;
    const f32 *table;
    const f32 *fine;
    const f32 *rotation;
    s32 special = 0;
    s32 i;
    f32 scale;

    pair = books[index]->coarse;
    pair += 2 * codes[0];
    out[0] = pair[0];
    out[1] = pair[1];
    for (i = 0; i < books[index]->specialCount; i++) {
        if (books[index]->list[i] == codes[0]) {
            special = 1;
            break;
        }
    }
    if (special == 1) {
        table = books[index]->special;
    } else {
        table = books[index]->regular;
    }
    fine = table + 2 * codes[1];
    residual[0] = fine[0];
    residual[1] = fine[1];
    rotation = books[index]->rotation + 2 * codes[0];
    scale = rotation[0] * rotation[0] + rotation[1] * rotation[1];
    scale = 1.0f / scale;
    out[0] += scale * (residual[0] * rotation[0] - residual[1] * rotation[1]);
    out[1] += scale * (residual[1] * rotation[0] + residual[0] * rotation[1]);
}
/* localdecomp:end func_0018C8E8 */
