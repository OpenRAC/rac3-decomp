#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_machine_init_if_new.h"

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

/* localdecomp:start func_L02_003A0030 */
extern void item_machine_init(u8 *);

/* Initializes the item machine while it is still in state 0. */
void item_machine_init_if_new(u8 *moby) {
    if (moby[32] == 0) {
        item_machine_init(moby);
    }
}
/* localdecomp:end func_L02_003A0030 */
