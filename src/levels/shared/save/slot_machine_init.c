#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003C5430 */
__asm__(".extern D_L13_001DEB58, 4");
extern f32 slot_machine_base_prize_weights;
extern f32 slot_machine_prize_weights[];
extern s32 slot_machine_jackpot_pending[];
extern f32 rand_range(f32, f32);
extern void get_moby_color(s32, u32 *, u32 *, u32 *);

/* Sets up the slot machine: copies the five base prize weights into the working table, picks a
   random color-pulse speed and remembers the moby's color. */
void slot_machine_init(struct Moby *moby) {
    u32 red;
    u32 green;
    u32 blue;
    struct SlotMachineVars *pvars;
    f32 *base_weights;
    s32 i;

    pvars = moby->pvar;
    base_weights = &slot_machine_base_prize_weights;
    for (i = 0; i < 5; i++) {
        slot_machine_prize_weights[i] = base_weights[i];
    }
    pvars->unk_25C = rand_range(0.0628318564f, 0.1675516218f);
    get_moby_color((s32)moby, &red, &green, &blue);
    pvars->unk_264 = *(u8 *)&red;
    pvars->unk_265 = *(u8 *)&green;
    pvars->unk_266 = *(u8 *)&blue;
    slot_machine_jackpot_pending[0] = 0;
}
/* localdecomp:end func_L13_003C5430 */
