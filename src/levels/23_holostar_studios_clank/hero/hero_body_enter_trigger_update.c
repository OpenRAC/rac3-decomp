#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[128];
    u8 position[9700 - 128];
    u8 body_kind;
} HeroBodyKindView;

/* localdecomp:start func_L23_00325868 */
extern HeroBodyKindView hero;
extern f32 vec_distance(void *, void *);
extern void hero_enter_body(s32, s32, void *);

/* When the hero is playing as body kind 0 and comes within 4 units of the moby, hands control to
   that moby as body kind 2. */
void hero_body_enter_trigger_update(u8 *moby) {
    if (hero.body_kind == 0) {
        if (vec_distance(hero.position, moby + 16) < 4.0f) {
            hero_enter_body(2, 90, moby);
        }
    }
}
/* localdecomp:end func_L23_00325868 */
