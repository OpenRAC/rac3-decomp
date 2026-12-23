#include "common.h"

/* localdecomp:start func_L02_003FB148 */
extern void func_L01_0047C990(s32, s32, s32);
/* Shows the first on-screen gauge (func_L01_0047C990, gauge 0) with the given icon. Level code
   passes a fill fraction in f12, which goes straight through. */
void func_L02_003FB148(s32 icon) {
    func_L01_0047C990(icon, 0, 0);
}
/* localdecomp:end func_L02_003FB148 */
