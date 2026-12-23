#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x1A50]; void *x1A50; } S_3BED90;

/* localdecomp:start func_L19_003BED90 */
extern S_3BED90 D_001A4BE0;
extern void func_L10_003B0940(void *);
extern void func_L10_003A7160(void *);

/* Moves a moby to the given position and rotation and calls func_L10_003B0940 on it; also
   restarts the state of the moby held at hero +0x1A50 and drops that reference. */
void func_L19_003BED90(u8 *moby, u128_t *position, u128_t *rotation) {
    *(u128_t *)(moby + 0x10) = *position;
    *(u128_t *)(moby + 0xF0) = *rotation;
    func_L10_003B0940(moby);
    if (D_001A4BE0.x1A50 != 0) {
        func_L10_003A7160(D_001A4BE0.x1A50);
        D_001A4BE0.x1A50 = 0;
    }
}
/* localdecomp:end func_L19_003BED90 */
