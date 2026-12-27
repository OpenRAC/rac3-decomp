#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern struct Hero hero_us;
extern u8 *moby_array_base_tyhrranosis_us;
extern void objectives_refresh_all_us(void);
extern void moby_remove_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern void boss_defeat_us(struct Moby *);

/* localdecomp:start func_L09_003BAA10 */
__asm__(".extern D_L09_001E011C, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern s32 func_L01_0032FE90_003BAA10(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vendor_stock_add(s32);
extern void moby_set_triggered(void *, s32);
extern void progress_flag_set(s32);
extern void moby_killed_us(void *, s32, s32);

/* The boss's defeat: if the hero still has health, removes the weapon with a large explosion,
   unlocks a vendor item, sets a progress flag, awards the kill and switches the boss to sub-state
   9. */
void boss_defeat_us(struct Moby *a0) {
    struct BossDefeatRecord *p = a0->pvar;
    u8 *e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    struct Hero *h;
    if (a0->unk_7F != 0) {
        return;
    }
    h = &hero_us;
    if (h->health > 0
        && h->state != 0x6A && h->state != 0x7D) {
        h->invulnerable_frames = 0xB4;
        moby_remove_us(e);
        func_L01_0032FE90_003BAA10(e + 0x10, 0, 5, 5, 5, 5, 10, 1, 1.3f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        tyhrranosis_boss_defeated_flag_us[0] = 1;
        objectives_refresh_all_us();
        vendor_stock_add(0x67);
        moby_set_triggered(moby_array_base_tyhrranosis_us + (p->moby_index2 << 8), 1);
        progress_flag_set(p->unk_D5C);
        moby_killed_us(a0, 0, 3);
        moby_set_state(a0, 1, 9);
        moby_set_phase(a0, 0);
    }
}
/* localdecomp:end func_L09_003BAA10 */
