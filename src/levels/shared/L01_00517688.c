#include "common.h"

/* localdecomp:start func_L01_00517688 */
extern void func_L01_00517688(void);
extern void *func_003E6C08();

extern s32 func_L01_00515DE0(void *);
extern u8 D_L01_001E15E0[];

/* Returns the index of the GUI manager's current context (-1 without one), setting the manager
   up first if needed. Declared void: the value is what the last call leaves in the return
   register. */
void func_L01_00517688(void) {
    void *manager = D_L01_001E15E0;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = func_003E6C08();
    }
    func_L01_00515DE0(manager);
}
/* localdecomp:end func_L01_00517688 */

LINKER_REMNANT("asm/levels", func_L01_005176C0);
