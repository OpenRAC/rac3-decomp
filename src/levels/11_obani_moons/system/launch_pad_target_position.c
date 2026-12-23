#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { char prefix[0x10]; u128_t q; char rest[0xE0]; } Rec11_100;
typedef struct { char prefix[0x30]; u128_t q; char rest[0x40]; } Rec11_80;
typedef struct { int a; int b; } Choice11;

/* localdecomp:start func_L11_00348EA0 */
extern Rec11_100 *D_L11_001DEE1C;
extern Rec11_80 *D_L11_001DEF00;
__asm__(".extern D_L11_001DEF00, 16");
/* Writes the launch pad's destination point into dst: the position of its linked moby, or of its
   destination cuboid when it has no moby. */
void func_L11_00348EA0(u8 *pad, u128_t *dst) {
    Choice11 *choice = *(Choice11 **)(pad + 0x68);
    int moby_index = choice->b;
    if (moby_index == -1)
        *dst = D_L11_001DEF00[choice->a].q;
    else
        *dst = D_L11_001DEE1C[moby_index].q;
}
/* localdecomp:end func_L11_00348EA0 */
