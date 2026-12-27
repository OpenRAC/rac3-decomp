#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} ComparePtrptrByKeyData;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} ComparePtrptrByKeyDataView;



/* localdecomp:start func_L39_005066C0 */
void ASN1_STRING_cmp(s32, s32);

/*
 * Comparison callback for a sorted list of pointers: passes the first word of each pointed-to
 * object to `ASN1_STRING_cmp`. Parameters: arg0 and arg1 point at the two list entries.
 */
void compare_ptrptr_by_key(s32 **a, s32 **b) {
    ASN1_STRING_cmp(**a, **b);
}
/* localdecomp:end func_L39_005066C0 */

/* localdecomp:start func_L39_005066E8 */
/*
 * Comparison callback for a sorted list of pointers: returns the difference of the words of the
 * two objects. Parameters: arg0 and arg1 point at the two list entries.
 */
s32 compare_ptrptr_by_field_c(void **a, void **b) {
    return (((ComparePtrptrByKeyData *)(*a))->unk_0C) - (((ComparePtrptrByKeyDataView *)(*b))->unk_0C);
}
/* localdecomp:end func_L39_005066E8 */
