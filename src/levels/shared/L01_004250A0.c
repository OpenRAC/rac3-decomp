#include "common.h"

/* localdecomp:start func_L01_004250A0 */
extern void func_003D0CB8(void *);
extern void func_L01_004250A0(void *);

extern void func_003D0E00_004250A0();
/* Releases a point light's old lists of the world pieces in its reach and gathers them again. */
void func_L01_004250A0(void *light_index) {
    func_003D0E00_004250A0(light_index);
    func_003D0CB8(light_index);
}
/* localdecomp:end func_L01_004250A0 */
