#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad[0xAA];
    s16 key;
} ClassListMoby;
typedef struct {
    s32 entries[64];
    s32 count;
} MobyClassList;

/* localdecomp:start func_L04_004DB090 */
extern MobyClassList listed_moby_classes;

/* Adds the moby's class to a list of classes unless it is already there. */
void moby_class_list_add(ClassListMoby *moby)
{
    s32 found = 0;
    s32 i;

    for (i = 0; i < listed_moby_classes.count; i++) {
        if (listed_moby_classes.entries[i] == moby->key) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        listed_moby_classes.entries[listed_moby_classes.count] = moby->key;
        listed_moby_classes.count++;
    }
}
/* localdecomp:end func_L04_004DB090 */
