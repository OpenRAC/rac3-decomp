#include "common.h"

typedef struct Handles_0045E798 {
    u8 pad0[0x90];
    u32 handles[4];
} Handles_0045E798;
typedef struct Table_0045E798 {
    u8 pad0[0x79A4];
    s32 base;
    u8 pad1[0x40];
    s32 entries[1][2];
} Table_0045E798;

/* localdecomp:start func_L01_0045E798 */
extern Handles_0045E798 D_1A30B0;
extern Table_0045E798 D_160C40;
extern void func_13BF00(s32);
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_13BED0(void);
extern s32 func_13B918(s32, s32);

/* Unloads the three sound banks in slots 1 to 3, then loads the bank listed for index, if there
   is one, into its slot, waiting for the loader each time. */
void func_L01_0045E798(int bank_index)
{
    int slot;
    int sector;
    for (slot = 0; slot < 3; slot++) {
        Handles_0045E798 *banks = &D_1A30B0;
        u32 *bank = &banks->handles[slot + 1];
        if (*bank != 0) {
            func_13BF00(*bank);
            *bank = 0;
        }
    }
    func_13CA28();
    while (func_13B620() != 0) { }
    func_13BED0();
    while (func_13B620() != 0) { }
    sector = D_160C40.entries[bank_index][0];
    if (sector != 0) {
        sector += D_160C40.base;
        D_1A30B0.handles[bank_index + 1] = 0xFFFFFFFF;
        D_1A30B0.handles[bank_index + 1] = func_13B918(sector, 0);
    }
    func_13BED0();
}
/* localdecomp:end func_L01_0045E798 */
