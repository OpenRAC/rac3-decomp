#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    s32 entries[64];
    s32 count;
} MobyClassList;

/* localdecomp:start func_L04_004DB090 */
extern MobyClassList listed_moby_classes;

/* Adds the moby's class to a list of classes unless it is already there. */
void moby_class_list_add(struct Moby *moby)
{
    s32 found = 0;
    s32 i;

    for (i = 0; i < listed_moby_classes.count; i++) {
        if (listed_moby_classes.entries[i] == moby->oclass) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        listed_moby_classes.entries[listed_moby_classes.count] = moby->oclass;
        listed_moby_classes.count++;
    }
}
/* localdecomp:end func_L04_004DB090 */
