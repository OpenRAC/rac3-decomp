#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_003DD310 */
extern struct Hero hero_us;
extern s32 D_L01_001D6694_003DD310;
extern u8 *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern void game_mode_push_us(s32, s32, s32, s32, s32);

/* Moby update: on a button press (the mask at hero+0x1210) while no other game mode is up and
   hero+0x1220 is at least 23, pushes game mode 5. */
void action_button_open_mode_5_us(struct Moby *obj) {
    if (obj->state == 0) {
        obj->state = 1;
    }
    if (D_L01_001D6694_003DD310 == 0) {
        struct Pad *hero = hero_pad_us;
        if ((hero->pressed & hero_us.item_slots[0].fire_button) != 0) {
            if (hero_us.item_slots[0].ticks >= 0x17) {
                game_mode_push_us(5, 1, 4, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_003DD310 */
