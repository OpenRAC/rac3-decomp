#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"

/* localdecomp:start func_L01_0034FAB8 */
extern s32 D_L01_001DD4DC;
__asm__(".extern D_L01_001DD4DC, 4");
extern s32 D_L01_001D6694_0034FAB8;
__asm__(".extern D_L01_001D6694_0034FAB8, 4");
extern s32 D_L01_001DD4E8;
__asm__(".extern D_L01_001DD4E8, 4");
extern s32 D_L01_001DD4EC;
__asm__(".extern D_L01_001DD4EC, 4");
extern struct Pad *hero_pad_us;
extern struct Hero hero_us;
extern void fade_object_setup(u8 *);
extern s32 moby_play_sound_us(s32, s32, u8 *);

/* Runs a moby's sub-update, then when the hero presses the matching pad button and is free to act,
 * starts a 45-frame sequence: sets its timer, plays sound 3 on the moby and sets the global state
 * to 1. */
void button_sequence_start_update_us(struct Moby *a0) {
    struct ButtonSequenceStartRecord *p = a0->pvar;
    s32 held;
    fade_object_setup(a0);
    if (D_L01_001DD4DC != 0 && D_L01_001D6694_0034FAB8 == 0) {
        struct Hero *hero = &hero_us;
        held = hero_pad_us->pressed;
        if ((held & hero->item_slots[0].fire_button) != 0 && D_L01_001DD4E8 != 1 && D_L01_001DD4E8 != 2 &&
            hero->no_firing == 0 && (held & 8) == 0) {
            p->unk_2C = 0;
            moby_play_sound_us(3, 0, a0);
            D_L01_001DD4E8 = 1;
            D_L01_001DD4EC = 0x2D;
            p->unk_24 = 0x2D;
        }
    }
}
/* localdecomp:end func_L01_0034FAB8 */

