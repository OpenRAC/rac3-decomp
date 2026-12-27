#include "common.h"
#include "names/levels/level_10.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
} ListOfFourAppendObj;


typedef struct {
    /* 0x00 */ char pad[0x64];
    /* 0x64 */ int e[4];
    /* 0x74 */ int count;
} S;

/* localdecomp:start func_L10_004F8E78 */
/* Appends value to the list of up to four words held by the block that obj points to at +4.
   Returns 1, or 0 if the list is already full. */
int list_of_four_append(ListOfFourAppendObj *obj, int value) {
    S *list = (obj->unk_04);
    if (list->count >= 4)
        return 0;
    list->e[list->count] = value;
    (((S *)obj->unk_04))->count++;
    return 1;
}
/* localdecomp:end func_L10_004F8E78 */
