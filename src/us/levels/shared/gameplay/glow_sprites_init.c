#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003DCF00 */
void glow_sprites_init_us(struct Moby *obj) {
    extern s32 rand_below_us(s32);
    struct GlowSpritesRecord *v = obj->pvar;
    s32 i;
    for (i = 0; i < 4; i++) ((f32 *)v)[i] = rand_below_us(255);
    v->unk_10 = -1.0f;
    v->unk_14 = -2.25f;
    v->unk_18 = 1.25f;
    v->unk_1C = 2.5f;
    {
        s32 j;
        for (j = 3; j >= 0; j--) {
            ((s32 *)v->unk_20)[j] = j * 64 + 63;
        }
    }
    v->unk_3C = v->unk_30 = 2.5f;
    v->unk_38 = v->unk_34 = 3.0f;
}
/* localdecomp:end func_L01_003DCF00 */
