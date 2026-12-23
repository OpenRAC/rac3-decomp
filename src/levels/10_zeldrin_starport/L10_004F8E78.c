#include "common.h"

typedef struct { char pad[0x64]; int e[4]; int count; } S;

/* localdecomp:start func_L10_004F8E78 */
/* Appends value to the list of up to four words held by the block that obj points to at +4.
   Returns 1, or 0 if the list is already full. */
int func_L10_004F8E78(char *obj, int value) {
    S *list = *(S **)(obj + 4);
    if (list->count >= 4)
        return 0;
    list->e[list->count] = value;
    (*(S **)(obj + 4))->count++;
    return 1;
}
/* localdecomp:end func_L10_004F8E78 */
