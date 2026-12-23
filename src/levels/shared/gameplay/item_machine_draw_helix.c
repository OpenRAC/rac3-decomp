#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[16];
    s32 unk10;
} ItemMachineItemClass;
typedef struct {
    u8 pad0[220];
    s32 unkDC;
} ItemMachineItemVars;
typedef struct {
    u8 pad0[36];
    ItemMachineItemClass *unk24;
    u8 pad28[52 - 40];
    u16 unk34;
    u8 pad36[104 - 54];
    ItemMachineItemVars *pVars;
    u8 pad6C[152 - 108];
    s32 unk98;
    u8 pad9C[256 - 156];
} ItemMachineItemMoby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} ItemMachineVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} ItemMachineClass;
typedef struct {
    u8 pad0[0x36];
    s16 f36;
    u8 pad38[0x100 - 0x38];
} M_003A0200;
typedef struct {
    u8 pad0[0x24];
    ItemMachineClass *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x43 - 0x30];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    ItemMachineVars *f68;
} ItemMachineMoby;

/* localdecomp:start func_L02_003A0498 */
extern void item_machine_draw_helix_ribbon(u8 *o, s32 a);

/* Draw callback of the item machine: draws the helix ribbon in its color and then as a thinner
   white core. */
void item_machine_draw_helix(u8 *moby) {
    item_machine_draw_helix_ribbon(moby, 0);
    item_machine_draw_helix_ribbon(moby, 1);
}
/* localdecomp:end func_L02_003A0498 */
