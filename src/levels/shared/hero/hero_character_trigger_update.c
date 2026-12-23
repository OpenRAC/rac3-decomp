#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_0032F1E8 */
typedef struct {
    u8 pad0[128];
    u8 f128[9700 - 128];
    u8 f9700;
} HeroHandFlags;
extern HeroHandFlags hero;
extern f32 vec_distance(void *, void *);
extern void hero_set_character(s32, s32, void *);
/* When hero byte +0x25E4 is clear and the hero is within 1.7 units of the moby, calls
   hero_set_character(1, 63, moby). */
void hero_character_trigger_update(u8 *moby) {
    if (hero.f9700 == 0) {
        if (vec_distance(hero.f128, moby + 16) < 1.7f) {
            hero_set_character(1, 63, moby);
        }
    }
}
/* localdecomp:end func_L19_0032F1E8 */
