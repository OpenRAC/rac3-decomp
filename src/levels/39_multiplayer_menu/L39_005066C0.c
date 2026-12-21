#include "common.h"

/* localdecomp:start func_L39_005066C0 */
void func_L39_0050A5E8(s32, s32);

/* compare_ptrptr_by_key: Comparison callback for a sorted list of pointers: passes the first word of each pointed-to object to func_L39_0050A5E8.
 * Parameters: arg0 and arg1 point at the two list entries. */
void func_L39_005066C0(s32 **a, s32 **b) {
    func_L39_0050A5E8(**a, **b);
}
/* localdecomp:end func_L39_005066C0 */

/* localdecomp:start func_L39_005066E8 */
/* compare_ptrptr_by_field_c: Comparison callback for a sorted list of pointers: returns the difference of the words at +0xC of the two objects.
 * Parameters: arg0 and arg1 point at the two list entries. */
s32 func_L39_005066E8(void **a, void **b) {
    return (*(s32 *)((u8 *)(*a) + 0xC)) - (*(s32 *)((u8 *)(*b) + 0xC));
}
/* localdecomp:end func_L39_005066E8 */
