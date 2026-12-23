#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_0044B008 */
extern int gadgebot_list_count;
extern int gadgebot_list[];

/* Appends the pointer to a list of up to 64 entries; further ones are dropped. */
void gadgebot_list_add(int moby) {
    int count = gadgebot_list_count;
    if (count < 64) {
        gadgebot_list_count = count + 1;
        gadgebot_list[count] = moby;
    }
}
/* localdecomp:end func_L19_0044B008 */
