#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003A4800 */
typedef struct {
    u8 pad0[0x234];
    s32 inferno_timer;
    u8 pad238[0x25F2 - 0x238];
    u8 death_reported;
    u8 pad25F3[0x28C9 - 0x25F3];
    u8 f28C9;
    u8 pad28CA[2];
    void *f28CC;
} H_003A4800;
typedef struct {
    u8 pad0[0x40];
    u16 worn_armor;
    u8 pad42[0x78 - 0x42];
    u16 kept_armor;
} G_003A4800;
extern H_003A4800 hero;
extern G_003A4800 player_bolts;
extern u8 *death_fade_moby;
extern void moby_set_state(void *, s32, s32);
extern void help_records_clear_high_bit(void);
extern void fade_to_black(s32);
extern void armor_change(s32);
extern void moby_remove(void *);

/* Registers itself for `death_fade_start`; when that sets state 2, fades to black, ends Inferno
   Mode if it is running, marks the hero's death as reported and returns to state 1. */
void death_fade_update(u8 *moby) {
    if (moby[0x20] == 0) {
        death_fade_moby = moby;
        moby_set_state(moby, 1, -1);
    }
    if (moby[0x20] == 2) {
        help_records_clear_high_bit();
        fade_to_black(0xD);
        if (hero.inferno_timer != 0) {
            player_bolts.worn_armor = player_bolts.kept_armor;
            armor_change((s16)player_bolts.kept_armor);
            hero.f28C9 = 0;
            if (hero.f28CC != 0) {
                moby_remove(hero.f28CC);
                hero.f28CC = 0;
            }
        }
        hero.death_reported = 1;
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L03_003A4800 */

/* localdecomp:start func_L03_003A48D0 */
extern u8 *death_fade_moby;

/* Sets the moby registered by `death_fade_update` to state 2. */
void death_fade_start(void) {
    death_fade_moby[32] = 2;
}
/* localdecomp:end func_L03_003A48D0 */
