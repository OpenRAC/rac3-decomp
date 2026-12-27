#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L02_003A0058 */
extern struct Moby *moby_array[];
extern void vec_set_length(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ItemMachinePoseItemMachine;


/* Poses the item being produced at progress t: interpolates the width and height scales of its
   axes and a height offset, and places it over the machine. */
void item_machine_pose_item(ItemMachinePoseItemMachine *machine, s32 item_index, f32 width_from, f32 width_to, f32 height_from, f32 height_to, f32 lift_from, f32 lift_to, f32 progress) {
    struct ItemMachinePoseRecord *item = (struct ItemMachinePoseRecord *)&moby_array[0][item_index];
    f32 width;
    f32 height;
    f32 lift;

    width = width_from + (width_to - width_from) * progress;
    vec_set_length(&item->unk_C0, &item->unk_C0, width);
    vec_set_length(&item->unk_D0, &item->unk_D0, width);
    height = height_from + (height_to - height_from) * progress;
    vec_set_length(&item->unk_E0, &item->unk_E0, height);
    lift = lift_from + (lift_to - lift_from) * progress;
    *(vu0_q *)&item->unk_10 = machine->unk_10;
    item->unk_10.z += lift - height * 0.55f;
}
/* localdecomp:end func_L02_003A0058 */
