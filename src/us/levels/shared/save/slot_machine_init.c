#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"


/* localdecomp:start func_L13_003C3268 */
__asm__(".extern D_L13_001DEB88, 4");
extern f32 slot_machine_base_prize_weights_us;
extern f32 slot_machine_prize_weights_us[];
extern s32 slot_machine_jackpot_pending_us[];
extern f32 func_L13_00420D30(f32, f32);
extern void func_L13_00418DA8(s32, u32 *, u32 *, u32 *);

/* Sets up the slot machine: copies the five base prize weights into the working table, picks a
   random color-pulse speed and remembers the moby's color. */
void slot_machine_init_us(struct Moby *self) {
    u32 r;
    u32 g;
    u32 b;
    struct SlotMachineVars *o;
    f32 *s;
    s32 i;

    o = self->pvar;
    s = &slot_machine_base_prize_weights_us;
    for (i = 0; i < 5; i++) {
        slot_machine_prize_weights_us[i] = s[i];
    }
    o->unk_25C = func_L13_00420D30(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
    func_L13_00418DA8((s32)self, &r, &g, &b);
    o->unk_264 = *(u8 *)&r;
    o->unk_265 = *(u8 *)&g;
    o->unk_266 = *(u8 *)&b;
    slot_machine_jackpot_pending_us[0] = 0;
}
/* localdecomp:end func_L13_003C3268 */
