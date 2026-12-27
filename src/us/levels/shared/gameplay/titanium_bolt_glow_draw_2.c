#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

extern int rand_below_us(int);

/* localdecomp:start func_L02_00325CA8 */
extern s32 rand_below_us(s32);

/* Initialises an object's variable block: four random float values 0-255, four fixed float limits,
 * a descending color ramp (255 down in steps of 64), and a few 2.5 and 3.0 floats. */
void titanium_bolt_glow_init_us(struct TitaniumBoltRecord *o)
{
    struct TitaniumBoltGlowRecord *p = o->unk_68;
    s32 i;
    s32 color;
    s32 *c;
    for (i = 0; i < 4; i++) {
        ((f32 *)&p->unk_00[32])[i] = (f32)rand_below_us(255);
    }
    p->unk_30 = -1.0f;
    p->unk_34 = -2.25f;
    p->unk_38 = 1.25f;
    p->unk_3C = 2.5f;
    i = 3;
    c = (s32 *)&p->unk_40[12];
    color = 255;
    do {
        *c = color;
        c--;
        i--;
        color -= 64;
    } while (i >= 0);
    p->unk_50 = 2.5f;
    p->unk_54 = 3.0f;
    p->unk_5C = 2.5f;
    p->unk_58 = 3.0f;
}
/* localdecomp:end func_L02_00325CA8 */
