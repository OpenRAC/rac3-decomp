#include "common.h"

/* localdecomp:start func_L39_004FA4E8 */
extern void func_L39_004BEF28(void *);

typedef struct S_004FA4E8 {
    s32 length;
    s32 type;
    void *data;
} S_004FA4E8;

/* ASN1_STRING_free: Frees an ASN1_STRING and its data. A null pointer is ignored. */
void func_L39_004FA4E8(S_004FA4E8 *str) {
    if (str == 0) return;
    if (str->data != 0) func_L39_004BEF28(str->data);
    func_L39_004BEF28(str);
}
/* localdecomp:end func_L39_004FA4E8 */
