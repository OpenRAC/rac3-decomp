#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"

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

/* localdecomp:start func_L02_003A0058 */
typedef int Q_003A0058 __attribute__((mode(TI)));
extern ItemMachineItemMoby *moby_array[];
extern void vec_set_length(void *, void *, f32);

/* Poses the item being produced at progress t: interpolates the width and height scales of its
   axes and a height offset, and places it over the machine. */
void item_machine_pose_item(u8 *machine, s32 item_index, f32 width_from, f32 width_to, f32 height_from, f32 height_to, f32 lift_from, f32 lift_to, f32 progress) {
    u8 *item = (u8 *)&moby_array[0][item_index];
    f32 width;
    f32 height;
    f32 lift;

    width = width_from + (width_to - width_from) * progress;
    vec_set_length(item + 0xC0, item + 0xC0, width);
    vec_set_length(item + 0xD0, item + 0xD0, width);
    height = height_from + (height_to - height_from) * progress;
    vec_set_length(item + 0xE0, item + 0xE0, height);
    lift = lift_from + (lift_to - lift_from) * progress;
    *(Q_003A0058 *)(item + 0x10) = *(Q_003A0058 *)(machine + 0x10);
    *(f32 *)(item + 0x18) += lift - height * 0.55f;
}
/* localdecomp:end func_L02_003A0058 */
