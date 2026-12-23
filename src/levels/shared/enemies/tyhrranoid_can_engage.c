#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* localdecomp:start func_L13_003AF260 */
extern u8 *moby_array;
extern s32 moby_group_count(s32, s32, s32);

/* Returns whether the Tyhrranoid may go after its target. An alert from its group (pvars +0x3E4,
   used up here) is enough; otherwise it needs a target, the moby at pvars +0x39C gone and the
   group at +0x398 wiped out. */
s32 tyhrranoid_can_engage(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *gate_moby;

    if (*(s32 *)(pvars + 996) != 0) {
        *(s32 *)(pvars + 996) = 0;
        return 1;
    }
    if (*(s16 *)(pvars + 324) != 1) {
        return 0;
    }
    if (*(s32 *)(pvars + 924) != -1) {
        gate_moby = moby_array + (*(s32 *)(pvars + 924) << 8);
        if (gate_moby != 0 && gate_moby[32] != 254 && gate_moby[32] != 253) {
            return 0;
        }
    }
    if (*(s32 *)(pvars + 920) != -1 && moby_group_count(*(s32 *)(pvars + 920), -1, 0) != 0) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L13_003AF260 */
