#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

extern u16 *D_L24_0021C360_00359228[];
extern u8 *D_L24_001DF51C_00359228;
extern s32 D_L24_001DF558_00359228;

/* localdecomp:start func_L24_00359228 */
__asm__(".extern D_L24_001DF558_00359228, 4");
s32 rand_int_us(s32, s32);

/* For the moby's group, walks its list of entries of the same class and assigns each live one a
 * staggered start delay (random 2 to 4 frame steps), stopping if one already has a delay. */
void hover_enemy_stagger_group_us(struct Moby *moby)
{
    u16 *p;
    s32 n;

    if (moby->group == 0xFF)
        return;
    n = 0;
    p = D_L24_0021C360_00359228[moby->group];
    while (moby->group != 0xFF && moby->group <= D_L24_001DF558_00359228 && p != 0 &&
           ((p != 0 && (s16)p[-1] >= 0) || p == D_L24_0021C360_00359228[moby->group])) {
        struct Moby *e = D_L24_001DF51C_00359228 + ((*p & 0x7FFF) << 8);
        if (e == 0)
            break;
        if (e->oclass == moby->oclass) {
            u8 t = e->state;
            if (t == 0xFE) {
            } else if (t == 0xFD) {
            } else {
                struct HoverEnemyStaggerGroupVars *s = e->pvar;
                if (s->ticks_222 != 0)
                    return;
                s->ticks_220 = n;
                s->ticks_222 = n;
                s->ticks_224 = n;
                n += rand_int_us(2, 4);
            }
        }
        p++;
    }
}
/* localdecomp:end func_L24_00359228 */
