#include "common.h"
#include "names/levels/frontbin.h"

/* localdecomp:start func_L03_0035AD98 */
void fill_words(void *, s32, s32);
extern u8 D_L03_0028D760[];

/* Clears the 80 bytes at D_L03_0028D760. */
void func_L03_0035AD98(void) {
    fill_words(D_L03_0028D760, 0, 0x50);
}
/* localdecomp:end func_L03_0035AD98 */
