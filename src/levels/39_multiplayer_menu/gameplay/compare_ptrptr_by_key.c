#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005066C0 */
void ASN1_STRING_cmp(s32, s32);

/* compare_ptrptr_by_key: Comparison callback for a sorted list of pointers: passes the first word of each pointed-to object to `ASN1_STRING_cmp`.
 * Parameters: arg0 and arg1 point at the two list entries. */
void compare_ptrptr_by_key(s32 **a, s32 **b) {
    ASN1_STRING_cmp(**a, **b);
}
/* localdecomp:end func_L39_005066C0 */

/* localdecomp:start func_L39_005066E8 */
/* compare_ptrptr_by_field_c: Comparison callback for a sorted list of pointers: returns the difference of the words at +0xC of the two objects.
 * Parameters: arg0 and arg1 point at the two list entries. */
s32 compare_ptrptr_by_field_c(void **a, void **b) {
    return (*(s32 *)((u8 *)(*a) + 0xC)) - (*(s32 *)((u8 *)(*b) + 0xC));
}
/* localdecomp:end func_L39_005066E8 */
